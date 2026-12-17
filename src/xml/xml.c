// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef XML_C
#define XML_C

////////////////////////////////
//~ rjf: Lexing

internal XML_Token
xml_token_from_string_off(String8 string, U64 start_off)
{
  XML_Token token = {XML_TokenKind_Null};
  B32 numeric_exponent = 0;
  B32 escaped = 0;
  B32 done = 0;
  for(U64 off = start_off; !done && off <= string.size; off += 1)
  {
    U8 next_byte = (off < string.size ? string.str[off] : 0);
    U8 next2_byte = (off+1 < string.size ? string.str[off+1] : 0);
    U8 next3_byte = (off+2 < string.size ? string.str[off+2] : 0);
    U8 next4_byte = (off+3 < string.size ? string.str[off+3] : 0);
    switch(token.kind)
    {
      //- rjf: no set token kind => look for starters
      default:
      {
        if(next_byte == 0)
        {
          done = 1;
        }
        else if(next_byte <= 32)
        {
          token.kind = XML_TokenKind_Whitespace;
          token.range.min = token.range.max = off;
        }
        else if(next_byte == '$' || next_byte == '_' ||
                ('A' <= next_byte && next_byte <= 'Z') ||
                ('a' <= next_byte && next_byte <= 'z'))
        {
          token.kind = XML_TokenKind_Identifier;
          token.range.min = token.range.max = off;
        }
        else if(('0' <= next_byte && next_byte <= '9') ||
                (next_byte == '.' && '0' <= next2_byte && next2_byte <= '9') ||
                (next_byte == '-' && '0' <= next2_byte && next2_byte <= '9') ||
                (next_byte == '-' && next2_byte == '.' && '0' <= next3_byte && next3_byte <= '9'))
        {
          token.kind = XML_TokenKind_Numeric;
          token.range.min = token.range.max = off;
        }
        else if(next_byte == '\'')
        {
          token.kind = XML_TokenKind_CharLiteral;
          token.range.min = token.range.max = off;
        }
        else if(next_byte == '"')
        {
          token.kind = XML_TokenKind_StringLiteral;
          token.range.min = token.range.max = off;
        }
        else if(next_byte == '<' && next2_byte == '!' && next3_byte == '-' && next4_byte == '-')
        {
          token.kind = XML_TokenKind_Comment;
          token.range.min = off;
          token.range.max = off+3;
        }
        else if(next_byte == '~' || next_byte == '!' || next_byte == '%' ||
                next_byte == '^' || next_byte == '&' || next_byte == '*' ||
                next_byte == '(' || next_byte == ')' || next_byte == '[' ||
                next_byte == ']' || next_byte == '{' || next_byte == '}' ||
                next_byte == '-' || next_byte == '=' || next_byte == '+' ||
                next_byte == ':' || next_byte == ';' || next_byte == ',' ||
                next_byte == '.' || next_byte == '<' || next_byte == '>' ||
                next_byte == '/' || next_byte == '?' || next_byte == '#' ||
                next_byte == '@' || next_byte == '|')
        {
          token.kind = XML_TokenKind_Symbol;
          token.range.min = token.range.max = off;
        }
      }break;
      
      //- rjf: active tokens -> seek enders
      case XML_TokenKind_Whitespace:
      if(next_byte > 32)
      {
        done = 1;
        token.range.max = off;
      }break;
      case XML_TokenKind_Comment:
      if(next_byte == '-' && next2_byte == '-' && next3_byte == '>')
      {
        done = 1;
        token.range.max = off+3;
      }break;
      case XML_TokenKind_Identifier:
      {
        if((next_byte < 'a' || 'z' < next_byte) &&
           (next_byte < 'A' || 'Z' < next_byte) &&
           (next_byte < '0' || '9' < next_byte) &&
           next_byte != '$' &&
           next_byte != '_' &&
           next_byte != '-' &&
           next_byte != ':' &&
           next_byte != '@')
        {
          done = 1;
          token.range.max = off;
        }
      }break;
      case XML_TokenKind_Numeric:
      {
        if(numeric_exponent && (next_byte == '+' || next_byte == '-')){}
        else if((next_byte < 'a' || 'z' < next_byte) &&
                (next_byte < 'A' || 'Z' < next_byte) &&
                (next_byte < '0' || '9' < next_byte) &&
                next_byte != '.' &&
                next_byte != ':')
        {
          done = 1;
          token.range.max = off;
        }
        else
        {
          numeric_exponent = (next_byte == 'e');
        }
      }break;
      case XML_TokenKind_Symbol:
      {
        done = 1;
        token.range.max = token.range.min + 1;
      }break;
      case XML_TokenKind_CharLiteral:
      case XML_TokenKind_StringLiteral:
      {
        if(!escaped && next_byte == '\\')
        {
          escaped = 1;
        }
        else if(escaped)
        {
          escaped = 0;
        }
        else if(!escaped && ((next_byte == '"' && token.kind == XML_TokenKind_StringLiteral) ||
                             (next_byte == '\'' && token.kind == XML_TokenKind_CharLiteral)))
        {
          done = 1;
          token.range.max = off+1;
        }
      }break;
    }
    if(token.range.max > off+1)
    {
      off += (token.range.max - (off+1));
    }
    if(!done && off == string.size)
    {
      done = 1;
      token.range.max = off;
    }
  }
  return token;
}

