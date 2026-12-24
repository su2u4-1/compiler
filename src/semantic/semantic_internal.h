#ifndef SEMANTIC_HELPER_H
#define SEMANTIC_HELPER_H

#include "lexer.h"
#include "lib.h"
#include "semantic.h"

#define semantic_error(token, msg) report_error(ctx, (token), (msg), false)
#define semantic_warn(token, msg) report_error(ctx, (token), (msg), true)
#define is_char_type(type_) ((type_)->type_kind == TYPE_CHAR || (type_)->type_kind == TYPE_S_CHAR || (type_)->type_kind == TYPE_U_CHAR)
#define type_size(type_) (((type_)->type_kind == TYPE_STRUCT || (type_)->type_kind == TYPE_UNION) ? (type_)->type.struct_union_type->size : (type_)->size)
#define align_up(v, a) (((v) + (a) - 1) / (a) * (a))
#define is_arithmetic_type(type) (is_integer_type(type) || is_floating_type(type))
#define is_scalar_type(type) (is_arithmetic_type(type) || (type)->type_kind == TYPE_POINTER)
#define is_bitfield(e) ((e)->expr_type == EXPR_MEMBER && (e)->expr.member.member->bitfield_size >= 0)

typedef struct {
    IR_Type* type;
    string storage;
    uintmax_t align;
    Token* align_keyword;
    bool is_inline;
    bool is_noreturn;
    bool is_thread_local;
} DeclSpecInfo;

typedef struct {
    ListNode* node;
    ListNode* designator;
    IR_Expression* expr;
} InitCursor;

typedef struct InitNode InitNode;
struct InitNode {
    Token* token;
    IR_Type* type;
    uintmax_t offset;
    IR_Expression* expr;
    IR_StructUnionDecl* member;
    uintmax_t index;
    bool is_set;
    InitNode *head, *tail, *next;
};

// helper

bool is_unsigned_type(IR_Type* type);
void report_error(Semantic* ctx, Token* token, char* msg, bool is_warning);
IR_Scope* create_scope(IR_Scope* parent, IR_ScopeKind kind);
IR_Symbol* create_symbol(Token* token, string name, IR_Type* type, IR_SymbolKind kind);
IR_Symbol* find_symbol(IR_Scope* scope, string name, bool search_names, bool current_only);
IR_Symbol* declare_name(Semantic* ctx, Token* id, IR_Type* type, IR_SymbolKind kind, string storage);
bool eval_const_int(IR_Expression* expr, intmax_t* out);
bool is_complete_type(IR_Type* type);
bool is_integer_type(IR_Type* type);
bool is_floating_type(IR_Type* type);
IR_Type* create_basic_type(Token* token, IR_TypeKind kind, uintmax_t size, uintmax_t align);
IR_Type* create_pointer_type(Token* token, IR_Type* base);
IR_Type* add_qualifier(IR_Type* type, bool is_const, bool is_volatile, bool is_restrict);
IR_Type* remove_qualifier(IR_Type* type);
bool is_null_pointer_constant(IR_Expression* expr);
bool is_compatible_type(IR_Type* a, IR_Type* b);
IR_Expression* cast_to(Semantic* ctx, IR_Expression* expr, IR_Type* type);
IR_Expression* value_convert(Semantic* ctx, IR_Expression* expr);
IR_Expression* convert_for_assignment(Semantic* ctx, IR_Expression* expr, IR_Type* target_type, Token* token);
ListNode* find_member(list(IR_StructUnionDecl*) members, string name);
IR_StructUnionDecl* find_duplicate_member(list(IR_StructUnionDecl*) outer, list(IR_StructUnionDecl*) inner);
void convert_init_tree(InitNode* tree, bool has_base, list(IR_Initializer*) result);
uintmax_t get_type_size(IR_Type* type);
uintmax_t get_type_align(IR_Type* type);
InitNode* create_init_tree(IR_Type* type);

// stmt & expr

IR_Expression* analyze_conditional_expression(Semantic* ctx, AST_ConditionalExpression* node);
IR_Expression* analyze_assignment_expression(Semantic* ctx, AST_AssignmentExpression* node);
IR_CompoundStatement* analyze_compound_stmt(Semantic* ctx, list(AST_DeclStmt*) stmts, Token* token, IR_Scope* scope);

// other

void analyze_initializer(Semantic* ctx, AST_Initializer* node, IR_Type** target_type, InitNode* tree);
IR_Type* analyze_type_name(Semantic* ctx, AST_TypeName* node);
list(IR_Decl*) analyze_var_decl(Semantic* ctx, AST_VarDecl* node);

#endif  // SEMANTIC_HELPER_H
