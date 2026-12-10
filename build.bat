@echo off
setlocal enabledelayedexpansion
cd /D "%~dp0"
:restart

:: --- Usage Notes (2024/1/10) ------------------------------------------------
::
:: This is a central build script for the RAD Debugger project, for use in
:: Windows development environments. It takes a list of simple alphanumeric-
:: only arguments which control (a) what is built, (b) which compiler & linker
:: are used, and (c) extra high-level build options. By default, if no options
:: are passed, then the main "raddbg" graphical debugger is built.
::
:: Below is a non-exhaustive list of possible ways to use the script:
:: `build raddbg`
:: `build raddbg clang`
:: `build raddbg release`
:: `build raddbg asan telemetry`
:: `build rdi_from_pdb`
::
:: For a full list of possible build targets and their build command lines,
:: search for @build_targets in this file.
::
:: Below is a list of all possible non-target command line options:
::
:: - `asan`: enable address sanitizer
:: - `ubsan`: enable undefined-behavior sanitizer
:: - `telemetry`: enable RAD telemetry profiling support
:: - `spall`: enable spall profiling support
:: - `oodle`: enable Oodle from local\oodle2*\win or an explicit OODLE_SDK_DIR

:: --- Unpack Arguments -------------------------------------------------------
for %%a in (%*) do set "%%~a=1"

:: Select architecture
set host_arch=x64
if /I "%PROCESSOR_ARCHITECTURE%"=="ARM64" set host_arch=arm64
set arch=%host_arch%
if /I "%VSCMD_ARG_TGT_ARCH%"=="x64"   set arch=x64
if /I "%VSCMD_ARG_TGT_ARCH%"=="arm64" set arch=arm64
if "%x64%"=="1"   set arch=x64
if "%arm64%"=="1" set arch=arm64
echo [%arch%]

:: Select compiler
if not "%msvc%"=="1" if not "%clang%"=="1" set msvc=1
if not "%release%"=="1" if not "%debug%"=="1" set debug_implicit=1
if not "%release%"=="1" set debug=1
if "%debug%"=="1"   set release=0 && echo [debug mode]
if "%release%"=="1" set debug=0 && echo [release mode]
if "%msvc%"=="1"    set clang=0 && echo [msvc compile]
if "%clang%"=="1"   set msvc=0 && echo [clang compile]

:: Select libs
set clang_arch_x64=x86_64
set clang_arch_arm64=arm64
set clang_target=!clang_arch_%arch%!-pc-windows-msvc
if "%clang%"=="1" if /I not "%arch%"=="%VSCMD_ARG_TGT_ARCH%" (
  set LIB=
  set INCLUDE=
)
if "%msvc%"=="1" if /I not "%arch%"=="%VSCMD_ARG_TGT_ARCH%" (
  set "vs_dir=%VSINSTALLDIR%"
  if not defined vs_dir (
    for /f "tokens=*" %%i in ('"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -requires Microsoft.VisualStudio.Workload.NativeDesktop -property installationPath 2^>nul') do set "vs_dir=%%i\"
  )
  if not defined vs_dir (
    echo ERROR: Visual Studio installation not found for %arch% MSVC build
    exit /b 1
  )
  call "!vs_dir!Common7\Tools\VsDevCmd.bat" -arch=%arch% -host_arch=%host_arch% -no_logo -startdir=none || exit /b 1
)

if "%~1"==""                     echo [default mode, assuming `raddbg` build] && set raddbg=1&& set com_shim=1&& set raddbg_com_shim=1
if "%~1"=="release" if "%~2"=="" echo [default mode, assuming `raddbg` build] && set raddbg=1&& set com_shim=1&& set raddbg_com_shim=1