internal U64
xml_read_token(String8 string, U64 off, XML_Token *token_out)
{
  XML_Token token = xml_token_from_string_off(string, off);
  if(token_out != 0)
  {
    token_out[0] = token;
  }
  U64 result = dim_1u64(token.range);
  return result;
}

internal B32
xml_try_token(String8 string, XML_TokenKind kind, String8 expected_string, U64 *off_out, XML_Token *token_out)
{
  B32 result = 0;
  U64 off = off_out[0];
  for(;;)
  {
    XML_Token next_token = {XML_TokenKind_Null};
    off += xml_read_token(string, off, &next_token);
    if(next_token.kind == kind && (expected_string.size == 0 || str8_match(str8_substr(string, next_token.range), expected_string, 0)))
    {
      result = 1;
      if(token_out != 0)
      {
        token_out[0] = next_token;
      }
      break;
    }
    else if(next_token.kind != XML_TokenKind_Comment && next_token.kind != XML_TokenKind_Whitespace)
    {
      break;
    }
  }
  if(result && off_out != 0)
  {
    off_out[0] = off;
  }
  return result;
}

////////////////////////////////
//~ rjf: Parsing

internal XML_Piece
xml_piece_from_string(Arena *arena, String8 string)
{
  XML_Piece piece = {XML_PieceKind_Null, {0}, &xml_att_nil, &xml_att_nil};
  {
    U64 off = 0;
    
    //- rjf: parse marker openers
    XML_Token tag_name_token = {XML_TokenKind_Null};
    if(xml_try_token(string, XML_TokenKind_Symbol, s("<"), &off, 0))
    {
      //- rjf: <[identifier] => new tag is opened; <?[identifier] => processing instruction
      if(xml_try_token(string, XML_TokenKind_Identifier, s(""), &off, &tag_name_token))
      {
        piece.kind = XML_PieceKind_TagOpen;
      }
      else if(xml_try_token(string, XML_TokenKind_Symbol, s("?"), &off, 0) &&
              xml_try_token(string, XML_TokenKind_Identifier, s(""), &off, &tag_name_token))
      {
        piece.kind = XML_PieceKind_ProcessingInstruction;
      }
      if(piece.kind != XML_PieceKind_Null)
      {
        // rjf: fill out name
        piece.string = str8_substr(string, tag_name_token.range);
        
        // rjf: read tag attributes
        for(;off < string.size;)
        {
          U64 start_off = off;
          
          // rjf: done on >s or /s or ?s
          U64 closer_off_maybe = off;
          if(xml_try_token(string, XML_TokenKind_Symbol, s("?"), &closer_off_maybe, 0) ||
             xml_try_token(string, XML_TokenKind_Symbol, s("/"), &closer_off_maybe, 0) ||
             xml_try_token(string, XML_TokenKind_Symbol, s(">"), &closer_off_maybe, 0))
          {
            break;
          }
          
          // rjf: parse next attribute
          XML_Token att_name_token = {XML_TokenKind_Null};
          if(xml_try_token(string, XML_TokenKind_Identifier, s(""), &off, &att_name_token))
          {
            String8 att_name = str8_substr(string, att_name_token.range);
            
            // rjf: if we see '=', read value
            String8 att_val = {0};
            if(xml_try_token(string, XML_TokenKind_Symbol, s("="), &off, 0))
            {
              XML_Token att_val_token = {XML_TokenKind_Null};
              if(xml_try_token(string, XML_TokenKind_Identifier, s(""), &off, &att_val_token) ||
                 xml_try_token(string, XML_TokenKind_StringLiteral, s(""), &off, &att_val_token) ||
                 xml_try_token(string, XML_TokenKind_CharLiteral, s(""), &off, &att_val_token))
              {
                att_val = str8_substr(string, att_val_token.range);
                if(att_val.size != 0) switch(att_val_token.kind)
                {
                  default:{}break;
                  case XML_TokenKind_StringLiteral:
                  case XML_TokenKind_CharLiteral:
                  {
                    String8 val_escaped = str8_substr(att_val, r1u64(1, att_val.size-1));
                    att_val = raw_from_escaped_str8(arena, val_escaped);
                  }break;
                }
              }
            }
            
            // rjf: store in piece
            XML_Att *att = push_array(arena, XML_Att, 1);
            DLLPushBack_NPZ(&xml_att_nil, piece.first_att, piece.last_att, att, next, prev);
            att->key = att_name;
            att->val = att_val;
          }
          
          // rjf: no progress? -> increment
          if(off == start_off)
          {
            off += 1;
          }
        }
        
        // rjf: /> -> self-closing tag
        if(xml_try_token(string, XML_TokenKind_Symbol, s("/"), &off, 0) &&
           xml_try_token(string, XML_TokenKind_Symbol, s(">"), &off, 0))
        {
          piece.kind = XML_PieceKind_TagOpenAndClose;
        }
        
        // rjf: ?> -> closing of processing instruction
        if(xml_try_token(string, XML_TokenKind_Symbol, s("?"), &off, 0) &&
           xml_try_token(string, XML_TokenKind_Symbol, s(">"), &off, 0))
        {
          // NOTE(rjf): no-op
        }
        
        // rjf: > -> close marker
        xml_try_token(string, XML_TokenKind_Symbol, s(">"), &off, 0);
      }
      
      //- rjf: </[identifier] => existing tag is closed
      else if(xml_try_token(string, XML_TokenKind_Symbol, s("/"), &off, 0) &&
              xml_try_token(string, XML_TokenKind_Identifier, s(""), &off, &tag_name_token))
      {
        // rjf: fill piece
        piece.kind = XML_PieceKind_TagClose;
        piece.string = str8_substr(string, tag_name_token.range);
        
        // rjf: > -> close marker
        xml_try_token(string, XML_TokenKind_Symbol, s(">"), &off, 0);
      }
      
      //- rjf: <![CDATA[ => raw character data
      else if(xml_try_token(string, XML_TokenKind_Symbol, s("!"), &off, 0) &&
              xml_try_token(string, XML_TokenKind_Symbol, s("["), &off, 0) &&
              xml_try_token(string, XML_TokenKind_Identifier, s("CDATA"), &off, 0) &&
              xml_try_token(string, XML_TokenKind_Symbol, s("["), &off, 0))
      {
        // rjf: find ending
        U64 cdata_opl = str8_find_needle(string, off, s("]]>"), 0);
        
        // rjf: fill piece
        piece.kind = XML_PieceKind_Text;
        piece.string = str8_substr(string, r1u64(off, cdata_opl));
        
        // rjf: advance past opl
        off = cdata_opl+3;
      }
    }
    
    //- rjf: plain textual content? -> skip comments; scan until the next opening marker symbol
    else
    {
      // rjf: skip comments
      for(;;)
      {
        XML_Token next_token = xml_token_from_string_off(string, off);
        if(next_token.kind == XML_TokenKind_Comment)
        {
          off = next_token.range.max;
        }
        else
        {
          break;
        }
      }
      
      // rjf: find plain textual content
      U64 text_end = str8_find_needle(string, off, s("<"), 0);
      piece.kind = XML_PieceKind_Text;
      piece.string = str8_substr(string, r1u64(off, text_end));
      off = text_end;
    }
    
    //- rjf: fill advance
    piece.advance = off;
  }
  return piece;
}

