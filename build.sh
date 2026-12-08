#!/bin/bash
set -eu
cd "$(dirname "$0")"

# --- Platform & Arguments ----------------------------------------------------
platform="$(uname -s)"
arch="$(uname -m)"
auto_compile_flags=""
for arg in "$@"; do declare $arg='1'; done
if [[ "$#" == "0" || ( "$#" == "1" && "${release:-0}" == "1" ) ]]; then
  if [[ "$platform" == "Darwin" ]]; then radbin='1'; else raddbg='1'; fi
fi
if [[ "${asan:-0}" == "1" ]]; then
  echo "[asan enabled]"
  auto_compile_flags="$auto_compile_flags -fsanitize=address"
fi

# --- Mix Git Commit ID -------------------------------------------------------
if git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  git_hash="${RADDBG_GIT_HASH:-$(git describe --always --dirty)}"
  git_hash_full="${RADDBG_GIT_HASH_FULL:-$(git rev-parse HEAD)}"
else
  git_hash="${RADDBG_GIT_HASH:-}"
  git_hash_full="${RADDBG_GIT_HASH_FULL:-}"
fi
if [[ -n "$git_hash" ]];      then auto_compile_flags="$auto_compile_flags -DBUILD_GIT_HASH=\"$git_hash\""; fi
if [[ -n "$git_hash_full" ]]; then auto_compile_flags="$auto_compile_flags -DBUILD_GIT_HASH_FULL=\"$git_hash_full\""; fi

# --- Compile/Link Line Definitions -------------------------------------------
cc_cflags_gcc=""
cc_cflags_clang=" -fdiagnostics-absolute-paths -Wno-for-loop-analysis -Wno-incompatible-pointer-types-discards-qualifiers -Wno-initializer-overrides -Wno-compare-distinct-pointer-types -Wno-single-bit-bitfield-constant-conversion -Wno-deprecated-declarations -Wno-writable-strings -Wno-unknown-warning-option -Wno-deprecated-register -Wno-unused-local-typedef"
cc_common="${auto_compile_flags} -I../src/ -I../local/ -g -Wall -Wno-missing-braces -Wno-unused-function -Wno-unused-variable -Wno-unused-but-set-variable -Wno-unused-value -D_USE_MATH_DEFINES -Dgnu_printf=printf"
cc_link="-lpthread -lm"

if [[ "$platform" == "Darwin" ]]; then
  cc_common="$cc_common -mmacosx-version-min=${MACOSX_DEPLOYMENT_TARGET:-11.0}"
  if [[ "$arch" == "x86_64" ]]; then
    cc_common="$cc_common -mcx16"
    cc_cflags_clang="$cc_cflags_clang -msse2"
  fi
else
  cc_common="$cc_common -mcx16 -D_GNU_SOURCE -Dstrdup=_strdup"
  cc_cflags_clang="$cc_cflags_clang -msse2"
  cc_link="$cc_link -lrt -ldl"
fi

cc_debug="-g -O0 -DBUILD_DEBUG=1 ${cc_common}"
cc_release="-g -O2 -DBUILD_DEBUG=0 ${cc_common}"

# --- Per-Build Settings ------------------------------------------------------
cc_link_dll="-fPIC"

# --- External Libraries ------------------------------------------------------
# sudo apt install -y pkg-config libfreetype6-dev libx11-dev libxext-dev libxfixes-dev libxrandr-dev libgl-dev libegl-dev
if [[ "$platform" == "Linux" ]]; then
  if [[ -x "$(command -v pkg-config)" ]]; then
    cc_font_provider="$(pkg-config --cflags --libs freetype2)"
    cc_os_gfx="$(pkg-config --cflags --libs x11 xext xfixes xrandr)"
    cc_render="$(pkg-config --cflags --libs gl egl)"
  else
    cc_font_provider="-I/usr/include/freetype2 -lfreetype"
    cc_os_gfx="-lX11 -lXext -lXfixes -lXrandr"
    cc_render="-lGL -lEGL"
  fi