:: --- Unpack Command Line Build Arguments ------------------------------------
set auto_compile_flags=
if "%telemetry%"=="1"               set auto_compile_flags=%auto_compile_flags% -DPROFILE_TELEMETRY=1 && echo [telemetry profiling enabled]
if "%spall%"=="1"                   set auto_compile_flags=%auto_compile_flags% -DPROFILE_SPALL=1 && echo [spall profiling enabled]
if "%asan%"=="1"                    set auto_compile_flags=%auto_compile_flags% -fsanitize=address && echo [asan enabled]
if "%ubsan%"=="1"                   set auto_compile_flags=%auto_compile_flags% -fsanitize=undefined && echo [ubsan enabled]
if "%opengl%"=="1"                  set auto_compile_flags=%auto_compile_flags% -DR_BACKEND=R_BACKEND_OPENGL && echo [opengl render backend]
if "%dwarf%"=="1" if "%clang%"=="1" set auto_compile_flags=%auto_compile_flags% -gdwarf && echo [dwarf debug info]
if "%dwarf%"==""  if "%clang%"=="1" set auto_compile_flags=%auto_compile_flags% -gcodeview
if "%pgo%"=="1" (
  where llvm-profdata /q || echo llvm-profdata is not in the PATH || exit /b 1 
  if "%clang%"=="1" (
    if "%pgo_run%" == "1" (
      call llvm-profdata merge %LLVM_PROFILE_FILE% -output=%~dp0build\build.profdata || exit /b 1
      set auto_compile_flags=%auto_compile_flags% -fprofile-use=%~dp0build\build.profdata
      set pgo_run=0
    ) else (
      echo [pgo enabled]
      set auto_compile_flags=%auto_compile_flags% -fprofile-generate -mllvm -vp-counters-per-site=5
      set LLVM_PROFILE_FILE=%~dp0build\build.profraw
      set pgo_run=1
    )
  ) else (
    echo ERROR: PGO build is not supported with current compiler
    exit /b 1
  )
)

:: --- Mix Git Commit ID ------------------------------------------------------
call git rev-parse --is-inside-work-tree >nul 2>&1 && set in_git_tree=1
if "%in_git_tree%"=="1" (
  for /f %%i in ('call git describe --always --dirty')   do set auto_compile_flags=!auto_compile_flags! -DBUILD_GIT_HASH=\"%%i\"
  for /f %%i in ('call git rev-parse HEAD')              do set auto_compile_flags=!auto_compile_flags! -DBUILD_GIT_HASH_FULL=\"%%i\"
)

:: --- Compile/Link Line Definitions ------------------------------------------
set cl_common=     /I..\src\ /I..\local\ /nologo /FC /Z7 /Zc:preprocessor
set cl_debug=      call cl /Od /Ob1 /DBUILD_DEBUG=1 %cl_common% %auto_compile_flags% 
set cl_release=    call cl /O2 /DBUILD_DEBUG=0 %cl_common% %auto_compile_flags%
set cl_link=       /link /MANIFEST:EMBED /INCREMENTAL:NO /pdbaltpath:%%%%_PDB%%%% /NATVIS:"%~dp0\src\natvis\base.natvis" /noexp /nocoffgrpinfo /opt:ref /opt:icf
set cl_out=        /out:
set cl_obj_out=    /Fo:
set cl_linker=     
set clang_common=  -target %clang_target% -I..\src\ -I..\local\ -fdiagnostics-absolute-paths -Wall -ferror-limit=10000
set clang_debug=   call clang -g -O0 -DBUILD_DEBUG=1 -D_DEBUG %clang_common% %auto_compile_flags%
set clang_release= call clang -g -O2 -DBUILD_DEBUG=0 -DNDEBUG %clang_common% %auto_compile_flags%
set clang_link=    -fuse-ld=lld -Xlinker /MANIFEST:EMBED -Xlinker /pdbaltpath:%%%%_PDB%%%% -Xlinker /NATVIS:"%~dp0\src\natvis\base.natvis" -Xlinker /opt:ref -Xlinker /opt:noicf
set clang_out=     -o
set clang_obj_out= -o
set clang_linker=  -Xlinker

:: --- Per-Build Settings -----------------------------------------------------
set link_icon=logo.res
if "%msvc%"=="1"    set linker=%cl_linker%
if "%clang%"=="1"   set linker=%clang_linker%
if "%msvc%"=="1"    set only_compile=/c
if "%clang%"=="1"   set only_compile=-c
if "%msvc%"=="1"    set EHsc=/EHsc
if "%clang%"=="1"   set EHsc=
if "%msvc%"=="1"    set no_aslr=/DYNAMICBASE:NO
if "%clang%"=="1"   set no_aslr=-Wl,/DYNAMICBASE:NO
if "%msvc%"=="1"    set rc=call rc
if "%clang%"=="1"   set rc=call llvm-rc
if "%msvc%"=="1"    set link_dll=/link /DLL
if "%clang%"=="1"   set link_dll=-Xlinker -DLL
if "%msvc%"=="1"    set asm=call ml64 -nologo -c -Zi -Fo
if "%clang%"=="1"   set asm=call llvm-ml -m64 -nologo -c -Fo
if "%msvc%"=="1"    set mklib=call lib -nologo
if "%clang%"=="1"   set mklib=call llvm-lib