////////////////////////////////
//~ rjf: String -> Tree One-Shot Parser

internal XML_Node *
xml_tree_from_string(Arena *arena, String8 string)
{
  XML_Node *root = &xml_node_nil;
  {
    XML_Node *active_parent = &xml_node_nil;
    for(U64 off = 0; off < string.size;)
    {
      U64 start_off = off;
      XML_Piece piece = xml_piece_from_string(arena, str8_skip(string, off));
      switch(piece.kind)
      {
        default:{}break;
        
        //- rjf: node generators
        case XML_PieceKind_TagOpen:
        case XML_PieceKind_TagOpenAndClose:
        case XML_PieceKind_Text:
        {
          XML_Node *node = push_array(arena, XML_Node, 1);
          node->first = node->last = node->next = node->prev = &xml_node_nil;
          node->parent = active_parent;
          node->kind = (piece.kind == XML_PieceKind_Text) ? XML_NodeKind_Text : XML_NodeKind_Tag;
          node->string = piece.string;
          node->first_att = piece.first_att;
          node->last_att = piece.last_att;
          if(active_parent != &xml_node_nil)
          {
            DLLPushBack_NPZ(&xml_node_nil, active_parent->first, active_parent->last, node, next, prev);
          }
          else
          {
            root = node;
          }
          if(piece.kind == XML_PieceKind_TagOpen)
          {
            active_parent = node;
          }
        }break;
        
        //- rjf: node enders
        case XML_PieceKind_TagClose:
        {
          for(B32 done = 0; !done && active_parent != &xml_node_nil; active_parent = active_parent->parent)
          {
            if(str8_match(piece.string, active_parent->string, 0))
            {
              done = 1;
            }
          }
        }break;
      }
      off += piece.advance;
      if(off == start_off)
      {
        off += 1;
      }
      if(root != &xml_node_nil && active_parent == &xml_node_nil)
      {
        break;
      }
    }
  }
  return root;
}

