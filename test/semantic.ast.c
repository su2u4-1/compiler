typedef unsigned long long size_t;
typedef long long ptrdiff_t;
typedef struct {
    long long a;
    long double b;
} max_align_t;
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef long long int64_t;
typedef unsigned long long uint64_t;
typedef unsigned long long uintmax_t;
typedef long long intmax_t;
typedef void *va_list;
void va_start(va_list ap, ...);
void va_end(va_list ap);
typedef struct {
    void *placeholder;
} FILE;
extern FILE *stderr;
FILE *fopen(const char *filename, const char *mode);
int fclose(FILE *stream);
int ferror(FILE *stream);
int fseek(FILE *stream, long offset, int origin);
long ftell(FILE *stream);
void rewind(FILE *stream);
size_t fread(void *buffer, size_t size, size_t count, FILE *stream);
int fputc(int c, FILE *stream);
int fputs(const char *str, FILE *stream);
int fprintf(FILE *stream, const char *format, ...);
int vsnprintf(char *buffer, size_t count, const char *format, va_list args);
void *malloc(size_t size);
void *calloc(size_t count, size_t size);
void free(void *p);
void abort(void);
double strtod(const char *str, char **end);
float strtof(const char *str, char **end);
long double strtold(const char *str, char **end);
size_t strlen(const char *str);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t count);
char *strchr(const char *str, int c);
char *strpbrk(const char *str, const char *accept);
int memcmp(const void *a, const void *b, size_t size);
void *memcpy(void *dst, const void *src, size_t size);
void *memmove(void *dst, const void *src, size_t size);
void *memset(void *dst, int value, size_t size);
typedef char *string;
typedef void *ptr;
void init(void);
string get_source(string path);
string string_splice(string format, ...);
typedef struct MemoryBlock MemoryBlock;
struct MemoryBlock {
    size_t size;
    size_t used;
    char *data;
    MemoryBlock *next;
};
typedef struct StringNode StringNode;
struct StringNode {
    size_t size;
    size_t hash;
    StringNode *next;
    string value;
};
typedef struct {
    StringNode **buckets;
    size_t capacity;
    size_t count;
} StringTable;
extern MemoryBlock *string_memory;
extern MemoryBlock *struct_memory;
void free_all_memory(void);
string create_string(const char *str, size_t len);
ptr alloc_memory(size_t size, _Bool is_struct);
typedef struct ListNode ListNode;
struct ListNode {
    void *data;
    ListNode *next;
};
typedef struct List {
    ListNode *head;
    ListNode *tail;
    int type_id;
} List;
List *list_create(int type_id);
int list_append(List *self, void *item, int type_id);
void *list_pop_front(List *self, int type_id);
void *list_pop_back(List *self, int type_id);
void *list_peek_front(List *self, int type_id);
void *list_peek_back(List *self, int type_id);
enum {
    LIST_TYPE_string,
    LIST_TYPE_ppToken,
    LIST_TYPE_ppMacro,
    LIST_TYPE_ppCondFrame,
    LIST_TYPE_List_ppToken,
    LIST_TYPE_Token,
    LIST_TYPE_AST_ExternDecl,
    LIST_TYPE_AST_DeclSpec,
    LIST_TYPE_AST_InitDecl,
    LIST_TYPE_AST_ParamDecl,
    LIST_TYPE_AST_StructDecl,
    LIST_TYPE_AST_Enumerator,
    LIST_TYPE_AST_InitializerItem,
    LIST_TYPE_AST_Designator,
    LIST_TYPE_AST_StructDeclarator,
    LIST_TYPE_AST_DeclStmt,
    LIST_TYPE_AST_AssignmentExpression,
    LIST_TYPE_AST_GenericAssociation,
    LIST_TYPE_AST_TypeName,
    LIST_TYPE_AST_Symbol,
    LIST_TYPE_IR_Symbol,
    LIST_TYPE_IR_Initializer,
    LIST_TYPE_IR_Statement,
    LIST_TYPE_IR_Param,
    LIST_TYPE_IR_ExternDecl,
    LIST_TYPE_IR_EnumItem,
    LIST_TYPE_IR_StructUnionDecl,
    LIST_TYPE_IR_Decl,
    LIST_TYPE_IR_Expression,
    LIST_TYPE_IR_Type,
};
typedef struct Token Token;
typedef struct ppToken ppToken;
typedef struct ppMacro ppMacro;
typedef struct ppCondFrame ppCondFrame;
typedef struct AST_ExternDecl AST_ExternDecl;
typedef struct AST_DeclSpec AST_DeclSpec;
typedef struct AST_InitDecl AST_InitDecl;
typedef struct AST_ParamDecl AST_ParamDecl;
typedef struct AST_StructDecl AST_StructDecl;
typedef struct AST_Enumerator AST_Enumerator;
typedef struct AST_InitializerItem AST_InitializerItem;
typedef struct AST_Designator AST_Designator;
typedef struct AST_StructDeclarator AST_StructDeclarator;
typedef struct AST_DeclStmt AST_DeclStmt;
typedef struct AST_AssignmentExpression AST_AssignmentExpression;
typedef struct AST_GenericAssociation AST_GenericAssociation;
typedef struct AST_TypeName AST_TypeName;
typedef struct AST_Scope AST_Scope;
typedef struct AST_Symbol AST_Symbol;
typedef struct IR_Symbol IR_Symbol;
typedef struct IR_Initializer IR_Initializer;
typedef struct IR_Statement IR_Statement;
typedef struct IR_Param IR_Param;
typedef struct IR_ExternDecl IR_ExternDecl;
typedef struct IR_EnumItem IR_EnumItem;
typedef struct IR_StructUnionDecl IR_StructUnionDecl;
typedef struct IR_Decl IR_Decl;
typedef struct IR_Expression IR_Expression;
typedef struct IR_Type IR_Type;
typedef List *List_string;
typedef List List_ppToken;
typedef List List_ppMacro;
typedef List List_ppCondFrame;
typedef List List_List_ppToken;
typedef List List_Token;
typedef List List_AST_ExternDecl;
typedef List List_AST_DeclSpec;
typedef List List_AST_InitDecl;
typedef List List_AST_ParamDecl;
typedef List List_AST_StructDecl;
typedef List List_AST_Enumerator;
typedef List List_AST_InitializerItem;
typedef List List_AST_Designator;
typedef List List_AST_StructDeclarator;
typedef List List_AST_DeclStmt;
typedef List List_AST_AssignmentExpression;
typedef List List_AST_GenericAssociation;
typedef List List_AST_TypeName;
typedef List List_AST_Symbol;
typedef List List_IR_Symbol;
typedef List List_IR_Initializer;
typedef List List_IR_Statement;
typedef List List_IR_Param;
typedef List List_IR_ExternDecl;
typedef List List_IR_EnumItem;
typedef List List_IR_StructUnionDecl;
typedef List List_IR_Decl;
typedef List List_IR_Expression;
typedef List List_IR_Type;
extern string keywordList[44];
extern string KEYWORD_ALIGNAS;
extern string KEYWORD_ALIGNOF;
extern string KEYWORD_ATOMIC;
extern string KEYWORD_BOOL;
extern string KEYWORD_COMPLEX;
extern string KEYWORD_GENERIC;
extern string KEYWORD_IMAGINARY;
extern string KEYWORD_NORETURN;
extern string KEYWORD_STATIC_ASSERT;
extern string KEYWORD_THREAD_LOCAL;
extern string KEYWORD_AUTO;
extern string KEYWORD_BREAK;
extern string KEYWORD_CASE;
extern string KEYWORD_CHAR;
extern string KEYWORD_CONST;
extern string KEYWORD_CONTINUE;
extern string KEYWORD_DEFAULT;
extern string KEYWORD_DO;
extern string KEYWORD_DOUBLE;
extern string KEYWORD_ELSE;
extern string KEYWORD_ENUM;
extern string KEYWORD_EXTERN;
extern string KEYWORD_FLOAT;
extern string KEYWORD_FOR;
extern string KEYWORD_GOTO;
extern string KEYWORD_IF;
extern string KEYWORD_INLINE;
extern string KEYWORD_INT;
extern string KEYWORD_LONG;
extern string KEYWORD_REGISTER;
extern string KEYWORD_RESTRICT;
extern string KEYWORD_RETURN;
extern string KEYWORD_SHORT;
extern string KEYWORD_SIGNED;
extern string KEYWORD_SIZEOF;
extern string KEYWORD_STATIC;
extern string KEYWORD_STRUCT;
extern string KEYWORD_SWITCH;
extern string KEYWORD_TYPEDEF;
extern string KEYWORD_UNION;
extern string KEYWORD_UNSIGNED;
extern string KEYWORD_VOID;
extern string KEYWORD_VOLATILE;
extern string KEYWORD_WHILE;
extern string SYMBOL_SEMICOLON;
extern string SYMBOL_COMMA;
extern string SYMBOL_L_BRACE;
extern string SYMBOL_R_BRACE;
extern string SYMBOL_L_PARENTHESIS;
extern string SYMBOL_R_PARENTHESIS;
extern string SYMBOL_L_BRACKET;
extern string SYMBOL_R_BRACKET;
extern string SYMBOL_COLON;
extern string SYMBOL_QUESTION;
extern string SYMBOL_ELLIPSIS;
extern string SYMBOL_DOT;
extern string SYMBOL_ARROW;
extern string SYMBOL_MUL;
extern string SYMBOL_BITWISE_AND;
extern string SYMBOL_ASSIGN;
extern string SYMBOL_INCREMENT;
extern string SYMBOL_DECREMENT;
extern string SYMBOL_ADD;
extern string SYMBOL_SUB;
extern string SYMBOL_DIV;
extern string SYMBOL_MOD;
extern string SYMBOL_LOGICAL_NOT;
extern string SYMBOL_BITWISE_NOT;
extern string SYMBOL_XOR;
extern string SYMBOL_BITWISE_OR;
extern string SYMBOL_LT;
extern string SYMBOL_GT;
extern string SYMBOL_L_SHIFT;
extern string SYMBOL_R_SHIFT;
extern string SYMBOL_LE;
extern string SYMBOL_GE;
extern string SYMBOL_EQ;
extern string SYMBOL_NE;
extern string SYMBOL_LOGICAL_AND;
extern string SYMBOL_LOGICAL_OR;
extern string SYMBOL_ADD_ASSIGN;
extern string SYMBOL_SUB_ASSIGN;
extern string SYMBOL_MUL_ASSIGN;
extern string SYMBOL_DIV_ASSIGN;
extern string SYMBOL_MOD_ASSIGN;
extern string SYMBOL_L_SHIFT_ASSIGN;
extern string SYMBOL_R_SHIFT_ASSIGN;
extern string SYMBOL_AND_ASSIGN;
extern string SYMBOL_XOR_ASSIGN;
extern string SYMBOL_OR_ASSIGN;
extern string SYMBOL_HASH;
extern string SYMBOL_DOUBLE_HASH;
extern string P_DEFINED;
extern string P_DEFINE;
extern string P_UNDEF;
extern string P_IF;
extern string P_IFDEF;
extern string P_IFNDEF;
extern string P_ELIF;
extern string P_ELSE;
extern string P_ENDIF;
extern string P_INCLUDE;
extern string P_LINE;
extern string P_ERROR;
extern string P_PRAGMA;
extern string P_VA_ARGS_;
extern string P_FILE_;
extern string P_LINE_;
extern string P_DATE_;
extern string P_TIME_;
extern string P_STDC_;
extern string P_STDC_VERSION_;
extern string P_STDC_HOSTED_;
extern string P_PRAGMA_;
int hex_digit_value(char c);
typedef enum {
    TV_OK,
    TV_OVERFLOW,
    TV_DIV_BY_ZERO,
    TV_SHIFT_NEGATIVE,
    TV_SHIFT_TOO_LARGE,
    TV_FLOAT_OUT_OF_RANGE,
    TV_FLOAT_UNDERFLOW,
    TV_INVALID_LITERAL,
    TV_LITERAL_FORCED_UNSIGNED,
} TVStatus;
typedef enum {
    TV_LESS,
    TV_EQUAL,
    TV_GREATER,
    TV_UNORDERED,
} TVCompare;
typedef enum FloatSourceType {
    SOURCE_TYPE_FLOAT,
    SOURCE_TYPE_DOUBLE,
    SOURCE_TYPE_LONG_DOUBLE,
} FloatSourceType;
typedef enum IntegerSourceType {
    SOURCE_TYPE_CHAR,
    SOURCE_TYPE_SIGNED_CHAR,
    SOURCE_TYPE_UNSIGNED_CHAR,
    SOURCE_TYPE_SHORT,
    SOURCE_TYPE_UNSIGNED_SHORT,
    SOURCE_TYPE_INT,
    SOURCE_TYPE_UNSIGNED_INT,
    SOURCE_TYPE_LONG,
    SOURCE_TYPE_UNSIGNED_LONG,
    SOURCE_TYPE_LONG_LONG,
    SOURCE_TYPE_UNSIGNED_LONG_LONG,
} IntegerSourceType;
typedef struct Float {
    uint64_t lo, hi;
    enum {
        FLOAT_KIND_32,
        FLOAT_KIND_64,
        FLOAT_KIND_80,
        FLOAT_KIND_128,
    } kind;
    enum {
        TV_FLOAT_NAN,
        TV_FLOAT_INF,
        TV_FLOAT_NORMAL,
    } flag;
    FloatSourceType source_type;
    uint16_t exp;
    _Bool sign;
} Float;
typedef struct Integer {
    uint64_t value;
    uint8_t count_of_bits;
    IntegerSourceType source_type;
    _Bool is_unsigned;
} Integer;
Integer uintmax_to_integer(uintmax_t v, uint8_t count_of_bits, TVStatus *status);
Integer intmax_to_integer(intmax_t v, uint8_t count_of_bits, TVStatus *status);
uintmax_t integer_to_uintmax(Integer v, TVStatus *status);
intmax_t integer_to_intmax(Integer v, TVStatus *status);
Float long_double_to_float(long double v, uint8_t count_of_bits, TVStatus *status);
long double float_to_long_double(Float a, TVStatus *status);
Integer integer_add(Integer a, Integer b, TVStatus *status);
Integer integer_sub(Integer a, Integer b, TVStatus *status);
Integer integer_mul(Integer a, Integer b, TVStatus *status);
Integer integer_div(Integer a, Integer b, TVStatus *status);
Integer integer_mod(Integer a, Integer b, TVStatus *status);
Integer integer_neg(Integer a, TVStatus *status);
Integer integer_and(Integer a, Integer b);
Integer integer_or(Integer a, Integer b);
Integer integer_xor(Integer a, Integer b);
Integer integer_not(Integer a);
Integer integer_shl(Integer a, Integer b, TVStatus *status);
Integer integer_shr(Integer a, Integer b, TVStatus *status);
TVCompare integer_cmp(Integer a, Integer b);
_Bool integer_is_zero(Integer a);
Integer integer_cast(Integer a, uint8_t count_of_bits, _Bool is_unsigned);
Float float_addsub(Float a, Float b, _Bool subtract);
Float float_mul(Float a, Float b);
Float float_div(Float a, Float b);
Float float_neg(Float a);
TVCompare float_cmp(Float a, Float b);
_Bool float_is_zero(Float a);
Float float_cast(Float a, uint8_t count_of_bits);
Float integer_to_float(Integer a, uint8_t count_of_bits);
Integer float_to_integer(Float a, uint8_t count_of_bits, _Bool is_unsigned, TVStatus *status);
Integer parse_literal_to_integer(const char *s, TVStatus *status);
Float parse_literal_to_float(const char *s, TVStatus *status);
typedef enum StringCharEscapeResult {
    ESC_OK,
    ESC_UNKNOWN,
    ESC_NON_STANDARD,
    ESC_NO_HEX_DIGITS,
    ESC_HEX_OUT_OF_RANGE,
    ESC_OCT_OUT_OF_RANGE,
    ESC_UCN_INCOMPLETE,
    ESC_UCN_INVALID,
    ESC_UCN_UNSUPPORTED,
    LITERAL_NOT_TERMINATED,
    CHAR_EMPTY,
    CHAR_MULTI,
    CHAR_TOO_LONG,
} StringCharEscapeResult;
typedef struct StringLiteral {
    const char *data;
    size_t length;
} StringLiteral;
typedef enum Charset {
    CHARSET_ASCII,
    CHARSET_UTF8,
    CHARSET_UTF16,
    CHARSET_UTF32,
} Charset;
typedef struct CharLiteral {
    uint32_t value;
    _Bool is_raw;
} CharLiteral;
CharLiteral read_source_char(const char *s, size_t *pos, StringCharEscapeResult *result);
size_t encode_literal_char(CharLiteral c, unsigned char out[4]);
int decode_char_literal(const char *s, _Bool *has_error, void report_error(StringCharEscapeResult result, size_t pos, void *ctx), void *ctx);
StringLiteral decode_string_literal(const char *s, void report_error(StringCharEscapeResult result, size_t pos, void *ctx), void *ctx);
const char *escape_message(StringCharEscapeResult result);
typedef enum TokenType {
    TOKEN_IDENTIFIER,
    TOKEN_INT,
    TOKEN_FLOAT,
    TOKEN_STRING,
    TOKEN_CHAR,
    TOKEN_KEYWORD,
    TOKEN_SYMBOL,
    TOKEN_COMMENT,
    TOKEN_EOF,
    TOKEN_SYNTAX_ERROR_NUMBER,
    TOKEN_SYNTAX_ERROR_CHAR,
    TOKEN_SYNTAX_ERROR_STRING,
} TokenType;
typedef struct Token {
    TokenType type;
    string value;
    union {
        StringLiteral str;
        Integer integer;
        Float floating;
    } literal;
    size_t line;
    size_t column;
    string filename;
    _Bool space_before;
    _Bool at_line_start;
} Token;
List_Token *pp_to_tokens(List_ppToken *pp_tokens);
typedef struct AST_StaticAssertDecl AST_StaticAssertDecl;
typedef struct AST_Declarator AST_Declarator;
typedef struct AST_DirectDeclarator AST_DirectDeclarator;
typedef struct AST_TypeSpec AST_TypeSpec;
typedef struct AST_Pointer AST_Pointer;
typedef struct AST_Initializer AST_Initializer;
typedef struct AST_InitializerItem AST_InitializerItem;
typedef struct AST_Statement AST_Statement;
typedef struct AST_Enumerator AST_Enumerator;
typedef struct AST_StructDeclarator AST_StructDeclarator;
typedef struct AST_StructDecl AST_StructDecl;
typedef struct AST_TypeName AST_TypeName;
typedef struct AST_ParamDecl AST_ParamDecl;
typedef struct AST_Designator AST_Designator;
typedef struct AST_DeclSpec AST_DeclSpec;
typedef struct AST_FuncDecl AST_FuncDecl;
typedef struct AST_InitDecl AST_InitDecl;
typedef struct AST_VarDecl AST_VarDecl;
typedef struct AST_ExternDecl AST_ExternDecl;
typedef struct AST_TU AST_TU;
typedef struct AST_Declarator AST_AbsDeclarator;
typedef struct AST_LabeledStatement AST_LabeledStatement;
typedef struct AST_SelectionStatement AST_SelectionStatement;
typedef struct AST_IterationStatement AST_IterationStatement;
typedef struct AST_JumpStatement AST_JumpStatement;
typedef struct AST_DeclStmt AST_DeclStmt;
typedef struct AST_AssignmentExpression AST_AssignmentExpression;
typedef struct AST_ConditionalExpression AST_ConditionalExpression;
typedef struct AST_BinaryExpression AST_BinaryExpression;
typedef struct AST_CastExpression AST_CastExpression;
typedef struct AST_UnaryExpression AST_UnaryExpression;
typedef struct AST_PostfixExpression AST_PostfixExpression;
typedef struct AST_PrimaryExpression AST_PrimaryExpression;
typedef struct AST_GenericAssociation AST_GenericAssociation;
struct AST_AssignmentExpression {
    Token *token;
    union {
        AST_ConditionalExpression *cond_expr;
        struct {
            AST_UnaryExpression *left;
            AST_AssignmentExpression *right;
            string op;
        } binary;
    } expr;
    _Bool is_conditional;
};
struct AST_ConditionalExpression {
    Token *token;
    AST_BinaryExpression *binary_expr;
    List_AST_AssignmentExpression *true_expr;
    AST_ConditionalExpression *false_expr;
};
struct AST_BinaryExpression {
    Token *token;
    union {
        struct {
            string op;
            AST_BinaryExpression *left;
            AST_BinaryExpression *right;
        } binary;
        AST_CastExpression *cast;
    } expr;
    _Bool is_cast;
};
struct AST_CastExpression {
    Token *token;
    union {
        struct {
            AST_TypeName *type_name;
            AST_CastExpression *cast_expr;
        } cast;
        AST_UnaryExpression *unary_expr;
    } expr;
    _Bool is_cast;
};
struct AST_UnaryExpression {
    Token *token;
    union {
        struct {
            string op;
            AST_UnaryExpression *unary_expr;
        } prefix;
        struct {
            string op;
            AST_CastExpression *cast_expr;
        } unary_op;
        struct {
            AST_TypeName *type_name;
            _Bool is_sizeof;
        } function_like;
        AST_PostfixExpression *postfix;
    } expr;
    enum {
        UNARY_PREFIX,
        UNARY_UNARY_OP,
        UNARY_FUNCTION_LIKE,
        UNARY_POSTFIX,
    } expr_type;
};
struct AST_PostfixExpression {
    Token *token;
    union {
        AST_PrimaryExpression *primary_expr;
        struct {
            AST_TypeName *type_name;
            List_AST_InitializerItem *initializer_list;
        } compound_literal;
        struct {
            AST_PostfixExpression *postfix_expr;
            List_AST_AssignmentExpression *index_expr;
        } array_access;
        struct {
            AST_PostfixExpression *postfix_expr;
            List_AST_AssignmentExpression *args;
        } func_call;
        struct {
            AST_PostfixExpression *postfix_expr;
            Token *identifier;
            enum {
                POSTFIX_MEMBER_ACCESS,
                POSTFIX_MEMBER_ACCESS_PTR,
                POSTFIX_INCREMENT,
                POSTFIX_DECREMENT,
            } op_type;
        } postfix_op;
    } expr;
    enum {
        POSTFIX_PRIMARY,
        POSTFIX_COMPOUND_LITERAL,
        POSTFIX_ARRAY_ACCESS,
        POSTFIX_FUNC_CALL,
        POSTFIX_OP,
    } expr_type;
};
struct AST_PrimaryExpression {
    Token *token;
    union {
        Token *identifier;
        Token *integer_constant;
        Token *character_constant;
        Token *floating_constant;
        Token *string_literal;
        List_AST_AssignmentExpression *expr;
        struct {
            AST_AssignmentExpression *expr;
            List_AST_GenericAssociation *generic_assoc_list;
        } generic_selection;
    } primary;
    enum {
        PRIMARY_IDENTIFIER,
        PRIMARY_INTEGER_CONSTANT,
        PRIMARY_CHARACTER_CONSTANT,
        PRIMARY_FLOATING_CONSTANT,
        PRIMARY_STRING_LITERAL,
        PRIMARY_EXPRESSION,
        PRIMARY_GENERIC_SELECTION,
    } primary_type;
};
struct AST_GenericAssociation {
    Token *token;
    AST_TypeName *type_name;
    AST_AssignmentExpression *assignment_expr;
};
struct AST_DeclStmt {
    Token *token;
    union {
        AST_VarDecl *var_decl;
        AST_Statement *statement;
    } item;
    _Bool is_var_decl;
};
struct AST_LabeledStatement {
    Token *token;
    union {
        Token *identifier;
        AST_ConditionalExpression *case_stmt;
        void *none;
    } label;
    enum {
        LABEL_IDENTIFIER,
        LABEL_CASE,
        LABEL_DEFAULT,
    } label_type;
    AST_Statement *stmt;
};
struct AST_SelectionStatement {
    Token *token;
    union {
        struct {
            List_AST_AssignmentExpression *cond_expr;
            AST_Statement *then_stmt;
            AST_Statement *else_stmt;
        } if_stmt;
        struct {
            List_AST_AssignmentExpression *cond_expr;
            AST_Statement *stmt;
        } switch_stmt;
    } selection;
    _Bool is_switch;
};
struct AST_IterationStatement {
    Token *token;
    union {
        struct {
            List_AST_AssignmentExpression *expr;
            AST_Statement *stmt;
        } while_stmt;
        struct {
            union {
                List_AST_AssignmentExpression *init_expr;
                AST_VarDecl *init_decl;
            } init;
            _Bool is_init_decl;
            List_AST_AssignmentExpression *cond_expr;
            List_AST_AssignmentExpression *loop_expr;
            AST_Statement *stmt;
        } for_stmt;
    } loop;
    enum {
        LOOP_WHILE,
        LOOP_DO_WHILE,
        LOOP_FOR,
    } loop_type;
};
struct AST_JumpStatement {
    Token *token;
    union {
        Token *identifier;
        List_AST_AssignmentExpression *expr;
        void *none;
    } jump;
    enum {
        JUMP_GOTO,
        JUMP_CONTINUE,
        JUMP_BREAK,
        JUMP_RETURN,
    } jump_type;
};
struct AST_Statement {
    Token *token;
    union {
        AST_LabeledStatement *label;
        List_AST_DeclStmt *compound;
        List_AST_AssignmentExpression *expression;
        AST_SelectionStatement *selection;
        AST_IterationStatement *iteration;
        AST_JumpStatement *jump;
    } stmt;
    enum {
        STMT_LABELED,
        STMT_COMPOUND,
        STMT_EXPRESSION,
        STMT_SELECTION,
        STMT_ITERATION,
        STMT_JUMP,
    } stmt_type;
};
struct AST_Enumerator {
    Token *token;
    Token *identifier;
    AST_ConditionalExpression *constant_expr;
};
struct AST_StructDeclarator {
    Token *token;
    AST_Declarator *declarator;
    AST_ConditionalExpression *constant_expr;
};
struct AST_StructDecl {
    Token *token;
    union {
        struct {
            List_AST_DeclSpec *spec_qual_list;
            List_AST_StructDeclarator *struct_declarators;
        } general_struct_decl;
        AST_StaticAssertDecl *static_assert_decl;
    } decl;
    _Bool is_static_assert_decl;
};
struct AST_TypeName {
    Token *token;
    List_AST_DeclSpec *spec_qual_list;
    AST_AbsDeclarator *abs_declarator;
};
struct AST_ParamDecl {
    Token *token;
    List_AST_DeclSpec *decl_specs;
    AST_Declarator *decl;
    _Bool is_abs;
};
struct AST_Pointer {
    Token *token;
    List_string type_qualifiers;
    AST_Pointer *pointer;
};
struct AST_Designator {
    Token *token;
    union {
        AST_ConditionalExpression *index_expr;
        Token *member;
    } designator;
    _Bool is_index;
};
struct AST_InitializerItem {
    Token *token;
    List_AST_Designator *designation;
    AST_Initializer *initializer;
};
struct AST_Initializer {
    Token *token;
    union {
        AST_AssignmentExpression *assignment_expr;
        List_AST_InitializerItem *inits;
    } init;
    _Bool is_assignment_expr;
};
struct AST_TypeSpec {
    Token *token;
    union {
        string keyword_spec;
        AST_TypeName *atomic_spec;
        struct {
            _Bool is_struct;
            Token *identifier;
            List_AST_StructDecl *members;
        } struct_union_spec;
        struct {
            Token *identifier;
            List_AST_Enumerator *enumerators;
        } enum_spec;
        Token *typedef_name;
    } spec;
    enum {
        TYPE_SPEC_KEYWORD,
        TYPE_SPEC_ATOMIC,
        TYPE_SPEC_STRUCT_UNION,
        TYPE_SPEC_ENUM,
        TYPE_SPEC_TYPEDEF_NAME,
    } spec_type;
};
struct AST_DirectDeclarator {
    Token *token;
    union {
        Token *identifier;
        AST_Declarator *declarator;
        struct {
            AST_DirectDeclarator *direct_declarator;
            AST_AssignmentExpression *assignment_expression;
            List_string type_qualifiers;
            _Bool is_static;
        } array;
        struct {
            AST_DirectDeclarator *direct_declarator;
            List_AST_ParamDecl *param_decls;
            _Bool is_variadic;
        } func;
        struct {
            AST_DirectDeclarator *direct_declarator;
            List_string type_qualifiers;
            _Bool has_star;
        } incomplete_array;
    } decl;
    enum {
        DECLARATOR_ID,
        DECLARATOR_DECL,
        DECLARATOR_ARRAY,
        DECLARATOR_FUNC,
        DECLARATOR_INCOMPLETE_ARRAY,
    } decl_type;
    AST_Scope *func_proto_scope;
};
struct AST_Declarator {
    Token *token;
    AST_Pointer *pointer;
    AST_DirectDeclarator *direct_declarator;
};
struct AST_DeclSpec {
    Token *token;
    union {
        string keyword;
        struct {
            union {
                AST_TypeName *type_name;
                AST_ConditionalExpression *constant_expression;
            } spec;
            _Bool is_type_name;
        } alignment;
        AST_TypeSpec *type;
    } specifier;
    enum {
        SPEC_KEYWORD,
        SPEC_ALIGNMENT,
        SPEC_TYPE_SPEC,
    } specifier_type;
};
struct AST_FuncDecl {
    Token *token;
    List_AST_DeclSpec *decl_specs;
    AST_Declarator *declarator;
    List_AST_DeclStmt *body;
};
struct AST_InitDecl {
    Token *token;
    AST_Declarator *declarator;
    AST_Initializer *initializer;
};
struct AST_StaticAssertDecl {
    Token *token;
    AST_ConditionalExpression *expr;
    Token *message;
};
struct AST_VarDecl {
    Token *token;
    union {
        struct {
            List_AST_DeclSpec *decl_specs;
            List_AST_InitDecl *init_decls;
        } general_decl;
        AST_StaticAssertDecl *static_assert_decl;
    } decl;
    _Bool is_static_assert_decl;
};
struct AST_ExternDecl {
    Token *token;
    union {
        AST_FuncDecl *func_decl;
        AST_VarDecl *var_decl;
    } decl;
    _Bool is_func_decl;
};
struct AST_TU {
    Token *token;
    string filename;
    List_AST_ExternDecl *extern_decls;
};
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
    SYMBOL_TAG,
    SYMBOL_LABEL,
} IR_SymbolKind;
typedef enum {
    LINKAGE_NONE,
    LINKAGE_INTERNAL,
    LINKAGE_EXTERNAL,
} IR_Linkage;
struct IR_Symbol {
    Token *token;
    string name;
    IR_SymbolKind kind;
    IR_Type *type;
    IR_Linkage linkage;
    _Bool is_static_storage;
    _Bool is_register;
    _Bool is_defined;
    _Bool is_tentative;
    _Bool is_inline;
    _Bool is_noreturn;
    _Bool is_thread_local;
    uintmax_t align;
    intmax_t enum_value;
};
typedef enum {
    SCOPE_FILE,
    SCOPE_BLOCK,
    SCOPE_PROTO,
} IR_ScopeKind;
struct IR_Scope {
    IR_Scope *parent;
    IR_ScopeKind kind;
    List_IR_Symbol *names;
    List_IR_Symbol *tags;
};
struct IR_Expression {
    Token *token;
    IR_Type *type;
    union {
        IR_Symbol *symbol;
        StringLiteral string_literal;
        Integer int_value;
        Float float_value;
        struct {
            IR_Expression *expr;
            _Bool is_increment;
        } postfix;
        struct {
            IR_Expression *expr;
            string op;
        } prefix;
        struct {
            IR_Expression *left;
            IR_Expression *right;
            string op;
        } binary;
        struct {
            IR_Expression *left;
            IR_Expression *right;
            string op;
        } assign;
        struct {
            IR_Expression *cond_expr;
            IR_Expression *true_expr;
            IR_Expression *false_expr;
        } conditional;
        List_IR_Expression *comma_exprs;
        IR_Expression *cast;
        struct {
            IR_Expression *callee;
            List_IR_Expression *args;
        } call;
        struct {
            IR_Expression *obj;
            IR_StructUnionDecl *member;
        } member;
        struct {
            IR_Type *type_name;
            List_IR_Initializer *init_list;
            IR_Symbol *memory;
        } compound_literal;
    } expr;
    enum {
        EXPR_VAR,
        EXPR_STRING,
        EXPR_CONSTANT_INT,
        EXPR_CONSTANT_FLOAT,
        EXPR_POSTFIX,
        EXPR_PREFIX,
        EXPR_BINARY,
        EXPR_ASSIGN,
        EXPR_CONDITIONAL,
        EXPR_COMMA,
        EXPR_CAST,
        EXPR_CALL,
        EXPR_MEMBER,
        EXPR_COMPOUND_LITERAL,
    } expr_type;
    _Bool is_lvalue;
};
struct IR_Statement {
    Token *token;
    union {
        IR_CompoundStatement *compound_stmt;
        IR_Expression *expr;
        struct {
            IR_Symbol *symbol;
            IR_Statement *stmt;
        } id_label;
        struct {
            intmax_t value;
            IR_Statement *stmt;
        } case_label;
        IR_Statement *default_label;
        struct {
            IR_Expression *cond_expr;
            IR_Statement *then_stmt;
            IR_Statement *else_stmt;
        } if_stmt;
        struct {
            IR_Expression *cond_expr;
            IR_Statement *body;
            List_IR_Statement *cases;
            IR_Statement *default_stmt;
        } switch_stmt;
        struct {
            IR_Expression *cond_expr;
            IR_Statement *body;
        } while_stmt;
        struct {
            List_IR_Decl *init_decls;
            IR_Expression *init_expr;
            IR_Expression *cond_expr;
            IR_Expression *incr_expr;
            IR_Statement *body;
        } for_stmt;
        IR_Symbol *goto_label;
        IR_Statement *continue_;
        IR_Statement *break_;
        IR_Expression *return_expr;
        IR_Decl *decl;
    } stmt;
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
        IR_STMT_DECL,
    } stmt_type;
};
struct IR_CompoundStatement {
    Token *token;
    List_IR_Statement *statements;
    IR_Scope *scope;
};
struct IR_StructUnionDecl {
    Token *token;
    IR_Type *type;
    string name;
    uintmax_t offset;
    intmax_t bitfield_size;
    int bit_offset;
};
struct IR_StructUnion {
    Token *token;
    string name;
    List_IR_StructUnionDecl *members;
    uintmax_t size;
    uintmax_t align;
    _Bool is_defining;
};
struct IR_EnumItem {
    Token *token;
    string name;
    intmax_t value;
};
struct IR_Enum {
    Token *token;
    string name;
    List_IR_EnumItem *items;
};
struct IR_Param {
    Token *token;
    IR_Type *type;
    IR_Symbol *symbol;
};
struct IR_Initializer {
    Token *token;
    uintmax_t offset;
    uintmax_t size;
    IR_Expression *expr;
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
    Token *token;
    union {
        void *basic_type;
        IR_Type *pointer_type;
        struct {
            IR_Type *element_type;
            uintmax_t length;
        } array;
        IR_FuncProto *func_type;
        IR_StructUnion *struct_union_type;
        IR_Enum *enum_type;
    } type;
    IR_TypeKind type_kind;
    uintmax_t size;
    uintmax_t align;
    _Bool is_const;
    _Bool is_volatile;
    _Bool is_restrict;
    _Bool is_atomic;
};
struct IR_FuncDef {
    Token *token;
    IR_FuncProto *proto;
    IR_CompoundStatement *body;
    List_IR_Symbol *locals;
    List_IR_Symbol *labels;
};
struct IR_FuncProto {
    Token *token;
    string name;
    List_IR_Param *params;
    IR_Type *return_type;
    _Bool is_variadic;
    IR_Scope *scope;
};
struct IR_Decl {
    Token *token;
    IR_Symbol *symbol;
    union {
        List_IR_Initializer *initializer;
        IR_FuncProto *func_proto;
    } decl;
    _Bool is_func_proto;
};
struct IR_ExternDecl {
    Token *token;
    union {
        IR_FuncDef *func_def;
        IR_FuncProto *func_proto;
        IR_Decl *var_decl;
    } decl;
    _Bool is_func;
    _Bool is_func_def;
};
struct IR_TU {
    Token *token;
    List_IR_ExternDecl *extern_decls;
    IR_Scope *global_scope;
    List_IR_Symbol *static_vars;
    string filename;
    int error_count;
};
typedef struct Semantic {
    IR_TU *tu;
    IR_FuncDef *func;
    IR_Scope *scope;
    IR_Statement *switch_stmt;
    IR_Statement *loop_stmt;
    IR_Statement *break_stmt;
    int error_count;
} Semantic;
IR_TU *semantic_analyze(AST_TU *ast);
typedef struct {
    IR_Type *type;
    string storage;
    uintmax_t align;
    Token *align_keyword;
    _Bool is_inline;
    _Bool is_noreturn;
    _Bool is_thread_local;
} DeclSpecInfo;
typedef struct {
    ListNode *node;
    ListNode *designator;
    IR_Expression *expr;
} InitCursor;
typedef struct InitNode InitNode;
struct InitNode {
    Token *token;
    IR_Type *type;
    uintmax_t offset;
    IR_Expression *expr;
    IR_StructUnionDecl *member;
    uintmax_t index;
    _Bool is_set;
    InitNode *head, *tail, *next;
};
_Bool is_unsigned_type(IR_Type *type);
void report_error(Semantic *ctx, Token *token, char *msg, _Bool is_warning);
IR_Scope *create_scope(IR_Scope *parent, IR_ScopeKind kind);
IR_Symbol *create_symbol(Token *token, string name, IR_Type *type, IR_SymbolKind kind);
IR_Symbol *find_symbol(IR_Scope *scope, string name, _Bool search_names, _Bool current_only);
IR_Symbol *declare_name(Semantic *ctx, Token *id, IR_Type *type, IR_SymbolKind kind, string storage);
_Bool eval_const_int(IR_Expression *expr, intmax_t *out);
_Bool is_complete_type(IR_Type *type);
_Bool is_integer_type(IR_Type *type);
_Bool is_floating_type(IR_Type *type);
IR_Type *create_basic_type(Token *token, IR_TypeKind kind, uintmax_t size, uintmax_t align);
IR_Type *create_pointer_type(Token *token, IR_Type *base);
IR_Type *add_qualifier(IR_Type *type, _Bool is_const, _Bool is_volatile, _Bool is_restrict);
IR_Type *remove_qualifier(IR_Type *type);
_Bool is_null_pointer_constant(IR_Expression *expr);
_Bool is_compatible_type(IR_Type *a, IR_Type *b);
IR_Expression *cast_to(Semantic *ctx, IR_Expression *expr, IR_Type *type);
IR_Expression *value_convert(Semantic *ctx, IR_Expression *expr);
IR_Expression *convert_for_assignment(Semantic *ctx, IR_Expression *expr, IR_Type *target_type, Token *token);
ListNode *find_member(List_IR_StructUnionDecl *members, string name);
IR_StructUnionDecl *find_duplicate_member(List_IR_StructUnionDecl *outer, List_IR_StructUnionDecl *inner);
void convert_init_tree(InitNode *tree, _Bool has_base, List_IR_Initializer *result);
uintmax_t get_type_size(IR_Type *type);
uintmax_t get_type_align(IR_Type *type);
InitNode *create_init_tree(IR_Type *type);
IR_Expression *analyze_conditional_expression(Semantic *ctx, AST_ConditionalExpression *node);
IR_Expression *analyze_assignment_expression(Semantic *ctx, AST_AssignmentExpression *node);
IR_CompoundStatement *analyze_compound_stmt(Semantic *ctx, List_AST_DeclStmt *stmts, Token *token, IR_Scope *scope);
void analyze_initializer(Semantic *ctx, AST_Initializer *node, IR_Type **target_type, InitNode *tree);
IR_Type *analyze_type_name(Semantic *ctx, AST_TypeName *node);
List_IR_Decl *analyze_var_decl(Semantic *ctx, AST_VarDecl *node);
static void print_string_literal(FILE *out, StringLiteral str) {
    fputc('"', out);
    for (size_t i = 0; i < str.length; i++) {
        unsigned char c = (unsigned char)str.data[i];
        if (c == '"' || c == '\\')
            fprintf(out, "\\%c", c);
        else if (c >= 0x20 && c < 0x7F)
            fputc(c, out);
        else
            fprintf(out, "\\%03o", c);
    }
    fputc('"', out);
}
static void static_assert_report(Semantic *ctx, Token *token, StringLiteral str) {
    ctx->error_count++;
    fprintf(stderr, "[Static assertion failed] at %s:%zu:%zu: ", token->filename, token->line, token->column);
    print_string_literal(stderr, str);
    fputc('\n', stderr);
}
static void update_cursor(InitCursor *cursor) {
    ((void)(cursor != ((void *)0)));
    *cursor = (InitCursor){.node = cursor->node->next, .designator = ((void *)0), .expr = ((void *)0)};
    if (cursor->node == ((void *)0))
        return;
    ((void)(cursor->node->data != ((void *)0)));
    List_AST_Designator *designation = ((AST_InitializerItem *)cursor->node->data)->designation;
    if (!((designation) == ((void *)0) || (designation)->head == ((void *)0)))
        cursor->designator = designation->head;
}
static InitNode *get_child(InitNode *parent, uintmax_t index, IR_StructUnionDecl *member, IR_Type *type, uintmax_t offset, Token *token) {
    ((void)(parent != ((void *)0)));
    ((void)(type != ((void *)0)));
    ((void)((parent->type->type_kind == TYPE_ARRAY) == (member == ((void *)0))));
    if (parent->head == ((void *)0) || parent->tail == ((void *)0)) {
        InitNode *child = (InitNode *)alloc_memory(sizeof(InitNode), 1);
        *child = (InitNode){.token = token, .type = type, .offset = offset, .expr = ((void *)0), .member = member, .index = index, .is_set = 0, .head = ((void *)0), .tail = ((void *)0), .next = ((void *)0)};
        parent->head = child;
        parent->tail = child;
        return child;
    }
    InitNode *l = ((void *)0), *r = ((void *)0);
    if (parent->type->type_kind == TYPE_ARRAY && parent->tail != ((void *)0) && index > parent->tail->index)
        l = parent->tail;
    else {
        for (InitNode *child = parent->head; child != ((void *)0); child = child->next) {
            if (parent->type->type_kind == TYPE_ARRAY) {
                if (child->index > index && r == ((void *)0)) {
                    r = child;
                    break;
                } else if (child->index < index)
                    l = child;
                else
                    return child;
            } else if (child->member == member)
                return child;
        }
    }
    InitNode *child = (InitNode *)alloc_memory(sizeof(InitNode), 1);
    *child = (InitNode){.token = token, .type = type, .offset = offset, .expr = ((void *)0), .member = ((void *)0), .index = 0, .is_set = 0, .head = ((void *)0), .tail = ((void *)0), .next = ((void *)0)};
    if (parent->type->type_kind == TYPE_ARRAY) {
        child->index = index;
        child->next = r;
        if (l != ((void *)0))
            l->next = child;
        else
            parent->head = child;
        if (r == ((void *)0))
            parent->tail = child;
    } else {
        child->member = member;
        if (parent->type->type_kind == TYPE_UNION)
            parent->tail = ((void *)0);
        if (parent->tail == ((void *)0)) {
            parent->tail = child;
            parent->head = child;
        } else {
            parent->tail->next = child;
            parent->tail = child;
        }
    }
    return child;
}
static void analyze_static_assert_decl(Semantic *ctx, AST_StaticAssertDecl *node);
static DeclSpecInfo *analyze_decl_specs(Semantic *ctx, List_AST_DeclSpec *decl_specs, _Bool no_declarator);
static Token *analyze_declarator(Semantic *ctx, AST_Declarator *node, IR_Type *base, IR_Type **out_type);
static void analyze_struct_union(Semantic *ctx, IR_StructUnion *struct_union, List_AST_StructDecl *struct_decls, _Bool is_struct) {
    ((void)(struct_union != ((void *)0)));
    ((void)(struct_union->members == ((void *)0)));
    ((void)(struct_decls != ((void *)0)));
    List_IR_StructUnionDecl *members = list_create(_Generic((IR_StructUnionDecl *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    IR_StructUnionDecl *flexible = ((void *)0);
    for (List *decl__l = (struct_decls); decl__l != ((void *)0) && decl__l->head != ((void *)0); decl__l = ((void *)0))
        for (ListNode *decl__n = decl__l->head; decl__n != ((void *)0); decl__n = decl__n->next)
            for (AST_StructDecl *decl = (AST_StructDecl *)decl__n->data; decl != ((void *)0); decl = ((void *)0)) {
                if (struct_union->token == ((void *)0))
                    struct_union->token = decl->token;
                if (decl->is_static_assert_decl) {
                    analyze_static_assert_decl(ctx, decl->decl.static_assert_decl);
                    continue;
                }
                DeclSpecInfo *info = analyze_decl_specs(ctx, decl->decl.general_struct_decl.spec_qual_list, 0);
                if (info == ((void *)0))
                    continue;
                ((void)(info->storage == ((void *)0)));
                ((void)(info->align == 0));
                ((void)(info->align_keyword == ((void *)0)));
                ((void)(info->is_inline == 0));
                ((void)(info->is_noreturn == 0));
                ((void)(info->is_thread_local == 0));
                if (((decl->decl.general_struct_decl.struct_declarators) == ((void *)0) || (decl->decl.general_struct_decl.struct_declarators)->head == ((void *)0))) {
                    _Bool is_anonymous = 0;
                    for (List *spec__l = (decl->decl.general_struct_decl.spec_qual_list); spec__l != ((void *)0) && spec__l->head != ((void *)0); spec__l = ((void *)0))
                        for (ListNode *spec__n = spec__l->head; spec__n != ((void *)0); spec__n = spec__n->next)
                            for (AST_DeclSpec *spec = (AST_DeclSpec *)spec__n->data; spec != ((void *)0); spec = ((void *)0)) {
                                if (spec->specifier_type == SPEC_TYPE_SPEC && spec->specifier.type->spec_type == TYPE_SPEC_STRUCT_UNION && spec->specifier.type->spec.struct_union_spec.identifier == ((void *)0))
                                    is_anonymous = 1;
                            }
                    if (!is_anonymous) {
                        if (info->type->type_kind == TYPE_STRUCT || info->type->type_kind == TYPE_UNION)
                            report_error(ctx, (decl->token), ("Declaration does not declare anything"), 1);
                        continue;
                    }
                    IR_StructUnionDecl *dup = find_duplicate_member(members, info->type->type.struct_union_type->members);
                    if (dup != ((void *)0)) {
                        report_error(ctx, (dup->token), ("Duplicate struct/union member name"), 0);
                        continue;
                    }
                    IR_StructUnionDecl *member = (IR_StructUnionDecl *)alloc_memory(sizeof(IR_StructUnionDecl), 1);
                    *member = (IR_StructUnionDecl){.token = decl->token, .type = info->type, .name = ((void *)0), .offset = 0, .bitfield_size = -1, .bit_offset = 0};
                    list_append((members), (void *)(member), _Generic((member), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
                    continue;
                }
                for (List *struct_decl__l = (decl->decl.general_struct_decl.struct_declarators); struct_decl__l != ((void *)0) && struct_decl__l->head != ((void *)0); struct_decl__l = ((void *)0))
                    for (ListNode *struct_decl__n = struct_decl__l->head; struct_decl__n != ((void *)0); struct_decl__n = struct_decl__n->next)
                        for (AST_StructDeclarator *struct_decl = (AST_StructDeclarator *)struct_decl__n->data; struct_decl != ((void *)0); struct_decl = ((void *)0)) {
                            IR_Type *out_type = ((void *)0);
                            Token *t = ((void *)0);
                            if (struct_decl->declarator != ((void *)0)) {
                                t = analyze_declarator(ctx, struct_decl->declarator, info->type, &out_type);
                                if (out_type == ((void *)0))
                                    continue;
                                ((void)(t != ((void *)0)));
                                if (find_member(members, t->value) != ((void *)0)) {
                                    report_error(ctx, (t), ("Duplicate struct/union member name"), 0);
                                    continue;
                                }
                            } else
                                out_type = info->type;
                            _Bool is_flexible = out_type->type_kind == TYPE_ARRAY && out_type->type.array.length == 0 && struct_decl->constant_expr == ((void *)0);
                            if (out_type->type_kind == TYPE_FUNCTION) {
                                report_error(ctx, (struct_decl->token), ("Struct/union member cannot have function type"), 0);
                                continue;
                            }
                            if (is_flexible) {
                                if (!is_struct)
                                    report_error(ctx, (struct_decl->token), ("Flexible array member in union"), 1);
                            } else if (!is_complete_type(out_type)) {
                                report_error(ctx, (struct_decl->token), ("Struct/union member has incomplete type"), 0);
                                continue;
                            }
                            intmax_t bitfield_size = -1;
                            if (struct_decl->constant_expr != ((void *)0)) {
                                IR_Expression *expr = analyze_conditional_expression(ctx, struct_decl->constant_expr);
                                intmax_t v = 0;
                                if (expr == ((void *)0))
                                    ;
                                else if (!eval_const_int(expr, &v))
                                    report_error(ctx, (struct_decl->constant_expr->token), ("Bitfield size must be a constant integer expression"), 0);
                                else if (v < 0)
                                    report_error(ctx, (struct_decl->constant_expr->token), ("Bitfield size must be non-negative"), 0);
                                else if (v > (out_type->type_kind == TYPE_BOOL ? 1 : (intmax_t)(((out_type)->type_kind == TYPE_STRUCT || (out_type)->type_kind == TYPE_UNION) ? (out_type)->type.struct_union_type->size : (out_type)->size) * 8))
                                    report_error(ctx, (struct_decl->constant_expr->token), ("Bitfield size exceeds the size of the member type"), 0);
                                else if (v == 0 && t != ((void *)0))
                                    report_error(ctx, (struct_decl->constant_expr->token), ("Zero-width bitfield cannot have a name"), 0);
                                else if (v == 0 && out_type->type_kind != TYPE_INT && out_type->type_kind != TYPE_U_INT)
                                    report_error(ctx, (struct_decl->constant_expr->token), ("Zero-width bitfield is only allowed for int or unsigned int"), 0);
                                else if (v > 0 && !is_integer_type(out_type))
                                    report_error(ctx, (struct_decl->constant_expr->token), ("Bitfield is only allowed for integer types"), 0);
                                else
                                    bitfield_size = v;
                            }
                            IR_StructUnionDecl *member = (IR_StructUnionDecl *)alloc_memory(sizeof(IR_StructUnionDecl), 1);
                            *member = (IR_StructUnionDecl){.token = struct_decl->token, .type = out_type, .name = t != ((void *)0) ? t->value : ((void *)0), .offset = 0, .bitfield_size = bitfield_size, .bit_offset = 0};
                            list_append((members), (void *)(member), _Generic((member), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
                            if (is_flexible && flexible == ((void *)0))
                                flexible = member;
                        }
            }
    if (flexible != ((void *)0) && is_struct) {
        if (((IR_StructUnionDecl *)list_peek_back((members), _Generic((IR_StructUnionDecl *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type))) != flexible)
            report_error(ctx, (flexible->token), ("Flexible array member must be the last member"), 0);
        else if (((IR_StructUnionDecl *)list_peek_front((members), _Generic((IR_StructUnionDecl *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type))) == flexible)
            report_error(ctx, (flexible->token), ("Flexible array member in a struct with no other members"), 1);
    }
    uintmax_t bit_pos = 0;
    uintmax_t max_size = 0;
    uintmax_t max_align = 0;
    for (List *member__l = (members); member__l != ((void *)0) && member__l->head != ((void *)0); member__l = ((void *)0))
        for (ListNode *member__n = member__l->head; member__n != ((void *)0); member__n = member__n->next)
            for (IR_StructUnionDecl *member = (IR_StructUnionDecl *)member__n->data; member != ((void *)0); member = ((void *)0)) {
                uintmax_t size = get_type_size(member->type);
                uintmax_t align = get_type_align(member->type);
                uintmax_t unit = size * 8;
                intmax_t bitfield_size = member->bitfield_size;
                if (!is_struct) {
                    uintmax_t member_size = size;
                    if (bitfield_size >= 0)
                        member_size = ((((uintmax_t)bitfield_size) + (8) - 1) / (8) * (8)) / 8;
                    if (member_size > max_size)
                        max_size = member_size;
                } else if (bitfield_size < 0) {
                    if (align > 0)
                        bit_pos = (((bit_pos) + (align * 8) - 1) / (align * 8) * (align * 8));
                    member->offset = bit_pos / 8;
                    bit_pos += size * 8;
                } else if (bitfield_size == 0) {
                    bit_pos = (((bit_pos) + (unit) - 1) / (unit) * (unit));
                    member->offset = bit_pos / 8;
                } else {
                    if (bit_pos / unit != (bit_pos + (uintmax_t)bitfield_size - 1) / unit)
                        bit_pos = (((bit_pos) + (unit) - 1) / (unit) * (unit));
                    member->offset = bit_pos / unit * size;
                    member->bit_offset = (int)(bit_pos % unit);
                    bit_pos += (uintmax_t)bitfield_size;
                }
                _Bool is_unnamed_bitfield = member->name == ((void *)0) && bitfield_size >= 0;
                if (!is_unnamed_bitfield && align > max_align)
                    max_align = align;
            }
    if (max_align == 0)
        max_align = 1;
    if (is_struct)
        max_size = (((bit_pos) + (8) - 1) / (8) * (8)) / 8;
    struct_union->size = (((max_size) + (max_align) - 1) / (max_align) * (max_align));
    struct_union->align = max_align;
    struct_union->members = members;
}
static void analyze_enum(Semantic *ctx, IR_Enum *enum_type, List_AST_Enumerator *enumerators) {
    ((void)(enum_type != ((void *)0)));
    ((void)(enum_type->items == ((void *)0)));
    ((void)(enumerators != ((void *)0)));
    List_IR_EnumItem *items = list_create(_Generic((IR_EnumItem *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    IR_Type *int_type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
    *int_type = (IR_Type){.token = ((void *)0), .type_kind = TYPE_INT, .size = sizeof(int), .align = _Alignof(int)};
    intmax_t v = 0;
    _Bool reported_overflow = 0;
    for (List *enumerator__l = (enumerators); enumerator__l != ((void *)0) && enumerator__l->head != ((void *)0); enumerator__l = ((void *)0))
        for (ListNode *enumerator__n = enumerator__l->head; enumerator__n != ((void *)0); enumerator__n = enumerator__n->next)
            for (AST_Enumerator *enumerator = (AST_Enumerator *)enumerator__n->data; enumerator != ((void *)0); enumerator = ((void *)0)) {
                if (int_type->token == ((void *)0))
                    int_type->token = enumerator->token;
                if (enum_type->token == ((void *)0))
                    enum_type->token = enumerator->token;
                if (enumerator->constant_expr != ((void *)0)) {
                    intmax_t value = 0;
                    IR_Expression *expr = analyze_conditional_expression(ctx, enumerator->constant_expr);
                    if (expr == ((void *)0))
                        ;
                    else if (!eval_const_int(expr, &value))
                        report_error(ctx, (enumerator->token), ("Enumerator value must be a constant integer expression"), 0);
                    else if (value < (-(long long)((~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(int)) * 8)) >> 1) - 1) || value > (intmax_t)((~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(int)) * 8)) >> 1))
                        report_error(ctx, (enumerator->token), ("Enumerator value is out of range for int"), 0);
                    else
                        v = value;
                }
                if (v > (intmax_t)((~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(int)) * 8)) >> 1)) {
                    if (!reported_overflow)
                        report_error(ctx, (enumerator->token), ("Enumerator value is out of range for int"), 0);
                    reported_overflow = 1;
                    v = (intmax_t)((~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(int)) * 8)) >> 1);
                }
                intmax_t current = v++;
                IR_Symbol *symbol = declare_name(ctx, enumerator->identifier, int_type, SYMBOL_ENUM_CONST, ((void *)0));
                if (symbol == ((void *)0))
                    continue;
                symbol->enum_value = current;
                IR_EnumItem *item = (IR_EnumItem *)alloc_memory(sizeof(IR_EnumItem), 1);
                *item = (IR_EnumItem){.token = symbol->token, .name = symbol->name, .value = current};
                list_append((items), (void *)(item), _Generic((item), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
            }
    enum_type->items = items;
}
IR_Type *analyze_type_name(Semantic *ctx, AST_TypeName *node) {
    DeclSpecInfo *info = analyze_decl_specs(ctx, node->spec_qual_list, 0);
    if (info == ((void *)0))
        return ((void *)0);
    ((void)(info->storage == ((void *)0)));
    ((void)(info->align == 0));
    ((void)(info->align_keyword == ((void *)0)));
    ((void)(info->is_inline == 0));
    ((void)(info->is_noreturn == 0));
    ((void)(info->is_thread_local == 0));
    if (node->abs_declarator == ((void *)0))
        return info->type;
    IR_Type *out_type = ((void *)0);
    Token *t = analyze_declarator(ctx, node->abs_declarator, info->type, &out_type);
    ((void)(t == ((void *)0)));
    return out_type;
}
static DeclSpecInfo *analyze_decl_specs(Semantic *ctx, List_AST_DeclSpec *decl_specs, _Bool no_declarator) {
    DeclSpecInfo *decl_spec_info = (DeclSpecInfo *)alloc_memory(sizeof(DeclSpecInfo), 1);
    decl_spec_info->type = ((void *)0);
    decl_spec_info->storage = ((void *)0);
    decl_spec_info->align = 0;
    decl_spec_info->align_keyword = ((void *)0);
    decl_spec_info->is_inline = 0;
    decl_spec_info->is_noreturn = 0;
    decl_spec_info->is_thread_local = 0;
    _Bool is_const = 0;
    _Bool is_restrict = 0;
    _Bool is_volatile = 0;
    _Bool is_atomic = 0;
    int type_bits = 0;
    IR_Type *other = ((void *)0);
    _Bool has_type_specifier = 0;
    _Bool has_error = 0;
    for (List *decl__l = (decl_specs); decl__l != ((void *)0) && decl__l->head != ((void *)0); decl__l = ((void *)0))
        for (ListNode *decl__n = decl__l->head; decl__n != ((void *)0); decl__n = decl__n->next)
            for (AST_DeclSpec *decl = (AST_DeclSpec *)decl__n->data; decl != ((void *)0); decl = ((void *)0)) {
                if (decl->specifier_type == SPEC_TYPE_SPEC) {
                    has_type_specifier = 1;
                    AST_TypeSpec *type = decl->specifier.type;
                    if (type->spec_type == TYPE_SPEC_KEYWORD) {
                        if (type->spec.keyword_spec == KEYWORD_VOID) {
                            if (type_bits & 1)
                                report_error(ctx, (type->token), ("Duplicate 'void' type specifier"), 0);
                            else
                                type_bits |= 1;
                        } else if (type->spec.keyword_spec == KEYWORD_CHAR) {
                            if (type_bits & 2)
                                report_error(ctx, (type->token), ("Duplicate 'char' type specifier"), 0);
                            else
                                type_bits |= 2;
                        } else if (type->spec.keyword_spec == KEYWORD_SHORT) {
                            if (type_bits & 4)
                                report_error(ctx, (type->token), ("Duplicate 'short' type specifier"), 0);
                            else
                                type_bits |= 4;
                        } else if (type->spec.keyword_spec == KEYWORD_INT) {
                            if (type_bits & 8)
                                report_error(ctx, (type->token), ("Duplicate 'int' type specifier"), 0);
                            else
                                type_bits |= 8;
                        } else if (type->spec.keyword_spec == KEYWORD_LONG) {
                            if (type_bits & 32)
                                report_error(ctx, (type->token), ("Too many 'long' type specifiers"), 0);
                            else if (type_bits & 16)
                                type_bits |= 32;
                            else
                                type_bits |= 16;
                        } else if (type->spec.keyword_spec == KEYWORD_FLOAT) {
                            if (type_bits & 64)
                                report_error(ctx, (type->token), ("Duplicate 'float' type specifier"), 0);
                            else
                                type_bits |= 64;
                        } else if (type->spec.keyword_spec == KEYWORD_DOUBLE) {
                            if (type_bits & 128)
                                report_error(ctx, (type->token), ("Duplicate 'double' type specifier"), 0);
                            else
                                type_bits |= 128;
                        } else if (type->spec.keyword_spec == KEYWORD_SIGNED) {
                            if (type_bits & 256)
                                report_error(ctx, (type->token), ("Duplicate 'signed' type specifier"), 0);
                            else
                                type_bits |= 256;
                        } else if (type->spec.keyword_spec == KEYWORD_UNSIGNED) {
                            if (type_bits & 512)
                                report_error(ctx, (type->token), ("Duplicate 'unsigned' type specifier"), 0);
                            else
                                type_bits |= 512;
                        } else if (type->spec.keyword_spec == KEYWORD_BOOL) {
                            if (type_bits & 1024)
                                report_error(ctx, (type->token), ("Duplicate '_Bool' type specifier"), 0);
                            else
                                type_bits |= 1024;
                        } else if (type->spec.keyword_spec == KEYWORD_IMAGINARY) {
                            report_error(ctx, (type->token), ("Imaginary types are not supported"), 0);
                            has_error = 1;
                        } else if (type->spec.keyword_spec == KEYWORD_COMPLEX) {
                            if (type_bits & 4096)
                                report_error(ctx, (type->token), ("Duplicate '_Complex' type specifier"), 0);
                            else
                                type_bits |= 4096;
                        } else
                            ((void)(0));
                    } else if (type->spec_type == TYPE_SPEC_ATOMIC) {
                        IR_Type *t = analyze_type_name(ctx, type->spec.atomic_spec);
                        if (t == ((void *)0)) {
                            has_error = 1;
                            continue;
                        }
                        if (t->type_kind == TYPE_FUNCTION || t->type_kind == TYPE_ARRAY) {
                            report_error(ctx, (type->token), ("Atomic specifier cannot be applied to function or array types"), 0);
                            has_error = 1;
                            continue;
                        }
                        if (t->is_atomic || t->is_const || t->is_volatile || t->is_restrict) {
                            report_error(ctx, (type->token), ("Atomic specifier cannot be combined with atomic, const, volatile, or restrict qualifiers"), 0);
                            has_error = 1;
                            continue;
                        }
                        if (other != ((void *)0)) {
                            report_error(ctx, (type->token), ("Cannot combine atomic specifier with other type specifiers"), 0);
                            continue;
                        }
                        other = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
                        memcpy(other, t, sizeof(IR_Type));
                        other->token = type->token;
                        other->is_atomic = 1;
                    } else if (type->spec_type == TYPE_SPEC_STRUCT_UNION || type->spec_type == TYPE_SPEC_ENUM) {
                        _Bool is_enum = type->spec_type == TYPE_SPEC_ENUM;
                        Token *tag = ((void *)0);
                        _Bool has_body = 0;
                        IR_TypeKind kind = TYPE_ENUM;
                        if (is_enum) {
                            tag = type->spec.enum_spec.identifier;
                            has_body = type->spec.enum_spec.enumerators != ((void *)0);
                        } else {
                            tag = type->spec.struct_union_spec.identifier;
                            has_body = type->spec.struct_union_spec.members != ((void *)0);
                            kind = TYPE_UNION;
                            if (type->spec.struct_union_spec.is_struct)
                                kind = TYPE_STRUCT;
                        }
                        IR_Type *tag_type = ((void *)0);
                        if (tag != ((void *)0)) {
                            IR_Symbol *symbol = find_symbol(ctx->scope, tag->value, 0, has_body || (no_declarator && !is_enum && decl_specs->head == decl_specs->tail));
                            if (symbol != ((void *)0))
                                tag_type = symbol->type;
                        }
                        if (tag_type != ((void *)0) && tag_type->type_kind != kind) {
                            report_error(ctx, (tag), ("Tag was previously declared as a different kind of struct/union/enum"), 0);
                            has_error = 1;
                            continue;
                        }
                        if (tag_type == ((void *)0)) {
                            if (is_enum && !has_body)
                                report_error(ctx, (tag), ("Forward reference to enum type"), 1);
                            tag_type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
                            *tag_type = (IR_Type){.token = type->token, .type_kind = kind};
                            if (is_enum) {
                                tag_type->type.enum_type = (IR_Enum *)alloc_memory(sizeof(IR_Enum), 1);
                                *tag_type->type.enum_type = (IR_Enum){.token = tag, .name = ((void *)0), .items = ((void *)0)};
                            } else {
                                tag_type->type.struct_union_type = (IR_StructUnion *)alloc_memory(sizeof(IR_StructUnion), 1);
                                *tag_type->type.struct_union_type = (IR_StructUnion){.token = tag, .name = ((void *)0), .members = ((void *)0), .size = 0, .align = 0, .is_defining = 0};
                            }
                            if (tag != ((void *)0)) {
                                if (is_enum)
                                    tag_type->type.enum_type->name = tag->value;
                                else
                                    tag_type->type.struct_union_type->name = tag->value;
                                list_append((ctx->scope->tags), (void *)(create_symbol(tag, tag->value, tag_type, SYMBOL_TAG)), _Generic((create_symbol(tag, tag->value, tag_type, SYMBOL_TAG)), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
                            }
                        }
                        if (has_body) {
                            if (is_complete_type(tag_type) || (!is_enum && tag_type->type.struct_union_type->is_defining))
                                report_error(ctx, (tag), ("Redefinition of struct/union/enum tag"), 0);
                            else if (is_enum)
                                analyze_enum(ctx, tag_type->type.enum_type, type->spec.enum_spec.enumerators);
                            else {
                                tag_type->type.struct_union_type->is_defining = 1;
                                analyze_struct_union(ctx, tag_type->type.struct_union_type, type->spec.struct_union_spec.members, kind == TYPE_STRUCT);
                                tag_type->type.struct_union_type->is_defining = 0;
                            }
                        }
                        if (other != ((void *)0)) {
                            report_error(ctx, (type->token), ("Cannot combine struct/union/enum specifier with other type specifiers"), 0);
                            continue;
                        }
                        other = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
                        memcpy(other, tag_type, sizeof(IR_Type));
                        other->token = type->token;
                    } else if (type->spec_type == TYPE_SPEC_TYPEDEF_NAME) {
                        IR_Symbol *symbol = find_symbol(ctx->scope, type->spec.typedef_name->value, 1, 0);
                        if (symbol == ((void *)0) || symbol->kind != SYMBOL_TYPEDEF) {
                            report_error(ctx, (type->spec.typedef_name), ("Unknown typedef name"), 0);
                            has_error = 1;
                            continue;
                        }
                        if (other != ((void *)0)) {
                            report_error(ctx, (type->spec.typedef_name), ("Cannot combine typedef name with other type specifiers"), 0);
                            continue;
                        }
                        other = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
                        memcpy(other, symbol->type, sizeof(IR_Type));
                        other->token = type->spec.typedef_name;
                    } else
                        ((void)(0));
                } else if (decl->specifier_type == SPEC_ALIGNMENT) {
                    intmax_t value = 0;
                    if (decl->specifier.alignment.is_type_name) {
                        IR_Type *type = analyze_type_name(ctx, decl->specifier.alignment.spec.type_name);
                        if (type == ((void *)0))
                            continue;
                        value = (intmax_t)type->align;
                    } else {
                        IR_Expression *expr = analyze_conditional_expression(ctx, decl->specifier.alignment.spec.constant_expression);
                        if (expr == ((void *)0))
                            continue;
                        if (!eval_const_int(expr, &value)) {
                            report_error(ctx, (decl->token), ("Alignment specifier is not a constant expression"), 0);
                            continue;
                        }
                    }
                    if (value == 0)
                        continue;
                    if (value < 0 || (value & (value - 1)) != 0) {
                        report_error(ctx, (decl->token), ("Alignment specifier must be a positive power of two"), 0);
                        continue;
                    }
                    if (decl_spec_info->align <= (uintmax_t)value) {
                        decl_spec_info->align = (uintmax_t)value;
                        decl_spec_info->align_keyword = decl->token;
                    }
                } else if (decl->specifier_type == SPEC_KEYWORD) {
                    if (decl->specifier.keyword == KEYWORD_TYPEDEF || decl->specifier.keyword == KEYWORD_EXTERN || decl->specifier.keyword == KEYWORD_STATIC || decl->specifier.keyword == KEYWORD_AUTO || decl->specifier.keyword == KEYWORD_REGISTER) {
                        if (decl_spec_info->storage != ((void *)0))
                            report_error(ctx, (decl->token), ("Multiple storage class specifiers"), 0);
                        else
                            decl_spec_info->storage = decl->specifier.keyword;
                    } else if (decl->specifier.keyword == KEYWORD_THREAD_LOCAL)
                        decl_spec_info->is_thread_local = 1;
                    else if (decl->specifier.keyword == KEYWORD_CONST)
                        is_const = 1;
                    else if (decl->specifier.keyword == KEYWORD_RESTRICT)
                        is_restrict = 1;
                    else if (decl->specifier.keyword == KEYWORD_VOLATILE)
                        is_volatile = 1;
                    else if (decl->specifier.keyword == KEYWORD_ATOMIC)
                        is_atomic = 1;
                    else if (decl->specifier.keyword == KEYWORD_INLINE)
                        decl_spec_info->is_inline = 1;
                    else if (decl->specifier.keyword == KEYWORD_NORETURN)
                        decl_spec_info->is_noreturn = 1;
                    else
                        ((void)(0));
                } else
                    ((void)(0));
            }
    if (other == ((void *)0)) {
        if (has_error)
            return ((void *)0);
        other = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
        other->type.basic_type = ((void *)0);
        other->token = ((AST_DeclSpec *)list_peek_front((decl_specs), _Generic((AST_DeclSpec *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type)))->token;
        switch (type_bits) {
        case 0:
            other->type_kind = TYPE_INT;
            if (!has_type_specifier)
                report_error(ctx, (other->token), ("No type specifier, defaulting to 'int'"), 1);
            break;
        case 1:
            other->type_kind = TYPE_VOID;
            break;
        case 2:
            other->type_kind = TYPE_CHAR;
            break;
        case 258:
            other->type_kind = TYPE_S_CHAR;
            break;
        case 514:
            other->type_kind = TYPE_U_CHAR;
            break;
        case 4:
        case 12:
        case 260:
        case 268:
            other->type_kind = TYPE_SHORT;
            break;
        case 516:
        case 524:
            other->type_kind = TYPE_U_SHORT;
            break;
        case 8:
        case 256:
        case 264:
            other->type_kind = TYPE_INT;
            break;
        case 512:
        case 520:
            other->type_kind = TYPE_U_INT;
            break;
        case 16:
        case 24:
        case 272:
        case 280:
            other->type_kind = TYPE_LONG;
            break;
        case 528:
        case 536:
            other->type_kind = TYPE_U_LONG;
            break;
        case 48:
        case 56:
        case 304:
        case 312:
            other->type_kind = TYPE_LONG_LONG;
            break;
        case 560:
        case 568:
            other->type_kind = TYPE_U_LONG_LONG;
            break;
        case 64:
            other->type_kind = TYPE_FLOAT;
            break;
        case 128:
            other->type_kind = TYPE_DOUBLE;
            break;
        case 144:
            other->type_kind = TYPE_LONG_DOUBLE;
            break;
        case 1024:
            other->type_kind = TYPE_BOOL;
            break;
        case 4160:
            other->type_kind = TYPE_FLOAT_COMPLEX;
            break;
        case 4096:
        case 4224:
            other->type_kind = TYPE_DOUBLE_COMPLEX;
            break;
        case 4240:
            other->type_kind = TYPE_LONG_DOUBLE_COMPLEX;
            break;
        case 2112:
            other->type_kind = TYPE_FLOAT_IMAGINARY;
            break;
        case 2048:
        case 2176:
            other->type_kind = TYPE_DOUBLE_IMAGINARY;
            break;
        case 2192:
            other->type_kind = TYPE_LONG_DOUBLE_IMAGINARY;
            break;
        default:
            report_error(ctx, (other->token), ("Invalid combination of type specifiers"), 0);
            return ((void *)0);
        }
    } else if (type_bits > 0) {
        report_error(ctx, (other->token), ("Cannot combine type specifiers with struct/union/enum/typedef"), 0);
        return ((void *)0);
    }
    IR_Type *qualified = other;
    while (qualified->type_kind == TYPE_ARRAY)
        qualified = qualified->type.array.element_type;
    if (is_restrict && (qualified->type_kind != TYPE_POINTER || qualified->type.pointer_type->type_kind == TYPE_FUNCTION)) {
        report_error(ctx, (other->token), ("'restrict' requires a pointer to an object type"), 0);
        is_restrict = 0;
    }
    other = add_qualifier(other, is_const, is_volatile, is_restrict);
    other->size = get_type_size(other);
    other->align = get_type_align(other);
    decl_spec_info->type = other;
    if (decl_spec_info->is_thread_local && decl_spec_info->storage != ((void *)0) && decl_spec_info->storage != KEYWORD_EXTERN && decl_spec_info->storage != KEYWORD_STATIC)
        report_error(ctx, (other->token), ("Thread-local storage class is only allowed with 'extern' or 'static'"), 0);
    if (is_atomic && (other->type_kind == TYPE_FUNCTION || other->type_kind == TYPE_ARRAY))
        report_error(ctx, (other->token), ("'atomic' qualifier is not allowed for function or array types"), 0);
    else
        other->is_atomic |= is_atomic;
    return decl_spec_info;
}
static IR_Type *analyze_pointer(Semantic *ctx, AST_Pointer *node, IR_Type *base) {
    if (node == ((void *)0))
        return base;
    ((void)(node->token != ((void *)0)));
    if (base == ((void *)0))
        return ((void *)0);
    IR_Type *type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
    type->token = node->token;
    type->type_kind = TYPE_POINTER;
    type->type.pointer_type = base;
    type->size = sizeof(void *);
    type->align = _Alignof(void *);
    for (List *qual__l = (node->type_qualifiers); qual__l != ((void *)0) && qual__l->head != ((void *)0); qual__l = ((void *)0))
        for (ListNode *qual__n = qual__l->head; qual__n != ((void *)0); qual__n = qual__n->next)
            for (string qual = (string)qual__n->data; qual != ((void *)0); qual = ((void *)0)) {
                if (qual == KEYWORD_CONST) {
                    if (type->is_const)
                        report_error(ctx, (node->token), ("Duplicate 'const' qualifier"), 1);
                    type->is_const = 1;
                } else if (qual == KEYWORD_VOLATILE) {
                    if (type->is_volatile)
                        report_error(ctx, (node->token), ("Duplicate 'volatile' qualifier"), 1);
                    type->is_volatile = 1;
                } else if (qual == KEYWORD_RESTRICT) {
                    if (base != ((void *)0) && base->type_kind == TYPE_FUNCTION)
                        report_error(ctx, (node->token), ("'restrict' qualifier is not allowed for function pointer"), 0);
                    else if (type->is_restrict)
                        report_error(ctx, (node->token), ("Duplicate 'restrict' qualifier"), 1);
                    type->is_restrict = 1;
                } else if (qual == KEYWORD_ATOMIC) {
                    if (type->is_atomic)
                        report_error(ctx, (node->token), ("Duplicate 'atomic' qualifier"), 1);
                    type->is_atomic = 1;
                } else
                    ((void)(0));
            }
    return analyze_pointer(ctx, node->pointer, type);
}
static IR_Type *analyze_array_suffix(Semantic *ctx, AST_DirectDeclarator *node, IR_Type *base) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    ((void)(node->decl_type == DECLARATOR_ARRAY || node->decl_type == DECLARATOR_INCOMPLETE_ARRAY));
    if (node->decl_type == DECLARATOR_ARRAY) {
        ((void)(node->decl.array.assignment_expression != ((void *)0)));
        ((void)(node->decl.array.assignment_expression->token != ((void *)0)));
    }
    if (base == ((void *)0))
        return ((void *)0);
    if (base->type_kind == TYPE_FUNCTION) {
        report_error(ctx, (node->token), ("Array of functions is not allowed"), 0);
        return ((void *)0);
    }
    if (!is_complete_type(base)) {
        report_error(ctx, (node->token), ("Array has incomplete element type"), 0);
        return ((void *)0);
    }
    IR_Type *type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
    type->token = node->token;
    type->type_kind = TYPE_ARRAY;
    type->type.array.element_type = base;
    if (base->type_kind == TYPE_STRUCT || base->type_kind == TYPE_UNION)
        type->align = base->type.struct_union_type->align;
    else
        type->align = base->align;
    List_string type_qualifiers = ((void *)0);
    if (node->decl_type == DECLARATOR_ARRAY) {
        type_qualifiers = node->decl.array.type_qualifiers;
        AST_AssignmentExpression *length_expr = node->decl.array.assignment_expression;
        IR_Expression *expr = analyze_assignment_expression(ctx, length_expr);
        if (expr == ((void *)0))
            return ((void *)0);
        intmax_t length = 0;
        if (!eval_const_int(expr, &length)) {
            report_error(ctx, (length_expr->token), ("Array size is not an integer constant expression"), 0);
            return ((void *)0);
        }
        if (length <= 0) {
            report_error(ctx, (length_expr->token), ("Array size must be greater than 0"), 0);
            return ((void *)0);
        }
        uintmax_t element_size = (((base)->type_kind == TYPE_STRUCT || (base)->type_kind == TYPE_UNION) ? (base)->type.struct_union_type->size : (base)->size);
        if (element_size > 0 && (uintmax_t)length > ((~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(ptrdiff_t)) * 8)) >> 1) / element_size) {
            report_error(ctx, (length_expr->token), ("Array is too large"), 0);
            return ((void *)0);
        }
        type->type.array.length = (uintmax_t)length;
        type->size = (uintmax_t)length * element_size;
    } else
        type_qualifiers = node->decl.incomplete_array.type_qualifiers;
    for (List *qual__l = (type_qualifiers); qual__l != ((void *)0) && qual__l->head != ((void *)0); qual__l = ((void *)0))
        for (ListNode *qual__n = qual__l->head; qual__n != ((void *)0); qual__n = qual__n->next)
            for (string qual = (string)qual__n->data; qual != ((void *)0); qual = ((void *)0)) {
                if (qual == KEYWORD_CONST) {
                    if (type->is_const)
                        report_error(ctx, (node->token), ("Duplicate 'const' qualifier"), 1);
                    type->is_const = 1;
                } else if (qual == KEYWORD_VOLATILE) {
                    if (type->is_volatile)
                        report_error(ctx, (node->token), ("Duplicate 'volatile' qualifier"), 1);
                    type->is_volatile = 1;
                } else if (qual == KEYWORD_RESTRICT) {
                    if (type->is_restrict)
                        report_error(ctx, (node->token), ("Duplicate 'restrict' qualifier"), 1);
                    type->is_restrict = 1;
                } else if (qual == KEYWORD_ATOMIC) {
                    if (type->is_atomic)
                        report_error(ctx, (node->token), ("Duplicate 'atomic' qualifier"), 1);
                    type->is_atomic = 1;
                } else
                    ((void)(0));
            }
    return type;
}
static IR_Type *analyze_func_suffix(Semantic *ctx, AST_DirectDeclarator *node, IR_Type *base) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    ((void)(node->decl_type == DECLARATOR_FUNC));
    ((void)(node->decl.func.param_decls != ((void *)0)));
    if (base == ((void *)0))
        return ((void *)0);
    _Bool has_error = 0;
    if (base->type_kind == TYPE_ARRAY) {
        report_error(ctx, (node->token), ("Function cannot return an array"), 0);
        has_error = 1;
    } else if (base->type_kind == TYPE_FUNCTION) {
        report_error(ctx, (node->token), ("Function cannot return a function"), 0);
        has_error = 1;
    }
    IR_FuncProto *proto = (IR_FuncProto *)alloc_memory(sizeof(IR_FuncProto), 1);
    *proto = (IR_FuncProto){.token = node->token, .params = list_create(_Generic((IR_Param *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type)), .return_type = base, .is_variadic = node->decl.func.is_variadic, .scope = create_scope(ctx->scope, SCOPE_PROTO)};
    _Bool is_only_param = node->decl.func.param_decls->head != ((void *)0) && node->decl.func.param_decls->head->next == ((void *)0) && !proto->is_variadic;
    ctx->scope = proto->scope;
    for (List *param__l = (node->decl.func.param_decls); param__l != ((void *)0) && param__l->head != ((void *)0); param__l = ((void *)0))
        for (ListNode *param__n = param__l->head; param__n != ((void *)0); param__n = param__n->next)
            for (AST_ParamDecl *param = (AST_ParamDecl *)param__n->data; param != ((void *)0); param = ((void *)0)) {
                ((void)(param->token != ((void *)0)));
                ((void)(param->decl_specs != ((void *)0)));
                ((void)(param->decl != ((void *)0) || param->is_abs));
                DeclSpecInfo *info = analyze_decl_specs(ctx, param->decl_specs, 0);
                if (info == ((void *)0)) {
                    has_error = 1;
                    continue;
                }
                IR_Type *type = info->type;
                Token *id = ((void *)0);
                if (param->decl != ((void *)0)) {
                    id = analyze_declarator(ctx, param->decl, info->type, &type);
                    if (type == ((void *)0)) {
                        has_error = 1;
                        continue;
                    }
                }
                ((void)(param->is_abs == (id == ((void *)0))));
                if ((info->storage != ((void *)0) && info->storage != KEYWORD_REGISTER) || info->is_thread_local) {
                    report_error(ctx, (param->token), ("Invalid storage class for parameter"), 0);
                    has_error = 1;
                    continue;
                }
                if (info->align != 0) {
                    report_error(ctx, (info->align_keyword), ("Alignment specifier is not allowed for parameter"), 0);
                    has_error = 1;
                    continue;
                }
                if (info->is_inline || info->is_noreturn) {
                    report_error(ctx, (param->token), ("Function specifier is not allowed for parameter"), 0);
                    has_error = 1;
                    continue;
                }
                if (type->type_kind == TYPE_VOID) {
                    _Bool is_unqualified = !type->is_const && !type->is_volatile && !type->is_restrict && !type->is_atomic;
                    if (!is_only_param || id != ((void *)0) || !is_unqualified) {
                        report_error(ctx, (param->token), ("'void' must be the only parameter, unnamed and unqualified"), 0);
                        has_error = 1;
                    }
                    continue;
                }
                if (type->type_kind == TYPE_ARRAY) {
                    IR_Type *ptr = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
                    *ptr = (IR_Type){.token = type->token, .type.pointer_type = type->type.array.element_type, .type_kind = TYPE_POINTER, .size = sizeof(void *), .align = _Alignof(void *), .is_const = type->is_const, .is_volatile = type->is_volatile, .is_restrict = type->is_restrict, .is_atomic = type->is_atomic};
                    type = ptr;
                } else if (type->type_kind == TYPE_FUNCTION) {
                    IR_Type *ptr = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
                    *ptr = (IR_Type){.token = type->token, .type.pointer_type = type, .type_kind = TYPE_POINTER, .size = sizeof(void *), .align = _Alignof(void *)};
                    type = ptr;
                }
                IR_Param *ir_param = (IR_Param *)alloc_memory(sizeof(IR_Param), 1);
                *ir_param = (IR_Param){.token = param->token, .type = type};
                if (id != ((void *)0)) {
                    ir_param->symbol = declare_name(ctx, id, type, SYMBOL_VAR, info->storage);
                    if (ir_param->symbol == ((void *)0))
                        has_error = 1;
                }
                list_append((proto->params), (void *)(ir_param), _Generic((ir_param), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
            }
    ctx->scope = proto->scope->parent;
    if (has_error)
        return ((void *)0);
    IR_Type *type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
    type->token = node->token;
    type->type_kind = TYPE_FUNCTION;
    type->type.func_type = proto;
    return type;
}
static Token *analyze_direct_declarator(Semantic *ctx, AST_DirectDeclarator *node, IR_Type *base, IR_Type **out_type) {
    if (node == ((void *)0)) {
        *out_type = base;
        return ((void *)0);
    }
    ((void)(node->token != ((void *)0)));
    if (node->decl_type == DECLARATOR_ID) {
        ((void)(node->decl.identifier != ((void *)0)));
        *out_type = base;
        return node->decl.identifier;
    } else if (node->decl_type == DECLARATOR_DECL) {
        ((void)(node->decl.declarator != ((void *)0)));
        return analyze_declarator(ctx, node->decl.declarator, base, out_type);
    } else {
        IR_Type *type = ((void *)0);
        AST_DirectDeclarator *direct_decl = ((void *)0);
        if (node->decl_type == DECLARATOR_ARRAY) {
            type = analyze_array_suffix(ctx, node, base);
            direct_decl = node->decl.array.direct_declarator;
        } else if (node->decl_type == DECLARATOR_INCOMPLETE_ARRAY) {
            type = analyze_array_suffix(ctx, node, base);
            direct_decl = node->decl.incomplete_array.direct_declarator;
        } else if (node->decl_type == DECLARATOR_FUNC) {
            type = analyze_func_suffix(ctx, node, base);
            direct_decl = node->decl.func.direct_declarator;
        } else
            ((void)(0));
        return analyze_direct_declarator(ctx, direct_decl, type, out_type);
    }
}
static Token *analyze_declarator(Semantic *ctx, AST_Declarator *node, IR_Type *base, IR_Type **out_type) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    ((void)(node->pointer != ((void *)0) || node->direct_declarator != ((void *)0)));
    IR_Type *type = analyze_pointer(ctx, node->pointer, base);
    return analyze_direct_declarator(ctx, node->direct_declarator, type, out_type);
}
static IR_Expression *analyze_initializer_scalar(Semantic *ctx, Token *token, IR_Expression *expr, IR_Type *type) {
    ((void)(token != ((void *)0)));
    ((void)(type != ((void *)0)));
    ((void)(expr != ((void *)0)));
    if (type->type_kind == TYPE_ARRAY) {
        if (expr->expr_type != EXPR_STRING || !((type->type.array.element_type)->type_kind == TYPE_CHAR || (type->type.array.element_type)->type_kind == TYPE_S_CHAR || (type->type.array.element_type)->type_kind == TYPE_U_CHAR)) {
            report_error(ctx, (token), ("Array must be initialized with a brace-enclosed initializer or string literal"), 0);
            return ((void *)0);
        }
        size_t length = expr->expr.string_literal.length;
        if (type->type.array.length == 0) {
            type->type.array.length = length + 1;
            type->size = (length + 1) * type->type.array.element_type->size;
        } else if (length > type->type.array.length)
            report_error(ctx, (token), ("Initializer string for char array is too long"), 1);
    } else
        expr = convert_for_assignment(ctx, expr, type, token);
    return expr;
}
static void analyze_error_initializer(Semantic *ctx, AST_Initializer *node) {
    ((void)(node != ((void *)0)));
    if (!node->is_assignment_expr) {
        for (List *item__l = (node->init.inits); item__l != ((void *)0) && item__l->head != ((void *)0); item__l = ((void *)0))
            for (ListNode *item__n = item__l->head; item__n != ((void *)0); item__n = item__n->next)
                for (AST_InitializerItem *item = (AST_InitializerItem *)item__n->data; item != ((void *)0); item = ((void *)0)) {
                    for (List *designator__l = (item->designation); designator__l != ((void *)0) && designator__l->head != ((void *)0); designator__l = ((void *)0))
                        for (ListNode *designator__n = designator__l->head; designator__n != ((void *)0); designator__n = designator__n->next)
                            for (AST_Designator *designator = (AST_Designator *)designator__n->data; designator != ((void *)0); designator = ((void *)0)) {
                                if (designator->is_index)
                                    analyze_conditional_expression(ctx, designator->designator.index_expr);
                            }
                    analyze_error_initializer(ctx, item->initializer);
                }
    } else
        analyze_assignment_expression(ctx, node->init.assignment_expr);
}
static void analyze_initializer_items(Semantic *ctx, IR_Type *type, InitCursor *cursor, _Bool is_braced, InitNode *tree) {
    ((void)(cursor != ((void *)0)));
    ((void)(cursor->node != ((void *)0)));
    ((void)(cursor->node->data != ((void *)0)));
    ((void)(type != ((void *)0)));
    ((void)(type->type_kind == TYPE_ARRAY || type->type_kind == TYPE_STRUCT || type->type_kind == TYPE_UNION));
    ((void)(tree != ((void *)0)));
    uintmax_t index = 0;
    uintmax_t max_index = 0;
    ListNode *member_node = ((void *)0);
    if (type->type_kind != TYPE_ARRAY && !((type->type.struct_union_type->members) == ((void *)0) || (type->type.struct_union_type->members)->head == ((void *)0)))
        member_node = type->type.struct_union_type->members->head;
    ListNode *start = cursor->node;
    while (cursor->node != ((void *)0)) {
        ((void)(cursor->node->data != ((void *)0)));
        _Bool is_first = cursor->node == start;
        if (cursor->designator != ((void *)0) && !is_braced && !is_first)
            return;
        AST_InitializerItem *item = cursor->node->data;
        IR_Type *placement_type = ((void *)0);
        uintmax_t placement_offset = 0;
        IR_StructUnionDecl *decl = ((void *)0);
        if (type->type_kind == TYPE_ARRAY) {
            if (cursor->designator != ((void *)0)) {
                AST_Designator *designator = cursor->designator->data;
                if (!designator->is_index) {
                    report_error(ctx, (designator->token), ("Member designator is not allowed for array type"), 0);
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                IR_Expression *expr = analyze_conditional_expression(ctx, designator->designator.index_expr);
                if (expr == ((void *)0)) {
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                intmax_t v = 0;
                char *msg = ((void *)0);
                uintmax_t element_size = (((type->type.array.element_type)->type_kind == TYPE_STRUCT || (type->type.array.element_type)->type_kind == TYPE_UNION) ? (type->type.array.element_type)->type.struct_union_type->size : (type->type.array.element_type)->size);
                if (!eval_const_int(expr, &v))
                    msg = "Array index is not a constant expression";
                else if (v < 0)
                    msg = "Array index is negative";
                else if (type->type.array.length > 0 && (uintmax_t)v >= type->type.array.length)
                    msg = "Array index is out of bounds";
                else if (type->type.array.length == 0 && element_size > 0 && (uintmax_t)v >= ((~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(ptrdiff_t)) * 8)) >> 1) / element_size)
                    msg = "Array is too large";
                if (msg != ((void *)0)) {
                    report_error(ctx, (designator->token), (msg), 0);
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                index = (uintmax_t)v;
                cursor->designator = cursor->designator->next;
            }
            if (type->type.array.length > 0 && index >= type->type.array.length) {
                if (!is_braced)
                    return;
                report_error(ctx, (item->token), ("Excess elements in array initializer"), 1);
                analyze_error_initializer(ctx, item->initializer);
                update_cursor(cursor);
                continue;
            }
            placement_type = type->type.array.element_type;
            placement_offset = tree->offset + index * (((placement_type)->type_kind == TYPE_STRUCT || (placement_type)->type_kind == TYPE_UNION) ? (placement_type)->type.struct_union_type->size : (placement_type)->size);
        } else {
            if (cursor->designator != ((void *)0)) {
                AST_Designator *designator = cursor->designator->data;
                if (designator->is_index) {
                    report_error(ctx, (designator->token), ("Array index designator is not allowed for struct/union type"), 0);
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                ((void)(designator->designator.member->type == TOKEN_IDENTIFIER));
                ListNode *member = find_member(type->type.struct_union_type->members, designator->designator.member->value);
                if (member == ((void *)0)) {
                    report_error(ctx, (designator->token), ("Member designator does not match any member of struct/union"), 0);
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                decl = member->data;
                if (decl->type->type_kind == TYPE_ARRAY && decl->type->type.array.length == 0) {
                    report_error(ctx, (designator->token), ("Initialization of flexible array member is not supported"), 0);
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                if (decl->name != ((void *)0))
                    cursor->designator = cursor->designator->next;
                member_node = member;
            }
            for (; member_node != ((void *)0); member_node = member_node->next) {
                decl = member_node->data;
                if (decl->type->type_kind == TYPE_ARRAY && decl->type->type.array.length == 0)
                    continue;
                if (decl->name != ((void *)0) || decl->type->type_kind == TYPE_STRUCT || decl->type->type_kind == TYPE_UNION)
                    break;
            }
            if (member_node == ((void *)0)) {
                if (!is_braced && !is_first)
                    return;
                report_error(ctx, (item->token), ("Excess elements in struct/union initializer"), 1);
                if (cursor->expr == ((void *)0))
                    analyze_error_initializer(ctx, item->initializer);
                update_cursor(cursor);
                continue;
            }
            ((void)(decl != ((void *)0)));
            placement_type = decl->type;
            placement_offset = tree->offset + decl->offset;
        }
        InitNode *child = get_child(tree, index, decl, placement_type, placement_offset, item->token);
        if (cursor->designator != ((void *)0)) {
            AST_Designator *designator = cursor->designator->data;
            if (placement_type->type_kind == TYPE_ARRAY || placement_type->type_kind == TYPE_STRUCT || placement_type->type_kind == TYPE_UNION) {
                analyze_initializer_items(ctx, placement_type, cursor, 0, child);
            } else {
                report_error(ctx, (designator->token), ("Designator is not allowed for scalar type"), 0);
                analyze_error_initializer(ctx, item->initializer);
                update_cursor(cursor);
            }
        } else if (!item->initializer->is_assignment_expr) {
            analyze_initializer(ctx, item->initializer, &placement_type, child);
            update_cursor(cursor);
        } else {
            if (cursor->expr == ((void *)0))
                cursor->expr = analyze_assignment_expression(ctx, item->initializer->init.assignment_expr);
            _Bool is_recursive = 0;
            if (cursor->expr != ((void *)0)) {
                IR_Expression *init = ((void *)0);
                _Bool is_direct = (placement_type->type_kind != TYPE_ARRAY && placement_type->type_kind != TYPE_STRUCT && placement_type->type_kind != TYPE_UNION) || (placement_type->type_kind == TYPE_ARRAY && ((placement_type->type.array.element_type)->type_kind == TYPE_CHAR || (placement_type->type.array.element_type)->type_kind == TYPE_S_CHAR || (placement_type->type.array.element_type)->type_kind == TYPE_U_CHAR) && cursor->expr->expr_type == EXPR_STRING) || (placement_type->type_kind != TYPE_ARRAY && cursor->expr->type->type_kind == placement_type->type_kind && cursor->expr->type->type.struct_union_type == placement_type->type.struct_union_type);
                if (!is_direct) {
                    is_recursive = 1;
                    analyze_initializer_items(ctx, placement_type, cursor, 0, child);
                } else
                    init = analyze_initializer_scalar(ctx, item->token, cursor->expr, placement_type);
                if (init != ((void *)0)) {
                    child->expr = init;
                    child->token = init->token;
                    child->is_set = 1;
                    child->head = ((void *)0);
                    child->tail = ((void *)0);
                }
            }
            if (!is_recursive)
                update_cursor(cursor);
        }
        if (type->type_kind == TYPE_ARRAY) {
            index++;
            if (index > max_index)
                max_index = index;
        } else
            member_node = type->type_kind == TYPE_STRUCT ? member_node->next : ((void *)0);
    }
    if (type->type_kind == TYPE_ARRAY && type->type.array.length == 0) {
        type->type.array.length = max_index;
        type->size = max_index * (((type->type.array.element_type)->type_kind == TYPE_STRUCT || (type->type.array.element_type)->type_kind == TYPE_UNION) ? (type->type.array.element_type)->type.struct_union_type->size : (type->type.array.element_type)->size);
    }
}
void analyze_initializer(Semantic *ctx, AST_Initializer *node, IR_Type **target_type, InitNode *tree) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    ((void)(target_type != ((void *)0)));
    ((void)(*target_type != ((void *)0)));
    ((void)(tree != ((void *)0)));
    tree->token = node->token;
    tree->expr = ((void *)0);
    tree->head = ((void *)0);
    tree->tail = ((void *)0);
    tree->is_set = 1;
    IR_Type *type = *target_type;
    if (type->type_kind == TYPE_ARRAY && type->type.array.length == 0) {
        type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
        *type = * *target_type;
        *target_type = type;
        tree->type = type;
    }
    if (node->is_assignment_expr) {
        ((void)(node->init.assignment_expr != ((void *)0)));
        IR_Expression *expr = analyze_assignment_expression(ctx, node->init.assignment_expr);
        if (expr == ((void *)0))
            return;
        expr = analyze_initializer_scalar(ctx, node->token, expr, type);
        if (expr != ((void *)0)) {
            tree->expr = expr;
            tree->token = expr->token;
        }
        return;
    }
    ((void)(node->init.inits != ((void *)0)));
    if (type->type_kind != TYPE_ARRAY && type->type_kind != TYPE_STRUCT && type->type_kind != TYPE_UNION) {
        _Bool is_first = 1;
        for (List *item__l = (node->init.inits); item__l != ((void *)0) && item__l->head != ((void *)0); item__l = ((void *)0))
            for (ListNode *item__n = item__l->head; item__n != ((void *)0); item__n = item__n->next)
                for (AST_InitializerItem *item = (AST_InitializerItem *)item__n->data; item != ((void *)0); item = ((void *)0)) {
                    ((void)(item->token != ((void *)0)));
                    ((void)(item->initializer != ((void *)0)));
                    if (!((item->designation) == ((void *)0) || (item->designation)->head == ((void *)0))) {
                        report_error(ctx, (item->token), ("Designator is not allowed for scalar type"), 0);
                        analyze_error_initializer(ctx, item->initializer);
                        continue;
                    }
                    if (!is_first) {
                        report_error(ctx, (item->token), ("Excess elements in scalar initializer"), 1);
                        analyze_error_initializer(ctx, item->initializer);
                        continue;
                    }
                    is_first = 0;
                    if (!item->initializer->is_assignment_expr)
                        report_error(ctx, (item->token), ("Too many braces around scalar initializer"), 1);
                    analyze_initializer(ctx, item->initializer, target_type, tree);
                }
        return;
    }
    if (((node->init.inits) == ((void *)0) || (node->init.inits)->head == ((void *)0))) {
        if (type->type_kind == TYPE_ARRAY && type->type.array.length == 0)
            report_error(ctx, (node->token), ("Cannot deduce array size from empty initializer"), 0);
        return;
    }
    InitCursor *cursor = &(InitCursor){.node = node->init.inits->head, .designator = ((void *)0), .expr = ((void *)0)};
    ((void)(cursor->node != ((void *)0) && cursor->node->data != ((void *)0)));
    AST_InitializerItem *item = cursor->node->data;
    if (!((item->designation) == ((void *)0) || (item->designation)->head == ((void *)0)))
        cursor->designator = item->designation->head;
    if (type->type_kind == TYPE_ARRAY && ((type->type.array.element_type)->type_kind == TYPE_CHAR || (type->type.array.element_type)->type_kind == TYPE_S_CHAR || (type->type.array.element_type)->type_kind == TYPE_U_CHAR) && cursor->designator == ((void *)0)) {
        if (item->initializer->is_assignment_expr) {
            cursor->expr = analyze_assignment_expression(ctx, item->initializer->init.assignment_expr);
            if (cursor->expr == ((void *)0) || cursor->expr->expr_type == EXPR_STRING) {
                if (cursor->expr != ((void *)0)) {
                    IR_Expression *expr = analyze_initializer_scalar(ctx, item->token, cursor->expr, type);
                    if (expr != ((void *)0)) {
                        tree->expr = expr;
                        tree->token = expr->token;
                    }
                    if (cursor->node->next != ((void *)0))
                        report_error(ctx, (((AST_InitializerItem *)cursor->node->next->data)->token), ("Excess elements in char array initializer"), 1);
                }
                for (ListNode *excess = cursor->node->next; excess != ((void *)0); excess = excess->next)
                    analyze_error_initializer(ctx, ((AST_InitializerItem *)excess->data)->initializer);
                return;
            }
        }
    }
    analyze_initializer_items(ctx, type, cursor, 1, tree);
}
static void analyze_static_assert_decl(Semantic *ctx, AST_StaticAssertDecl *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    ((void)(node->expr != ((void *)0)));
    ((void)(node->expr->token != ((void *)0)));
    ((void)(node->message != ((void *)0)));
    ((void)(node->message->type == TOKEN_STRING));
    IR_Expression *expr = analyze_conditional_expression(ctx, node->expr);
    if (expr == ((void *)0))
        return;
    intmax_t value = 0;
    if (!eval_const_int(expr, &value))
        report_error(ctx, (node->expr->token), ("This expression is not a constant expression"), 0);
    else if (value == 0)
        static_assert_report(ctx, node->token, node->message->literal.str);
}
static IR_Decl *analyze_init_decl(Semantic *ctx, AST_InitDecl *node, DeclSpecInfo *info) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    ((void)(node->declarator != ((void *)0)));
    IR_Type *type = ((void *)0);
    Token *id = analyze_declarator(ctx, node->declarator, info->type, &type);
    ((void)(id != ((void *)0)));
    if (type == ((void *)0))
        return ((void *)0);
    IR_SymbolKind kind = SYMBOL_VAR;
    if (info->storage == KEYWORD_TYPEDEF)
        kind = SYMBOL_TYPEDEF;
    else if (type->type_kind == TYPE_FUNCTION)
        kind = SYMBOL_FUNC;
    if (kind == SYMBOL_FUNC)
        type->type.func_type->name = id->value;
    if (kind != SYMBOL_FUNC && (info->is_inline || info->is_noreturn))
        report_error(ctx, (id), ("Function specifier on a non-function declaration"), 1);
    if (info->align != 0) {
        if (kind == SYMBOL_TYPEDEF)
            report_error(ctx, (info->align_keyword), ("Alignment specifier is not allowed for typedef"), 0);
        else if (kind == SYMBOL_FUNC)
            report_error(ctx, (info->align_keyword), ("Alignment specifier is not allowed for function"), 0);
        else if (info->storage == KEYWORD_REGISTER)
            report_error(ctx, (info->align_keyword), ("Alignment specifier is not allowed for register object"), 0);
        else if (info->align < type->align)
            report_error(ctx, (info->align_keyword), ("Alignment specifier cannot reduce the alignment of the type"), 0);
    }
    if (info->is_thread_local) {
        if (kind == SYMBOL_FUNC)
            report_error(ctx, (id), ("Thread-local storage class is not allowed for function"), 0);
        else if (ctx->scope->kind != SCOPE_FILE && info->storage == ((void *)0))
            report_error(ctx, (id), ("Block-scope thread-local variable must be 'static' or 'extern'"), 0);
    }
    IR_Symbol *symbol = declare_name(ctx, id, type, kind, info->storage);
    if (symbol == ((void *)0))
        return ((void *)0);
    if (kind == SYMBOL_TYPEDEF) {
        if (node->initializer != ((void *)0))
            report_error(ctx, (node->token), ("typedef is initialized"), 0);
        return ((void *)0);
    }
    if (kind == SYMBOL_FUNC) {
        symbol->is_inline |= info->is_inline;
        symbol->is_noreturn |= info->is_noreturn;
    } else {
        symbol->is_thread_local |= info->is_thread_local;
        if (info->align > symbol->align)
            symbol->align = info->align;
    }
    if (kind == SYMBOL_VAR && !is_complete_type(symbol->type)) {
        _Bool is_allowed = 0;
        if (node->initializer != ((void *)0))
            is_allowed = symbol->type->type_kind == TYPE_ARRAY;
        else
            is_allowed = info->storage == KEYWORD_EXTERN || (ctx->scope->kind == SCOPE_FILE && symbol->type->type_kind != TYPE_VOID);
        if (!is_allowed) {
            report_error(ctx, (id), ("Variable has incomplete type"), 0);
            return ((void *)0);
        }
    }
    IR_Decl *decl = (IR_Decl *)alloc_memory(sizeof(IR_Decl), 1);
    *decl = (IR_Decl){.token = node->token, .symbol = symbol};
    if (kind == SYMBOL_FUNC) {
        if (node->initializer != ((void *)0))
            report_error(ctx, (node->token), ("Function is initialized like a variable"), 0);
        decl->is_func_proto = 1;
        decl->decl.func_proto = type->type.func_type;
    } else if (node->initializer != ((void *)0)) {
        if (symbol->is_defined) {
            report_error(ctx, (id), (string_splice("Redefinition of '%s'", id->value)), 0);
            return ((void *)0);
        }
        if (info->storage == KEYWORD_EXTERN && ctx->scope->kind != SCOPE_FILE)
            report_error(ctx, (id), ("Block-scope extern variable cannot have an initializer"), 0);
        InitNode *tree = create_init_tree(symbol->type);
        analyze_initializer(ctx, node->initializer, &symbol->type, tree);
        decl->decl.initializer = list_create(_Generic((IR_Initializer *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
        convert_init_tree(tree, 0, decl->decl.initializer);
        symbol->is_defined = 1;
        symbol->is_tentative = 0;
    }
    return decl;
}
List_IR_Decl *analyze_var_decl(Semantic *ctx, AST_VarDecl *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    if (!node->is_static_assert_decl) {
        ((void)(node->decl.general_decl.decl_specs != ((void *)0)));
        ((void)(node->decl.general_decl.init_decls != ((void *)0)));
    } else
        ((void)(node->decl.static_assert_decl != ((void *)0)));
    List_IR_Decl *result = list_create(_Generic((IR_Decl *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    if (node->is_static_assert_decl) {
        analyze_static_assert_decl(ctx, node->decl.static_assert_decl);
        return result;
    }
    DeclSpecInfo *info = analyze_decl_specs(ctx, node->decl.general_decl.decl_specs, ((node->decl.general_decl.init_decls) == ((void *)0) || (node->decl.general_decl.init_decls)->head == ((void *)0)));
    if (info == ((void *)0))
        return result;
    for (List *init_decl__l = (node->decl.general_decl.init_decls); init_decl__l != ((void *)0) && init_decl__l->head != ((void *)0); init_decl__l = ((void *)0))
        for (ListNode *init_decl__n = init_decl__l->head; init_decl__n != ((void *)0); init_decl__n = init_decl__n->next)
            for (AST_InitDecl *init_decl = (AST_InitDecl *)init_decl__n->data; init_decl != ((void *)0); init_decl = ((void *)0)) {
                IR_Decl *decl = analyze_init_decl(ctx, init_decl, info);
                if (decl != ((void *)0))
                    list_append((result), (void *)(decl), _Generic((decl), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
            }
    return result;
}
static IR_FuncDef *analyze_func_decl(Semantic *ctx, AST_FuncDecl *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    ((void)(node->decl_specs != ((void *)0)));
    ((void)(node->declarator != ((void *)0)));
    ((void)(node->body != ((void *)0)));
    DeclSpecInfo *info = analyze_decl_specs(ctx, node->decl_specs, 0);
    if (info == ((void *)0))
        return ((void *)0);
    if (info->storage == KEYWORD_TYPEDEF || info->storage == KEYWORD_REGISTER || info->storage == KEYWORD_AUTO) {
        report_error(ctx, (node->token), ("Invalid storage class for function"), 0);
        return ((void *)0);
    }
    if (info->is_thread_local)
        report_error(ctx, (node->token), ("Thread-local storage class is not allowed for function"), 0);
    if (info->align != 0)
        report_error(ctx, (info->align_keyword), ("Alignment specifier is not allowed for function"), 0);
    IR_Type *type = ((void *)0);
    Token *id = analyze_declarator(ctx, node->declarator, info->type, &type);
    ((void)(id != ((void *)0)));
    if (type == ((void *)0))
        return ((void *)0);
    if (type->type_kind != TYPE_FUNCTION || type == info->type) {
        report_error(ctx, (node->token), ("Function declarator must have function type"), 0);
        return ((void *)0);
    }
    IR_FuncProto *proto = type->type.func_type;
    proto->name = id->value;
    if (proto->return_type->type_kind != TYPE_VOID && !is_complete_type(proto->return_type)) {
        report_error(ctx, (node->token), ("Function has incomplete return type"), 0);
        return ((void *)0);
    }
    _Bool has_error = 0;
    for (List *param__l = (proto->params); param__l != ((void *)0) && param__l->head != ((void *)0); param__l = ((void *)0))
        for (ListNode *param__n = param__l->head; param__n != ((void *)0); param__n = param__n->next)
            for (IR_Param *param = (IR_Param *)param__n->data; param != ((void *)0); param = ((void *)0)) {
                if (!is_complete_type(param->type)) {
                    report_error(ctx, (param->token), ("Function has incomplete parameter type"), 0);
                    has_error = 1;
                }
                if (param->symbol == ((void *)0))
                    report_error(ctx, (param->token), ("Function has unnamed parameter"), 1);
            }
    if (has_error)
        return ((void *)0);
    IR_Symbol *symbol = declare_name(ctx, id, type, SYMBOL_FUNC, info->storage);
    if (symbol == ((void *)0))
        return ((void *)0);
    if (symbol->is_defined) {
        report_error(ctx, (node->token), ("Function is already defined"), 0);
        return ((void *)0);
    }
    symbol->is_defined = 1;
    symbol->is_inline |= info->is_inline;
    symbol->is_noreturn |= info->is_noreturn;
    IR_FuncDef *func = (IR_FuncDef *)alloc_memory(sizeof(IR_FuncDef), 1);
    *func = (IR_FuncDef){.token = node->token, .proto = proto, .locals = list_create(_Generic((IR_Symbol *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type)), .labels = list_create(_Generic((IR_Symbol *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type))};
    ctx->func = func;
    proto->scope->kind = SCOPE_BLOCK;
    func->body = analyze_compound_stmt(ctx, node->body, node->token, proto->scope);
    ctx->func = ((void *)0);
    for (List *label__l = (func->labels); label__l != ((void *)0) && label__l->head != ((void *)0); label__l = ((void *)0))
        for (ListNode *label__n = label__l->head; label__n != ((void *)0); label__n = label__n->next)
            for (IR_Symbol *label = (IR_Symbol *)label__n->data; label != ((void *)0); label = ((void *)0)) {
                if (!label->is_defined)
                    report_error(ctx, (label->token), ("Label is used but not defined"), 0);
            }
    return func;
}
static List_IR_ExternDecl *analyze_extern_decl(Semantic *ctx, AST_ExternDecl *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    if (node->is_func_decl)
        ((void)(node->decl.func_decl != ((void *)0)));
    else
        ((void)(node->decl.var_decl != ((void *)0)));
    List_IR_ExternDecl *result = list_create(_Generic((IR_ExternDecl *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    if (node->is_func_decl) {
        IR_FuncDef *func_def = analyze_func_decl(ctx, node->decl.func_decl);
        if (func_def == ((void *)0))
            return result;
        IR_ExternDecl *extern_decl = (IR_ExternDecl *)alloc_memory(sizeof(IR_ExternDecl), 1);
        *extern_decl = (IR_ExternDecl){.token = node->token, .decl.func_def = func_def, .is_func = 1, .is_func_def = 1};
        list_append((result), (void *)(extern_decl), _Generic((extern_decl), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
        return result;
    }
    for (List *decl__l = (analyze_var_decl(ctx, node->decl.var_decl)); decl__l != ((void *)0) && decl__l->head != ((void *)0); decl__l = ((void *)0))
        for (ListNode *decl__n = decl__l->head; decl__n != ((void *)0); decl__n = decl__n->next)
            for (IR_Decl *decl = (IR_Decl *)decl__n->data; decl != ((void *)0); decl = ((void *)0)) {
                IR_ExternDecl *extern_decl = (IR_ExternDecl *)alloc_memory(sizeof(IR_ExternDecl), 1);
                if (decl->is_func_proto)
                    *extern_decl = (IR_ExternDecl){.token = node->token, .decl.func_proto = decl->decl.func_proto, .is_func = 1};
                else
                    *extern_decl = (IR_ExternDecl){.token = node->token, .decl.var_decl = decl};
                list_append((result), (void *)(extern_decl), _Generic((extern_decl), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
            }
    return result;
}
IR_TU *semantic_analyze(AST_TU *ast) {
    ((void)(ast != ((void *)0)));
    ((void)(ast->token != ((void *)0)));
    ((void)(ast->filename != ((void *)0)));
    ((void)(ast->extern_decls != ((void *)0)));
    IR_TU *tu = (IR_TU *)alloc_memory(sizeof(IR_TU), 1);
    *tu = (IR_TU){.token = ast->token, .extern_decls = list_create(_Generic((IR_ExternDecl *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type)), .global_scope = create_scope(((void *)0), SCOPE_FILE), .static_vars = list_create(_Generic((IR_Symbol *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type)), .filename = ast->filename, .error_count = 0};
    Semantic *ctx = (Semantic *)alloc_memory(sizeof(Semantic), 1);
    *ctx = (Semantic){.tu = tu, .func = ((void *)0), .scope = tu->global_scope, .error_count = 0};
    for (List *extern_decl__l = (ast->extern_decls); extern_decl__l != ((void *)0) && extern_decl__l->head != ((void *)0); extern_decl__l = ((void *)0))
        for (ListNode *extern_decl__n = extern_decl__l->head; extern_decl__n != ((void *)0); extern_decl__n = extern_decl__n->next)
            for (AST_ExternDecl *extern_decl = (AST_ExternDecl *)extern_decl__n->data; extern_decl != ((void *)0); extern_decl = ((void *)0))
                for (List *decl__l = (analyze_extern_decl(ctx, extern_decl)); decl__l != ((void *)0) && decl__l->head != ((void *)0); decl__l = ((void *)0))
                    for (ListNode *decl__n = decl__l->head; decl__n != ((void *)0); decl__n = decl__n->next)
                        for (IR_ExternDecl *decl = (IR_ExternDecl *)decl__n->data; decl != ((void *)0); decl = ((void *)0))
                            list_append((tu->extern_decls), (void *)(decl), _Generic((decl), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    for (List *decl__l = (tu->extern_decls); decl__l != ((void *)0) && decl__l->head != ((void *)0); decl__l = ((void *)0))
        for (ListNode *decl__n = decl__l->head; decl__n != ((void *)0); decl__n = decl__n->next)
            for (IR_ExternDecl *decl = (IR_ExternDecl *)decl__n->data; decl != ((void *)0); decl = ((void *)0)) {
                if (decl->is_func)
                    continue;
                IR_Symbol *symbol = decl->decl.var_decl->symbol;
                if (!symbol->is_tentative || is_complete_type(symbol->type))
                    continue;
                if (symbol->type->type_kind == TYPE_ARRAY) {
                    report_error(ctx, (symbol->token), ("Array is assumed to have one element"), 1);
                    IR_Type *type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
                    *type = *symbol->type;
                    type->type.array.length = 1;
                    type->size = (((type->type.array.element_type)->type_kind == TYPE_STRUCT || (type->type.array.element_type)->type_kind == TYPE_UNION) ? (type->type.array.element_type)->type.struct_union_type->size : (type->type.array.element_type)->size);
                    symbol->type = type;
                } else {
                    report_error(ctx, (symbol->token), ("Variable has incomplete type"), 0);
                    symbol->is_tentative = 0;
                }
            }
    tu->error_count = ctx->error_count;
    return tu;
}