:: --- Choose Compile/Link Lines ----------------------------------------------
if "%msvc%"=="1"      set compile_debug=%cl_debug%
if "%msvc%"=="1"      set compile_release=%cl_release%
if "%msvc%"=="1"      set compile_link=%cl_link%
if "%msvc%"=="1"      set out=%cl_out%
if "%msvc%"=="1"      set obj_out=%cl_obj_out%
if "%clang%"=="1"     set compile_debug=%clang_debug%
if "%clang%"=="1"     set compile_release=%clang_release%
if "%clang%"=="1"     set compile_link=%clang_link%
if "%clang%"=="1"     set out=%clang_out%
if "%clang%"=="1"     set obj_out=%clang_obj_out%
if "%debug%"=="1"     set compile=%compile_debug%
if "%release%"=="1"   set compile=%compile_release%

:: --- Prep Directories -------------------------------------------------------
if not exist build mkdir build
if not exist local mkdir local

:: --- Produce Logo Icon File -------------------------------------------------
pushd build
%rc% /nologo /fo logo.res ..\data\logo.rc || exit /b 1
popd

:: --- Build & Run Metaprogram ------------------------------------------------
pushd build
if "%no_meta%"=="" (
  if not exist metagen.exe set meta=1
  if "!meta!"=="1" (
    echo [building metagen]
    if /I "%arch%"=="%host_arch%" (
      %compile_debug% ..\src\metagen\metagen_main.c %compile_link% %out%metagen.exe || exit /b 1
    ) else if "%clang%"=="1" (
      call clang -target !clang_arch_%host_arch%!-pc-windows-msvc -g -O0 -DBUILD_DEBUG=1 -D_DEBUG -I..\src\ -I..\local\ -fdiagnostics-absolute-paths -Wall -Xclang -flto-visibility-public-std -ferror-limit=10000 %auto_compile_flags% ..\src\metagen\metagen_main.c %clang_link% -o metagen.exe || exit /b 1
    ) else (
      echo ERROR: Cross-compiling with MSVC requires existing metagen.exe or `no_meta`.
      exit /b 1
    )
  )
  if exist metagen.exe (
    echo [running metagen]
    metagen.exe || exit /b 1
  )
)
popd

:: --- Assemble BLAKE3 --------------------------------------------------------
if not exist build\blake3.lib if "%arch%" equ "x64" (
  echo [assembling blake3]
  pushd build
  %asm% blake3_sse2_x86-64_windows_msvc.obj   ..\src\third_party\blake3\blake3_sse2_x86-64_windows_msvc.asm   || exit /b 1
  %asm% blake3_sse41_x86-64_windows_msvc.obj  ..\src\third_party\blake3\blake3_sse41_x86-64_windows_msvc.asm  || exit /b 1
  %asm% blake3_avx2_x86-64_windows_msvc.obj   ..\src\third_party\blake3\blake3_avx2_x86-64_windows_msvc.asm   || exit /b 1
  %asm% blake3_avx512_x86-64_windows_msvc.obj ..\src\third_party\blake3\blake3_avx512_x86-64_windows_msvc.asm || exit /b 1
  %mklib% -out:blake3.lib blake3_*_msvc.obj                                                                   || exit /b 1
  popd
)

:: --- Assemble zstd ----------------------------------------------------------
set zstd_lib=zstd_%arch%.lib
set need_zstd=0
for %%t in (raddbg raddbg_non_graphical radlink radbin torture) do if "!%%t!"=="1" set need_zstd=1
if "%need_zstd%"=="1" if not exist build\%zstd_lib% (
  echo [building %zstd_lib%]
  pushd build
  %compile_release% %only_compile% ..\src\third_party\zstd\zstd_build.c %obj_out%zstd_%arch%.obj || exit /b 1
  %mklib% -out:%zstd_lib% zstd_%arch%.obj || exit /b 1
  popd
)