fi

# --- Icons -------------------------------------------------------------------
cc_icon="-DLNX_WM_ICON=1"

# --- Choose Compile/Link Lines -----------------------------------------------
if   [[ "${gcc:-0}"   == "1" ]]; then
  echo "[gcc compile]";
  compiler="${CC:-gcc} $cc_cflags_gcc";
  ar="${AR:-ar}";
elif [[ "${clang:-1}" == "1" ]]; then
  echo "[clang compile]";
  compiler="${CC:-clang} $cc_cflags_clang";
  if [[ "$platform" == "Darwin" ]]; then
    ar="${AR:-ar}";
  else
      ar="${AR:-llvm-ar}"
  fi;
fi

if   [[ "${release:-0}" == "1" ]]; then echo "[release mode]"; compile="$compiler $cc_release";
elif [[ "${debug:-1}"   == "1" ]]; then echo "[debug mode]";   compile="$compiler $cc_debug";
fi

oodle_flags=()
compile() {
  if [[ "$platform" == "Darwin" ]]; then
    $compile "${oodle_flags[@]+"${oodle_flags[@]}"}" "$@"
  else
    $compile "${oodle_flags[@]+"${oodle_flags[@]}"}" -Wl,--start-group "$@" blake3.a -latomic -Wl,--end-group
  fi
}

# --- Prep Directories --------------------------------------------------------
mkdir -p build local

# --- Build & Run Metaprogram -------------------------------------------------
cd build
if [[ ! -f metagen ]]; then meta='1'; fi
if [[ "${meta:-0}" == "1" ]]; then
  echo "[building metagen]"
  $compiler $cc_debug ../src/metagen/metagen_main.c $cc_link -o metagen
fi
if [[ -z "${no_meta+x}" ]]; then
  ./metagen
fi
cd ..

# --- Assemble BLAKE3 ---------------------------------------------------------
if [[ "$platform" != "Darwin" && ! -f "build/blake3.a" ]]; then
  echo "[assembling blake3]"
  $compiler -c -g -o build/blake3_sse2_x86-64_unix.o   src/third_party/blake3/blake3_sse2_x86-64_unix.S
  $compiler -c -g -o build/blake3_sse41_x86-64_unix.o  src/third_party/blake3/blake3_sse41_x86-64_unix.S
  $compiler -c -g -o build/blake3_avx2_x86-64_unix.o   src/third_party/blake3/blake3_avx2_x86-64_unix.S
  $compiler -c -g -o build/blake3_avx512_x86-64_unix.o src/third_party/blake3/blake3_avx512_x86-64_unix.S
  $ar rs build/blake3.a build/blake3_*_unix.o
fi

# --- Assemble zstd -----------------------------------------------------------
need_zstd=0
for target in raddbg raddbg_non_graphical radlink radbin torture; do
  if [[ "${!target:-0}" == "1" ]]; then need_zstd=1; fi
done
if [[ "$need_zstd" == "1" && ! -f "build/zstd.a" ]]; then
  echo "[building zstd]"
  cd build
  $compiler $cc_release -c ../src/third_party/zstd/zstd.c -o zstd.o
  $ar rcs zstd.a zstd.o
  cd ..
fi

