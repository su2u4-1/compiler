#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"
#include "lib.h"
#include "target.h"

#define align_up(v, a) (((v) + (a) - 1) / (a) * (a))

typedef struct IR_Symbol IR_Symbol;
typedef struct IR_Scope IR_Scope;

typedef struct IR_TU IR_TU;
typedef struct IR_ExternDecl IR_ExternDecl;
typedef struct IR_FuncDef IR_FuncDef;
typedef struct IR_FuncProto IR_FuncProto;
typedef struct IR_Decl IR_Decl;
typedef struct IR_Initializer IR_Initializer;
typedef struct IR_Type IR_Type;
typedef struct IR_Param IR_Param;
typedef struct IR_Statement IR_Statement;
typedef struct IR_StructUnion IR_StructUnion;
typedef struct IR_Enum IR_Enum;
typedef struct IR_Expression IR_Expression;
typedef struct IR_EnumItem IR_EnumItem;
typedef struct IR_StructUnionDecl IR_StructUnionDecl;
typedef struct IR_CompoundStatement IR_CompoundStatement;

typedef enum {
    SYMBOL_VAR,
    SYMBOL_FUNC,
    SYMBOL_TYPEDEF,
    SYMBOL_ENUM_CONST,
    SYMBOL_TAG,  // struct / union / enum
    SYMBOL_LABEL,
} IR_SymbolKind;

typedef enum {
    LINKAGE_NONE,      // local var, arg, typedef, enum constant
    LINKAGE_INTERNAL,  // top-level static
    LINKAGE_EXTERNAL,  // global var, func, extern
} IR_Linkage;

struct IR_Symbol {
    Token* token;  // location of first declaration
    IR_Type* type;
    Instruction* label;  // for label symbol, set by codegen
    string name;
    uintmax_t align;  // from _Alignas, 0 if not specified
    intmax_t enum_value;
    size_t stack_offset;  // s0 - stack_offset, set by codegen
    IR_SymbolKind kind;
    IR_Linkage linkage;
    bool is_static_storage;
    bool is_register;  // not allow address-of `&`
    bool is_defined;
    bool is_tentative;  // top-level var and not initialized
    bool is_inline;
    bool is_noreturn;
    bool is_thread_local;
};

typedef enum {
    SCOPE_FILE,
    SCOPE_BLOCK,
    SCOPE_PROTO,
} IR_ScopeKind;

struct IR_Scope {
    IR_Scope* parent;
    IR_ScopeKind kind;
    list(IR_Symbol*) names;
    list(IR_Symbol*) tags;
};

struct IR_Expression {
    Token* token;
    IR_Type* type;
    union {
        IR_Symbol* symbol;
        StringLiteral string_literal;
        Integer int_value;  // int | enum constant | char
        Float float_value;
        struct {
            IR_Expression* expr;
            bool is_increment;  // true: ++, false: --
        } postfix;
        struct {
            IR_Expression* expr;
            string op;  // ++ | -- | & | * | - | ~ | !
        } prefix;
        struct {
            IR_Expression* left;
            IR_Expression* right;
            string op;  // + - * / % << >> < > <= >= == != & ^ | && ||
        } binary;
        struct {
            IR_Expression* left;
            IR_Expression* right;
            string op;  // = | *= | /= | %= | += | -= | <<= | >>= | &= | ^= | |=
        } assign;
        struct {
            IR_Expression* cond_expr;
            IR_Expression* true_expr;
            IR_Expression* false_expr;
        } conditional;
        list(IR_Expression*) comma_exprs;
        IR_Expression* cast;
        struct {
            IR_Expression* callee;
            list(IR_Expression*) args;
        } call;
        struct {
            IR_Expression* obj;
            IR_StructUnionDecl* member;
        } member;
        struct {
            IR_Type* type_name;
            list(IR_Initializer*) init_list;
            IR_Symbol* memory;
        } compound_literal;
    } expr;
    enum {
        EXPR_VAR,               // var
        EXPR_STRING,            // string
        EXPR_CONSTANT_INT,      // constant int
        EXPR_CONSTANT_FLOAT,    // constant float
        EXPR_POSTFIX,           // postfix ++ --
        EXPR_PREFIX,            // & * - ~ ! prefix ++ --
        EXPR_BINARY,            // + - * / % << >> < > <= >= == != & ^ | && ||
        EXPR_ASSIGN,            // = += -= *= /= %= <<= >>= &= ^= |=
        EXPR_CONDITIONAL,       // ? :
        EXPR_COMMA,             // ,
        EXPR_CAST,              // (type)
        EXPR_CALL,              // callee(args)
        EXPR_MEMBER,            // obj.member
        EXPR_COMPOUND_LITERAL,  // (type) { init_list }
    } expr_type;
    bool is_lvalue;
};