:: --- Set up Oodle SDK -------------------------------------------------------
if "%oodle%"=="1" (
  set "oodle_sdk_path=%OODLE_SDK_DIR%"
  if not defined oodle_sdk_path (
    for /d %%d in ("%~dp0local\oodle2*") do (
      if exist "%%~fd\win\include\oodle2.h" (
        if defined oodle_sdk_path (
          echo Multiple Oodle SDKs found: "!oodle_sdk_path!" and "%%~fd\win"
          echo Set OODLE_SDK_DIR to select the SDK root.
          exit /b 1
        )
        set "oodle_sdk_path=%%~fd\win"
      )
    )
  )
  if not defined oodle_sdk_path (
    echo Oodle SDK not found. Put an oodle2* SDK with a win subdirectory in "%~dp0local" or set OODLE_SDK_DIR.
    exit /b 1
  )
  if exist "!oodle_sdk_path!\win\include\oodle2.h" set "oodle_sdk_path=!oodle_sdk_path!\win"
  for %%d in ("!oodle_sdk_path!") do set "oodle_sdk_path=%%~fd"
  if not exist "!oodle_sdk_path!\include\oodle2.h" (
    echo Oodle SDK directory "!oodle_sdk_path!" must contain include\oodle2.h
    exit /b 1
  )
  echo [Oodle SDK: !oodle_sdk_path!]
  set "compile=!compile! -DOODLE_SDK=1 -I"!oodle_sdk_path!\include" -DOODLE_STATIC"
  set LINK=/LIBPATH:!oodle_sdk_path!\static_lib
)