# --- Set up Oodle SDK -------------------------------------------------------
if [[ "${oodle:-0}" == "1" ]]; then
  oodle_sdk_path="${OODLE_SDK_DIR:-}"
  if [[ -z "$oodle_sdk_path" ]]; then
    for sdk in "$PWD"/local/oodle2*; do
      if [[ -f "$sdk/linux/include/oodle2.h" ]]; then
        if [[ -n "$oodle_sdk_path" ]]; then
          echo "Multiple Oodle SDKs found: $oodle_sdk_path and $sdk/linux" >&2
          echo "Set OODLE_SDK_DIR to select the SDK root." >&2
          exit 1
        fi
        oodle_sdk_path="$sdk/linux"
      fi
    done
  fi
  if [[ -z "$oodle_sdk_path" ]]; then
    echo "Oodle SDK not found. Put an oodle2* SDK with a linux subdirectory in $PWD/local or set OODLE_SDK_DIR." >&2
    exit 1
  fi
  if [[ -f "$oodle_sdk_path/linux/include/oodle2.h" ]]; then
    oodle_sdk_path="$oodle_sdk_path/linux"
  fi
  if [[ ! -f "$oodle_sdk_path/include/oodle2.h" ]]; then
    echo "Oodle SDK directory '$oodle_sdk_path' must contain include/oodle2.h" >&2
    exit 1
  fi
  oodle_sdk_path="$(cd "$oodle_sdk_path" && pwd)"
  echo "[Oodle SDK: $oodle_sdk_path]"
  # Keep the include path as one argument, including when it contains spaces.
  oodle_flags=(-DOODLE_SDK=1 "-I$oodle_sdk_path/include")
  for library in "$oodle_sdk_path"/lib/liboo2corelinux64.so "$oodle_sdk_path"/lib/liboo2corelinux64.so.*; do
    if [[ -f "$library" ]]; then
      cp -- "$library" "$PWD/build/"
    fi
  done
fi

# --- Build Everything (@build_targets) ---------------------------------------
cd build
if [[ "${radcobj:-0}" == "1" ]]; then
  didbuild=1
  $compile "${oodle_flags[@]+"${oodle_flags[@]}"}" -fPIC -c ../src/linker/radcobj_main.c -o radcobj.o
  $ar rcs libradcobj.a radcobj.o
fi
if [[ "${raddbg:-0}"               == "1" ]]; then didbuild=1 && compile -DRDI_USE_ZSTD=1 ../src/raddbg/raddbg_main.c zstd.a $cc_icon $cc_link $cc_os_gfx $cc_render $cc_font_provider -o raddbg; fi
if [[ "${raddbg_non_graphical:-0}" == "1" ]]; then didbuild=1 && compile -DRDI_USE_ZSTD=1 ../src/raddbg/raddbg_main.c zstd.a -DWM_STUB=1 -DR_BACKEND=R_BACKEND_STUB $cc_link $cc_os_gfx $cc_render $cc_font_provider -o raddbg_non_graphical; fi
if [[ "${raddbg_server:-0}"        == "1" ]]; then didbuild=1 && compile ../src/raddbg_server/raddbg_server_main.c $cc_link -o raddbg_server; fi
if [[ "${radbin:-0}"               == "1" ]]; then didbuild=1 && compile -DRDI_USE_ZSTD=1 ../src/radbin/radbin_main.c zstd.a $cc_link -o radbin; fi
if [[ "${radlink:-0}"              == "1" ]]; then didbuild=1 && compile -DRDI_USE_ZSTD=1 ../src/linker/lnk.c zstd.a $cc_link -o radlink; fi
if [[ "${torture:-0}"              == "1" ]]; then didbuild=1 && compile -DRDI_USE_ZSTD=1 ../src/torture/torture_main.c zstd.a $cc_link $cc_os_gfx $cc_render $cc_font_provider -o torture; fi
if [[ "${ryan_scratch:-0}"         == "1" ]]; then didbuild=1 && compile ../src/scratch/ryan_scratch.c $cc_link $cc_os_gfx $cc_render $cc_font_provider -o ryan_scratch; fi
cd ..

# --- Warn On No Builds -------------------------------------------------------
if [[ "${didbuild:-0}" == "0" ]]; then
  echo "[WARNING] no valid build target specified; must use build target names as arguments to this script, like \`./build.sh raddbg\` or \`./build.sh radlink\`."
  exit 1
fi

# --- Warn On Debug Builds (if debug not explicitly specified) ----------------
if [[ -z "${debug+x}" && -z "${release+x}" ]]; then
  echo "[INFO] Debug build complete. For a faster build, call this script with the \`release\` argument (this will take significantly longer than a debug build)."
fi