struct IR_Statement {
    Token* token;
    union {
        IR_CompoundStatement* compound_stmt;
        IR_Expression* expr;
        struct {
            IR_Symbol* symbol;
            IR_Statement* stmt;
        } id_label;
        struct {
            intmax_t value;
            IR_Statement* stmt;
        } case_label;
        IR_Statement* default_label;
        struct {
            IR_Expression* cond_expr;
            IR_Statement* then_stmt;
            IR_Statement* else_stmt;
        } if_stmt;
        struct {
            IR_Expression* cond_expr;
            IR_Statement* body;
            list(IR_Statement*) cases;
            IR_Statement* default_stmt;  // if NULL, then no default statement
        } switch_stmt;
        struct {
            IR_Expression* cond_expr;
            IR_Statement* body;
        } while_stmt;
        struct {
            list(IR_Decl*) init_decls;  // if NULL, then no init_decl and use init_expr
            IR_Expression* init_expr;
            IR_Expression* cond_expr;
            IR_Expression* incr_expr;
            IR_Statement* body;
        } for_stmt;
        IR_Symbol* goto_label;
        IR_Statement* continue_;  // for continue in loop
        IR_Statement* break_;     // for break in loop or switch
        IR_Expression* return_expr;
        IR_Decl* decl;
    } stmt;
    Instruction* label;  // for case and default, set by codegen
    enum {
        IR_STMT_COMPOUND,
        IR_STMT_EXPRESSION,
        IR_STMT_ID_LABEL,
        IR_STMT_CASE_LABEL,
        IR_STMT_DEFAULT_LABEL,
        IR_STMT_IF,
        IR_STMT_SWITCH,
        IR_STMT_WHILE,
        IR_STMT_DO_WHILE,
        IR_STMT_FOR,
        IR_STMT_GOTO,
        IR_STMT_CONTINUE,
        IR_STMT_BREAK,
        IR_STMT_RETURN,
        IR_STMT_DECL,  // only in compound statement
    } stmt_type;
};

struct IR_CompoundStatement {
    Token* token;
    list(IR_Statement*) statements;
    IR_Scope* scope;
};

struct IR_StructUnionDecl {
    Token* token;
    IR_Type* type;
    string name;
    uintmax_t offset;
    intmax_t bitfield_size;
    int bit_offset;
};

struct IR_StructUnion {
    Token* token;
    string name;
    list(IR_StructUnionDecl*) members;  // if NULL, incomplete
    uintmax_t size;
    uintmax_t align;
    bool is_defining;  // for check nested redefinition
};

struct IR_EnumItem {
    Token* token;
    string name;
    intmax_t value;
};

struct IR_Enum {
    Token* token;
    string name;
    list(IR_EnumItem*) items;
};

struct IR_Param {
    Token* token;
    IR_Type* type;
    IR_Symbol* symbol;
};

struct IR_Initializer {
    Token* token;
    uintmax_t offset;
    uintmax_t size;
    IR_Expression* expr;
    intmax_t bitfield_size;
    int bit_offset;
};

typedef enum {
    TYPE_VOID,
    TYPE_BOOL,
    TYPE_CHAR,
    TYPE_U_CHAR,
    TYPE_S_CHAR,
    TYPE_SHORT,
    TYPE_U_SHORT,
    TYPE_INT,
    TYPE_U_INT,
    TYPE_LONG,
    TYPE_U_LONG,
    TYPE_LONG_LONG,
    TYPE_U_LONG_LONG,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_LONG_DOUBLE,
    TYPE_FLOAT_COMPLEX,
    TYPE_DOUBLE_COMPLEX,
    TYPE_LONG_DOUBLE_COMPLEX,
    TYPE_FLOAT_IMAGINARY,
    TYPE_DOUBLE_IMAGINARY,
    TYPE_LONG_DOUBLE_IMAGINARY,
    TYPE_POINTER,
    TYPE_ARRAY,
    TYPE_FUNCTION,
    TYPE_STRUCT,
    TYPE_UNION,
    TYPE_ENUM,
} IR_TypeKind;

struct IR_Type {
    Token* token;
    union {
        void* basic_type;
        IR_Type* pointer_type;
        struct {
            IR_Type* element_type;
            uintmax_t length;
        } array;
        IR_FuncProto* func_type;
        IR_StructUnion* struct_union_type;
        IR_Enum* enum_type;
    } type;
    IR_TypeKind type_kind;
    uintmax_t size;
    uintmax_t align;
    bool is_const;
    bool is_volatile;
    bool is_restrict;
    bool is_atomic;
};

struct IR_FuncDef {
    Token* token;
    IR_FuncProto* proto;
    IR_CompoundStatement* body;
    list(IR_Symbol*) locals;
    list(IR_Symbol*) labels;
};

struct IR_FuncProto {
    Token* token;
    string name;
    list(IR_Param*) params;
    IR_Type* return_type;
    bool is_variadic;
    IR_Scope* scope;
};

struct IR_Decl {
    Token* token;
    IR_Symbol* symbol;
    union {
        list(IR_Initializer*) initializer;
        IR_FuncProto* func_proto;
    } decl;
    bool is_func_proto;
};

struct IR_ExternDecl {
    Token* token;
    union {
        IR_FuncDef* func_def;
        IR_FuncProto* func_proto;
        IR_Decl* var_decl;
    } decl;
    bool is_func;
    bool is_func_def;
};

struct IR_TU {
    Token* token;
    list(IR_ExternDecl*) extern_decls;
    IR_Scope* global_scope;
    list(IR_Symbol*) static_vars;
    string filename;
    int error_count;
};

typedef struct Semantic {
    IR_TU* tu;
    IR_FuncDef* func;
    IR_Scope* scope;
    IR_Statement* switch_stmt;
    IR_Statement* loop_stmt;
    IR_Statement* break_stmt;  // for break in loop or switch
    int error_count;
} Semantic;

IR_TU* semantic_analyze(AST_TU* ast);
uintmax_t get_type_size(IR_Type* type);
uintmax_t get_type_align(IR_Type* type);

#endif  // SEMANTIC_H
