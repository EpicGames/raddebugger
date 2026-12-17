// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef XML_H
#define XML_H

////////////////////////////////
//~ rjf: Lexing

typedef enum XML_TokenKind
{
  XML_TokenKind_Null,
  XML_TokenKind_Whitespace,
  XML_TokenKind_Comment,
  XML_TokenKind_Identifier,
  XML_TokenKind_Numeric,
  XML_TokenKind_Symbol,
  XML_TokenKind_CharLiteral,
  XML_TokenKind_StringLiteral,
  XML_TokenKind_COUNT
}
XML_TokenKind;

typedef struct XML_Token XML_Token;
struct XML_Token
{
  XML_TokenKind kind;
  U32 unused;
  Rng1U64 range;
};

internal XML_Token xml_token_from_string_off(String8 string, U64 start_off);
internal U64 xml_read_token(String8 string, U64 off, XML_Token *token_out);
internal B32 xml_try_token(String8 string, XML_TokenKind kind, String8 expected_string, U64 *off_out, XML_Token *token_out);

////////////////////////////////
//~ rjf: Iterative Parser

typedef struct XML_Att XML_Att;
struct XML_Att
{
  XML_Att *next;
  XML_Att *prev;
  String8 key;
  String8 val;
};

typedef enum XML_PieceKind
{
  XML_PieceKind_Null,
  XML_PieceKind_Text,
  XML_PieceKind_ProcessingInstruction,
  XML_PieceKind_TagOpen,
  XML_PieceKind_TagClose,
  XML_PieceKind_TagOpenAndClose,
  XML_PieceKind_COUNT
}
XML_PieceKind;

typedef struct XML_Piece XML_Piece;
struct XML_Piece
{
  XML_PieceKind kind;
  String8 string;
  XML_Att *first_att;
  XML_Att *last_att;
  U64 advance;
};

global read_only XML_Att xml_att_nil = {&xml_att_nil, &xml_att_nil};

internal XML_Piece xml_piece_from_string(Arena *arena, String8 string);

////////////////////////////////
//~ rjf: String -> Tree One-Shot Parser

typedef enum XML_NodeKind
{
  XML_NodeKind_Null,
  XML_NodeKind_Tag,
  XML_NodeKind_Text,
  XML_NodeKind_COUNT
}
XML_NodeKind;

typedef struct XML_Node XML_Node;
struct XML_Node
{
  XML_Node *first;
  XML_Node *last;
  XML_Node *next;
  XML_Node *prev;
  XML_Node *parent;
  XML_NodeKind kind;
  String8 string;
  XML_Att *first_att;
  XML_Att *last_att;
};

global read_only XML_Node xml_node_nil = {&xml_node_nil, &xml_node_nil, &xml_node_nil, &xml_node_nil, &xml_node_nil, XML_NodeKind_Null, {0}, &xml_att_nil, &xml_att_nil};
#define XML_EachNode(it, first) (XML_Node *it = first; ((it) != &xml_node_nil); it = it->next)

internal XML_Node *xml_tree_from_string(Arena *arena, String8 string);

////////////////////////////////
//~ rjf: Tree Introspection

typedef struct XML_NodePtrNode XML_NodePtrNode;
struct XML_NodePtrNode
{
  XML_NodePtrNode *next;
  XML_Node *v;
};

typedef struct XML_NodePtrList XML_NodePtrList;
struct XML_NodePtrList
{
  XML_NodePtrNode *first;
  XML_NodePtrNode *last;
  U64 count;
};

internal void xml_node_ptr_list_push(Arena *arena, XML_NodePtrList *list, XML_Node *v);

internal XML_Node *xml_child_from_string(XML_Node *node, String8 string);
internal XML_NodePtrList xml_child_list_from_string(Arena *arena, XML_Node *node, String8 string);
internal String8 xml_att_val_from_node_key(XML_Node *node, String8 key);

typedef struct XML_NodeRec XML_NodeRec;
struct XML_NodeRec
{
  XML_Node *next;
  S32 push_count;
  S32 pop_count;
};
internal XML_NodeRec xml_node_rec_depth_first(XML_Node *node, XML_Node *subtree_root, U64 child_off, U64 sib_off);
#define xml_node_rec_depth_first_pre(node, subtree_root) xml_node_rec_depth_first((node), (subtree_root), MemberOff(XML_Node, first), MemberOff(XML_Node, next))
#define xml_node_rec_depth_first_rev(node, subtree_root) xml_node_rec_depth_first((node), (subtree_root), MemberOff(XML_Node, last), MemberOff(XML_Node, prev))

#endif // XML_H