:: --- Build Everything (@build_targets) --------------------------------------
pushd build
if "%raddbg%"=="1"                     set didbuild=1 && %compile% -DRDI_USE_ZSTD=1 ..\src\raddbg\raddbg_main.c %zstd_lib% %compile_link% %link_icon% %out%raddbg.exe || exit /b 1
if "%raddbg_non_graphical%"=="1"       set didbuild=1 && %compile% -DRDI_USE_ZSTD=1 -DWM_STUB=1 -DR_BACKEND=R_BACKEND_STUB ..\src\raddbg\raddbg_main.c %zstd_lib% %compile_link% %link_icon% %out%raddbg_non_graphical.exe || exit /b 1
if "%com_shim%"=="1"                   set didbuild=1 && %compile% ..\src\com_shim\com_shim_main.c                           %compile_link% %out%com_shim.exe || exit /b 1
if "%raddbg_server%"=="1"              set didbuild=1 && %compile% ..\src\raddbg_server\raddbg_server_main.c                 %compile_link% %out%raddbg_server.exe || exit /b 1
if "%radlink%"=="1"                    set didbuild=1 && %compile% -DRDI_USE_ZSTD=1 ..\src\linker\lnk.c %zstd_lib% %compile_link% %linker% /NOIMPLIB %linker% /NATVIS:"%~dp0\src\linker\linker.natvis" %out%radlink.exe || exit /b 1
if "%radbin%"=="1"                     set didbuild=1 && %compile% -DRDI_USE_ZSTD=1 ..\src\radbin\radbin_main.c %zstd_lib% %compile_link% %out%radbin.exe || exit /b 1
if "%raddump%"=="1"                    set didbuild=1 && %compile% ..\src\raddump\raddump_main.c                             %compile_link% %out%raddump.exe || exit /b 1
if "%ryan_scratch%"=="1"               set didbuild=1 && %compile% ..\src\scratch\ryan_scratch.c %compile_link% %out%ryan_scratch.exe || exit /b 1
if "%textperf%"=="1"                   set didbuild=1 && %compile% ..\src\scratch\textperf.c                                 %compile_link% %out%textperf.exe || exit /b 1
if "%convertperf%"=="1"                set didbuild=1 && %compile% ..\src\scratch\convertperf.c                              %compile_link% %out%convertperf.exe || exit /b 1
if "%debugstringperf%"=="1"            set didbuild=1 && %compile% ..\src\scratch\debugstringperf.c                          %compile_link% %out%debugstringperf.exe || exit /b 1
if "%parse_inline_sites%"=="1"         set didbuild=1 && %compile% ..\src\scratch\parse_inline_sites.c                       %compile_link% %out%parse_inline_sites.exe || exit /b 1
if "%strip_lib_debug%"=="1"            set didbuild=1 && %compile% ..\src\strip_lib_debug\strip_lib_debug.c                  %compile_link% %out%strip_lib_debug.exe || exit /b 1
if "%mule_main%"=="1"                  set didbuild=1 && del vc*.pdb mule*.pdb && %compile_release% %only_compile% ..\src\mule\mule_inline.cpp %obj_out%mule_inline.obj && %compile_release% %only_compile% ..\src\mule\mule_o2.cpp %obj_out%mule_o2.obj && %compile_debug% %EHsc% ..\src\mule\mule_main.cpp ..\src\mule\mule_c.c mule_inline.obj mule_o2.obj %compile_link% %no_aslr% %out%mule_main.exe || exit /b 1
if "%mule_module%"=="1"                set didbuild=1 && %compile% ..\src\mule\mule_module.cpp                               %link_dll% %out%mule_module.dll || exit /b 1
if "%mule_hotload%"=="1"               set didbuild=1 && %compile% ..\src\mule\mule_hotload_main.c %compile_link% %out%mule_hotload.exe & %compile% ..\src\mule\mule_hotload_module_main.c %compile_link% %link_dll% %out%mule_hotload_module.dll || exit /b 1
if "%torture%"=="1"                    set didbuild=1 && %compile% -DRDI_USE_ZSTD=1 ..\src\torture\torture_main.c %zstd_lib% %compile_link% %out%torture.exe || exit /b1
if "%dwarf_expr_test%"=="1"            set didbuild=1 && %compile% ..\src\torture\dwarf_expr_test.c                          %compile_link% %out%dwarf_expr_test.exe || exit /b1
if "%unit_sizes_from_pdb%"=="1"        set didbuild=1 && %compile% ..\src\scratch\unit_sizes_from_pdb.c                      %compile_link% %out%unit_sizes_from_pdb.exe || exit /b1
if "%mule_peb_trample%"=="1" (
  set didbuild=1
  if exist mule_peb_trample.exe move mule_peb_trample.exe mule_peb_trample_old_%random%.exe
  if exist mule_peb_trample_new.pdb move mule_peb_trample_new.pdb mule_peb_trample_old_%random%.pdb
  if exist mule_peb_trample_new.rdi move mule_peb_trample_new.rdi mule_peb_trample_old_%random%.rdi
  %compile% ..\src\mule\mule_peb_trample.c %compile_link% %out%mule_peb_trample_new.exe || exit /b 1
  move mule_peb_trample_new.exe mule_peb_trample.exe
)
if "%radcobj%"=="1" (
  set didbuild=1
  set radcobj_crt=
  if "%msvc%"=="1" set radcobj_crt=/Zl
  %compile% !radcobj_crt! %only_compile% ..\src\linker\radcobj_main.c %obj_out%radcobj.obj || exit /b 1
  %~dp0build\prelink.exe /nod /include:radcobj_match_magic /include:radcobj_validate /include:radcobj_encode /include:radcobj_decode_range /include:radcobj_decode /include:radcobj_raw_view %~dp0build\blake3.lib %~dp0build\radcobj.obj /out:prelink.radcobj.obj || exit /b1
  %mklib% -out:radcobj.lib %~dp0build\prelink.radcobj.obj || exit /b 1
)
popd

:: --- Set Up Debugger Com Shim -----------------------------------------------
pushd build
if "%raddbg_com_shim%"=="1" copy /y com_shim.exe raddbg.com
popd

:: --- Warn On No Builds ------------------------------------------------------
if "%didbuild%"=="" (
  echo [WARNING] no valid build target specified; must use build target names as arguments to this script, like `build raddbg` or `build rdi_from_pdb`.
  exit /b 1
)

:: --- PGO Run ----------------------------------------------------------------
if "%pgo_run%"=="1" (
  if "%radlink%"=="1" (
    pushd local\lyra_pgo
    call %~dp0build\radlink @lyra.rsp || exit /b 1
    popd
  )
  goto restart
)

:: --- Warn On Debug Builds (if debug not explicitly specified) ---------------
if "%debug_implicit%"=="1" (
  echo [INFO] Debug build complete. For a faster build, call this script with the `release` argument; this will take significantly longer than a debug build.
)