////////////////////////////////
//~ rjf: Tree Introspection

internal void
xml_node_ptr_list_push(Arena *arena, XML_NodePtrList *list, XML_Node *v)
{
  XML_NodePtrNode *n = push_array(arena, XML_NodePtrNode, 1);
  SLLQueuePush(list->first, list->last, n);
  list->count += 1;
  n->v = v;
}

internal XML_Node *
xml_child_from_string(XML_Node *node, String8 string)
{
  XML_Node *result = &xml_node_nil;
  for XML_EachNode(child, node->first)
  {
    if(str8_match(child->string, string, 0))
    {
      result = child;
      break;
    }
  }
  return result;
}

internal XML_NodePtrList
xml_child_list_from_string(Arena *arena, XML_Node *node, String8 string)
{
  XML_NodePtrList list = {0};
  for XML_EachNode(child, node->first)
  {
    if(str8_match(child->string, string, 0))
    {
      xml_node_ptr_list_push(arena, &list, child);
    }
  }
  return list;
}

internal String8
xml_att_val_from_node_key(XML_Node *node, String8 key)
{
  String8 result = {0};
  for(XML_Att *att = node->first_att; att != &xml_att_nil; att = att->next)
  {
    if(str8_match(att->key, key, 0))
    {
      result = att->val;
      break;
    }
  }
  return result;
}

internal XML_NodeRec
xml_node_rec_depth_first(XML_Node *node, XML_Node *subtree_root, U64 child_off, U64 sib_off)
{
  XML_NodeRec rec = {0};
  rec.next = &xml_node_nil;
  if(*MemberFromOffset(XML_Node **, node, child_off) != &xml_node_nil)
  {
    rec.next = *MemberFromOffset(XML_Node **, node, child_off);
    rec.push_count = 1;
  }
  else for(XML_Node *p = node; (p != &xml_node_nil) && p != subtree_root; p = p->parent, rec.pop_count += 1)
  {
    if(*MemberFromOffset(XML_Node **, p, sib_off) != &xml_node_nil)
    {
      rec.next = *MemberFromOffset(XML_Node **, p, sib_off);
      break;
    }
  }
  return rec;
}

#endif // XML_C
