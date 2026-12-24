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
_Bool is_unsigned_type(IR_Type *type) {
    if (type->type_kind == TYPE_U_CHAR)
        return 1;
    if (type->type_kind == TYPE_U_SHORT)
        return 1;
    if (type->type_kind == TYPE_U_INT)
        return 1;
    if (type->type_kind == TYPE_U_LONG)
        return 1;
    if (type->type_kind == TYPE_U_LONG_LONG)
        return 1;
    if (type->type_kind == TYPE_BOOL)
        return 1;
    if (type->type_kind == TYPE_CHAR && !((char)-1 < 0))
        return 1;
    return 0;
}
void report_error(Semantic *ctx, Token *token, char *msg, _Bool is_warning) {
    if (is_warning)
        fprintf(stderr, "[Semantic warning] at %s:%zu:%zu: %s\n", token->filename, token->line, token->column, msg);
    else {
        fprintf(stderr, "[Semantic error] at %s:%zu:%zu: %s\n", token->filename, token->line, token->column, msg);
        ctx->error_count++;
    }
}
IR_Scope *create_scope(IR_Scope *parent, IR_ScopeKind kind) {
    IR_Scope *scope = (IR_Scope *)alloc_memory(sizeof(IR_Scope), 1);
    *scope = (IR_Scope){.parent = parent, .kind = kind, .names = list_create(_Generic((IR_Symbol *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type)), .tags = list_create(_Generic((IR_Symbol *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type))};
    return scope;
}
IR_Symbol *create_symbol(Token *token, string name, IR_Type *type, IR_SymbolKind kind) {
    IR_Symbol *symbol = (IR_Symbol *)alloc_memory(sizeof(IR_Symbol), 1);
    *symbol = (IR_Symbol){.token = token, .name = name, .type = type, .kind = kind, .linkage = LINKAGE_NONE};
    return symbol;
}
IR_Symbol *find_symbol(IR_Scope *scope, string name, _Bool search_names, _Bool current_only) {
    ((void)(scope != ((void *)0)));
    ((void)(name != ((void *)0)));
    IR_Scope *s = scope;
    while (s != ((void *)0)) {
        for (List *symbol__l = ((search_names ? s->names : s->tags)); symbol__l != ((void *)0) && symbol__l->head != ((void *)0); symbol__l = ((void *)0))
            for (ListNode *symbol__n = symbol__l->head; symbol__n != ((void *)0); symbol__n = symbol__n->next)
                for (IR_Symbol *symbol = (IR_Symbol *)symbol__n->data; symbol != ((void *)0); symbol = ((void *)0)) {
                    if (symbol->name == name)
                        return symbol;
                }
        if (current_only)
            break;
        s = s->parent;
    }
    return ((void *)0);
}
IR_Symbol *declare_name(Semantic *ctx, Token *id, IR_Type *type, IR_SymbolKind kind, string storage) {
    if (id == ((void *)0)) {
        IR_Symbol *symbol = create_symbol(((void *)0), ((void *)0), type, kind);
        if (ctx->scope->kind == SCOPE_FILE) {
            symbol->is_static_storage = 1;
            list_append((ctx->tu->static_vars), (void *)(symbol), _Generic((symbol), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
        } else if (ctx->scope->kind == SCOPE_BLOCK)
            list_append((ctx->func->locals), (void *)(symbol), _Generic((symbol), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
        return symbol;
    }
    if (type->type_kind == TYPE_FUNCTION) {
        if (storage == KEYWORD_AUTO || storage == KEYWORD_REGISTER || (ctx->scope->kind != SCOPE_FILE && storage == KEYWORD_STATIC)) {
            report_error(ctx, (id), ("Invalid storage class for function declaration"), 0);
            return ((void *)0);
        }
    }
    if (ctx->scope->kind == SCOPE_FILE && (storage == KEYWORD_AUTO || storage == KEYWORD_REGISTER)) {
        report_error(ctx, (id), ("Invalid storage class for file-scope declaration"), 0);
        return ((void *)0);
    }
    IR_Symbol *symbol = find_symbol(ctx->scope, id->value, 1, 1);
    IR_Linkage linkage = LINKAGE_NONE;
    if (storage == KEYWORD_STATIC && ctx->scope->kind == SCOPE_FILE)
        linkage = LINKAGE_INTERNAL;
    else if (storage == KEYWORD_EXTERN || (storage == ((void *)0) && type->type_kind == TYPE_FUNCTION))
        linkage = symbol != ((void *)0) ? symbol->linkage : LINKAGE_EXTERNAL;
    else if ((kind == SYMBOL_VAR || kind == SYMBOL_FUNC) && storage == ((void *)0) && ctx->scope->kind == SCOPE_FILE)
        linkage = LINKAGE_EXTERNAL;
    if (symbol != ((void *)0)) {
        if (kind != symbol->kind)
            report_error(ctx, (id), (string_splice("Redeclaration of '%s' with different kind", id->value)), 0);
        else if (symbol->kind == SYMBOL_ENUM_CONST)
            report_error(ctx, (id), (string_splice("Redeclaration of enum constant '%s'", id->value)), 0);
        else if (symbol->kind == SYMBOL_TYPEDEF) {
            if (is_compatible_type(symbol->type, type))
                return symbol;
            report_error(ctx, (id), (string_splice("Redeclaration of '%s' with incompatible type", id->value)), 0);
        } else {
            if (symbol->linkage == LINKAGE_NONE || linkage == LINKAGE_NONE)
                report_error(ctx, (id), (string_splice("Redeclaration of '%s'", id->value)), 0);
            else if (symbol->linkage != linkage)
                report_error(ctx, (id), (string_splice("Redeclaration of '%s' with different linkage", id->value)), 0);
            else if (!is_compatible_type(symbol->type, type))
                report_error(ctx, (id), (string_splice("Redeclaration of '%s' with incompatible type", id->value)), 0);
            else {
                if (type->type_kind == TYPE_ARRAY && !is_complete_type(symbol->type) && is_complete_type(type))
                    symbol->type = type;
                if (kind == SYMBOL_VAR && !symbol->is_defined && ctx->scope->kind == SCOPE_FILE && storage != KEYWORD_EXTERN)
                    symbol->is_tentative = 1;
                return symbol;
            }
        }
        return ((void *)0);
    } else {
        symbol = create_symbol(id, id->value, type, kind);
        symbol->linkage = linkage;
        if (kind == SYMBOL_VAR) {
            symbol->is_register = (storage == KEYWORD_REGISTER);
            if (ctx->scope->kind == SCOPE_FILE) {
                symbol->is_static_storage = 1;
                symbol->is_tentative = (storage != KEYWORD_EXTERN);
            } else if (ctx->scope->kind == SCOPE_BLOCK) {
                if (storage == KEYWORD_EXTERN)
                    symbol->is_static_storage = 1;
                else if (storage == KEYWORD_STATIC) {
                    symbol->is_static_storage = 1;
                    list_append((ctx->tu->static_vars), (void *)(symbol), _Generic((symbol), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
                } else
                    list_append((ctx->func->locals), (void *)(symbol), _Generic((symbol), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
            }
        }
        list_append((ctx->scope->names), (void *)(symbol), _Generic((symbol), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
        return symbol;
    }
}
static _Bool eval_integer(IR_Expression *expr, Integer *out) {
    ((void)(expr != ((void *)0)));
    ((void)(out != ((void *)0)));
    Integer value;
    switch (expr->expr_type) {
    case EXPR_VAR:
        if (expr->expr.symbol->kind == SYMBOL_ENUM_CONST) {
            TVStatus status;
            value = intmax_to_integer(expr->expr.symbol->enum_value, sizeof(int) * 8, &status);
            if (status != TV_OK)
                return 0;
            break;
        } else
            return 0;
    case EXPR_CONSTANT_INT:
        value = expr->expr.int_value;
        break;
    case EXPR_PREFIX:
        if (expr->expr.prefix.op == SYMBOL_SUB || expr->expr.prefix.op == SYMBOL_BITWISE_NOT || expr->expr.prefix.op == SYMBOL_LOGICAL_NOT) {
            if (!eval_integer(expr->expr.prefix.expr, &value))
                return 0;
            TVStatus status = TV_OK;
            if (expr->expr.prefix.op == SYMBOL_SUB)
                value = integer_neg(value, &status);
            else if (expr->expr.prefix.op == SYMBOL_BITWISE_NOT)
                value = integer_not(value);
            else
                value = intmax_to_integer(integer_is_zero(value) ? 1 : 0, sizeof(int) * 8, ((void *)0));
            if (status != TV_OK)
                return 0;
            break;
        } else
            return 0;
    case EXPR_BINARY:
        {
            Integer left, right;
            if (!eval_integer(expr->expr.binary.left, &left))
                return 0;
            if (expr->expr.binary.op == SYMBOL_LOGICAL_AND && integer_is_zero(left)) {
                value = intmax_to_integer(0, sizeof(int) * 8, ((void *)0));
                break;
            }
            if (expr->expr.binary.op == SYMBOL_LOGICAL_OR && !integer_is_zero(left)) {
                value = intmax_to_integer(1, sizeof(int) * 8, ((void *)0));
                break;
            }
            if (!eval_integer(expr->expr.binary.right, &right))
                return 0;
            TVStatus status = TV_OK;
            if (expr->expr.binary.op == SYMBOL_ADD)
                value = integer_add(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_SUB)
                value = integer_sub(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_MUL)
                value = integer_mul(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_DIV)
                value = integer_div(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_MOD)
                value = integer_mod(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_L_SHIFT)
                value = integer_shl(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_R_SHIFT)
                value = integer_shr(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_LT || expr->expr.binary.op == SYMBOL_GT || expr->expr.binary.op == SYMBOL_LE || expr->expr.binary.op == SYMBOL_GE || expr->expr.binary.op == SYMBOL_EQ || expr->expr.binary.op == SYMBOL_NE) {
                TVCompare com = integer_cmp(left, right);
                if (com == TV_UNORDERED)
                    return 0;
                if (expr->expr.binary.op == SYMBOL_LT)
                    value = intmax_to_integer(com == TV_LESS ? 1 : 0, sizeof(int) * 8, ((void *)0));
                else if (expr->expr.binary.op == SYMBOL_GT)
                    value = intmax_to_integer(com == TV_GREATER ? 1 : 0, sizeof(int) * 8, ((void *)0));
                else if (expr->expr.binary.op == SYMBOL_LE)
                    value = intmax_to_integer(com != TV_GREATER ? 1 : 0, sizeof(int) * 8, ((void *)0));
                else if (expr->expr.binary.op == SYMBOL_GE)
                    value = intmax_to_integer(com != TV_LESS ? 1 : 0, sizeof(int) * 8, ((void *)0));
                else if (expr->expr.binary.op == SYMBOL_EQ)
                    value = intmax_to_integer(com == TV_EQUAL ? 1 : 0, sizeof(int) * 8, ((void *)0));
                else
                    value = intmax_to_integer(com != TV_EQUAL ? 1 : 0, sizeof(int) * 8, ((void *)0));
            } else if (expr->expr.binary.op == SYMBOL_BITWISE_AND)
                value = integer_and(left, right);
            else if (expr->expr.binary.op == SYMBOL_XOR)
                value = integer_xor(left, right);
            else if (expr->expr.binary.op == SYMBOL_BITWISE_OR)
                value = integer_or(left, right);
            else if (expr->expr.binary.op == SYMBOL_LOGICAL_AND)
                value = intmax_to_integer(integer_is_zero(left) || integer_is_zero(right) ? 0 : 1, sizeof(int) * 8, ((void *)0));
            else if (expr->expr.binary.op == SYMBOL_LOGICAL_OR)
                value = intmax_to_integer(integer_is_zero(left) && integer_is_zero(right) ? 0 : 1, sizeof(int) * 8, ((void *)0));
            else
                return 0;
            if (status != TV_OK)
                return 0;
            break;
        }
    case EXPR_CONDITIONAL:
        {
            Integer cond;
            if (!eval_integer(expr->expr.conditional.cond_expr, &cond))
                return 0;
            if (!eval_integer(integer_is_zero(cond) ? expr->expr.conditional.false_expr : expr->expr.conditional.true_expr, &value))
                return 0;
            break;
        }
    case EXPR_CAST:
        if (!is_integer_type(expr->type))
            return 0;
        if (!eval_integer(expr->expr.cast, &value))
            return 0;
        if (expr->type->type_kind == TYPE_BOOL)
            value = uintmax_to_integer(integer_is_zero(value) ? 0 : 1, sizeof(_Bool) * 8, ((void *)0));
        else
            value = integer_cast(value, (uint8_t)expr->type->size * 8, is_unsigned_type(expr->type));
        break;
    case EXPR_STRING:
    case EXPR_MEMBER:
    case EXPR_POSTFIX:
    case EXPR_CONSTANT_FLOAT:
    case EXPR_ASSIGN:
    case EXPR_COMMA:
    case EXPR_CALL:
    case EXPR_COMPOUND_LITERAL:
        return 0;
    default:
        ((void)(0));
    }
    *out = value;
    return 1;
}
_Bool eval_const_int(IR_Expression *expr, intmax_t *out) {
    ((void)(out != ((void *)0)));
    Integer value;
    if (!eval_integer(expr, &value))
        return 0;
    TVStatus status;
    *out = integer_to_intmax(value, &status);
    return status == TV_OK;
}
_Bool is_complete_type(IR_Type *type) {
    if (type->type_kind == TYPE_VOID)
        return 0;
    else if (type->type_kind == TYPE_STRUCT || type->type_kind == TYPE_UNION)
        return type->type.struct_union_type->members != ((void *)0);
    else if (type->type_kind == TYPE_ENUM)
        return type->type.enum_type->items != ((void *)0);
    else if (type->type_kind == TYPE_ARRAY)
        return type->type.array.length != 0;
    else
        return 1;
}
_Bool is_integer_type(IR_Type *type) {
    if (type->type_kind == TYPE_BOOL)
        return 1;
    if (type->type_kind == TYPE_CHAR)
        return 1;
    if (type->type_kind == TYPE_U_CHAR)
        return 1;
    if (type->type_kind == TYPE_S_CHAR)
        return 1;
    if (type->type_kind == TYPE_SHORT)
        return 1;
    if (type->type_kind == TYPE_U_SHORT)
        return 1;
    if (type->type_kind == TYPE_INT)
        return 1;
    if (type->type_kind == TYPE_U_INT)
        return 1;
    if (type->type_kind == TYPE_LONG)
        return 1;
    if (type->type_kind == TYPE_U_LONG)
        return 1;
    if (type->type_kind == TYPE_LONG_LONG)
        return 1;
    if (type->type_kind == TYPE_U_LONG_LONG)
        return 1;
    if (type->type_kind == TYPE_ENUM)
        return 1;
    return 0;
}
_Bool is_floating_type(IR_Type *type) {
    if (type->type_kind == TYPE_FLOAT)
        return 1;
    if (type->type_kind == TYPE_DOUBLE)
        return 1;
    if (type->type_kind == TYPE_LONG_DOUBLE)
        return 1;
    if (type->type_kind == TYPE_FLOAT_COMPLEX)
        return 1;
    if (type->type_kind == TYPE_DOUBLE_COMPLEX)
        return 1;
    if (type->type_kind == TYPE_LONG_DOUBLE_COMPLEX)
        return 1;
    if (type->type_kind == TYPE_FLOAT_IMAGINARY)
        return 1;
    if (type->type_kind == TYPE_DOUBLE_IMAGINARY)
        return 1;
    if (type->type_kind == TYPE_LONG_DOUBLE_IMAGINARY)
        return 1;
    return 0;
}
IR_Type *create_pointer_type(Token *token, IR_Type *base) {
    IR_Type *type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
    *type = (IR_Type){.token = token, .type.pointer_type = base, .type_kind = TYPE_POINTER, .size = sizeof(void *), .align = _Alignof(void *)};
    return type;
}
IR_Type *remove_qualifier(IR_Type *type) {
    if (!type->is_const && !type->is_volatile && !type->is_restrict && !type->is_atomic)
        return type;
    IR_Type *result = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
    *result = *type;
    result->is_const = 0;
    result->is_volatile = 0;
    result->is_restrict = 0;
    result->is_atomic = 0;
    return result;
}
_Bool is_compatible_type(IR_Type *a, IR_Type *b) {
    ((void)(a != ((void *)0) && b != ((void *)0)));
    if (a == b)
        return 1;
    if (a->is_atomic != b->is_atomic || a->is_const != b->is_const || a->is_volatile != b->is_volatile || a->is_restrict != b->is_restrict)
        return 0;
    if ((a->type_kind == TYPE_ENUM && b->type_kind == TYPE_INT) || (a->type_kind == TYPE_INT && b->type_kind == TYPE_ENUM))
        return 1;
    if (a->type_kind != b->type_kind)
        return 0;
    switch ((int)a->type_kind) {
    case TYPE_POINTER:
        return is_compatible_type(a->type.pointer_type, b->type.pointer_type);
    case TYPE_ARRAY:
        return (a->type.array.length == 0 || b->type.array.length == 0 || a->type.array.length == b->type.array.length) && is_compatible_type(a->type.array.element_type, b->type.array.element_type);
    case TYPE_STRUCT:
    case TYPE_UNION:
        return a->type.struct_union_type == b->type.struct_union_type;
    case TYPE_ENUM:
        return a->type.enum_type == b->type.enum_type;
    case TYPE_FUNCTION:
        {
            if (a->type.func_type->is_variadic != b->type.func_type->is_variadic)
                return 0;
            if (!is_compatible_type(a->type.func_type->return_type, b->type.func_type->return_type))
                return 0;
            ((void)(a->type.func_type->params != ((void *)0) && b->type.func_type->params != ((void *)0)));
            ListNode *param_a = a->type.func_type->params->head;
            ListNode *param_b = b->type.func_type->params->head;
            while (param_a != ((void *)0) && param_b != ((void *)0)) {
                IR_Param *pa = (IR_Param *)param_a->data;
                IR_Param *pb = (IR_Param *)param_b->data;
                if (!is_compatible_type(remove_qualifier(pa->type), remove_qualifier(pb->type)))
                    return 0;
                param_a = param_a->next;
                param_b = param_b->next;
            }
            if (param_a != ((void *)0) || param_b != ((void *)0))
                return 0;
            __attribute__((fallthrough));
        }
    default:
        return 1;
    }
}
IR_Expression *cast_to(Semantic *ctx, IR_Expression *expr, IR_Type *type) {
    ((void)(expr != ((void *)0)));
    ((void)(type != ((void *)0)));
    if (!((expr)->expr_type == EXPR_MEMBER && (expr)->expr.member.member->bitfield_size >= 0)) {
        if (expr->type == type)
            return expr;
        if ((is_integer_type(expr->type) || is_floating_type(expr->type)) && (is_integer_type(type) || is_floating_type(type)) && expr->type->type_kind == type->type_kind && type->type_kind != TYPE_ENUM)
            return expr;
    }
    if (is_integer_type(type) || type->type_kind == TYPE_FLOAT || type->type_kind == TYPE_DOUBLE || type->type_kind == TYPE_LONG_DOUBLE) {
        if (expr->expr_type == EXPR_CONSTANT_INT || expr->expr_type == EXPR_CONSTANT_FLOAT) {
            ((void)((is_integer_type(expr->type) || is_floating_type(expr->type))));
            uint8_t bits = type->type_kind == TYPE_LONG_DOUBLE ? 80 : (uint8_t)type->size * 8;
            if (type->type_kind == TYPE_BOOL) {
                _Bool is_zero = expr->expr_type == EXPR_CONSTANT_INT ? integer_is_zero(expr->expr.int_value) : float_is_zero(expr->expr.float_value);
                expr->expr_type = EXPR_CONSTANT_INT;
                expr->expr.int_value = uintmax_to_integer(is_zero ? 0 : 1, sizeof(_Bool) * 8, ((void *)0));
            } else if (is_integer_type(expr->type) && is_integer_type(type))
                expr->expr.int_value = integer_cast(expr->expr.int_value, bits, is_unsigned_type(type));
            else if (is_floating_type(expr->type) && is_floating_type(type))
                expr->expr.float_value = float_cast(expr->expr.float_value, bits);
            else if (is_integer_type(expr->type) && is_floating_type(type)) {
                expr->expr.float_value = integer_to_float(expr->expr.int_value, bits);
                expr->expr_type = EXPR_CONSTANT_FLOAT;
            } else if (is_floating_type(expr->type) && is_integer_type(type)) {
                TVStatus status;
                expr->expr.int_value = float_to_integer(expr->expr.float_value, bits, is_unsigned_type(type), &status);
                if (status == TV_FLOAT_OUT_OF_RANGE)
                    report_error(ctx, (expr->token), ("Floating-point value out of range for target integer type"), 1);
                expr->expr_type = EXPR_CONSTANT_INT;
            } else
                ((void)(0));
            expr->type = type;
            return expr;
        }
    }
    IR_Expression *cast_expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    cast_expr->token = expr->token;
    cast_expr->type = type;
    cast_expr->expr_type = EXPR_CAST;
    cast_expr->expr.cast = expr;
    return cast_expr;
}
IR_Expression *value_convert(Semantic *ctx, IR_Expression *expr) {
    ((void)(expr != ((void *)0)));
    if (expr->type->type_kind == TYPE_ARRAY)
        return cast_to(ctx, expr, create_pointer_type(expr->token, expr->type->type.array.element_type));
    if (expr->type->type_kind == TYPE_FUNCTION)
        return cast_to(ctx, expr, create_pointer_type(expr->token, expr->type));
    expr->type = remove_qualifier(expr->type);
    expr->is_lvalue = 0;
    return expr;
}
IR_Expression *convert_for_assignment(Semantic *ctx, IR_Expression *expr, IR_Type *target_type, Token *token) {
    ((void)(expr != ((void *)0)));
    ((void)(target_type != ((void *)0)));
    ((void)(token != ((void *)0)));
    expr = value_convert(ctx, expr);
    target_type = remove_qualifier(target_type);
    IR_Type *a = target_type, *b = expr->type;
    if ((is_integer_type(a) || is_floating_type(a)) && (is_integer_type(b) || is_floating_type(b)))
        ;
    else if (a->type_kind == TYPE_BOOL && b->type_kind == TYPE_POINTER)
        ;
    else if ((a->type_kind == TYPE_STRUCT || a->type_kind == TYPE_UNION) && is_compatible_type(a, b))
        return expr;
    else if (a->type_kind == TYPE_POINTER && is_null_pointer_constant(expr))
        ;
    else if (a->type_kind == TYPE_POINTER && b->type_kind == TYPE_POINTER) {
        IR_Type *a_base = a->type.pointer_type;
        IR_Type *b_base = b->type.pointer_type;
        if (a_base->type_kind != TYPE_VOID && b_base->type_kind != TYPE_VOID && !is_compatible_type(remove_qualifier(a_base), remove_qualifier(b_base)))
            report_error(ctx, (token), ("Incompatible pointer types in assignment"), 1);
        else if ((b_base->is_const && !a_base->is_const) || (b_base->is_volatile && !a_base->is_volatile) || (b_base->is_restrict && !a_base->is_restrict))
            report_error(ctx, (token), ("Assignment discards qualifiers from pointer target type"), 1);
    } else if ((a->type_kind == TYPE_POINTER && is_integer_type(b)) || (is_integer_type(a) && b->type_kind == TYPE_POINTER))
        report_error(ctx, (token), ("Pointer/integer type mismatch in assignment"), 1);
    else {
        if (b->type_kind == TYPE_VOID)
            report_error(ctx, (token), ("Void value not ignored"), 0);
        else
            report_error(ctx, (token), ("Incompatible types in assignment"), 0);
        return ((void *)0);
    }
    return cast_to(ctx, expr, target_type);
}
IR_Type *create_basic_type(Token *token, IR_TypeKind kind, uintmax_t size, uintmax_t align) {
    IR_Type *type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
    *type = (IR_Type){.token = token, .type_kind = kind, .size = size, .align = align};
    return type;
}
IR_Type *add_qualifier(IR_Type *type, _Bool is_const, _Bool is_volatile, _Bool is_restrict) {
    if (!is_const && !is_volatile && !is_restrict)
        return type;
    IR_Type *result = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
    *result = *type;
    if (type->type_kind != TYPE_ARRAY) {
        result->is_const |= is_const;
        result->is_volatile |= is_volatile;
        result->is_restrict |= is_restrict;
    } else
        result->type.array.element_type = add_qualifier(type->type.array.element_type, is_const, is_volatile, is_restrict);
    return result;
}
_Bool is_null_pointer_constant(IR_Expression *expr) {
    if (is_integer_type(expr->type)) {
        Integer value;
        return eval_integer(expr, &value) && integer_is_zero(value);
    }
    if (expr->expr_type == EXPR_CAST && expr->type->type_kind == TYPE_POINTER) {
        IR_Type *base = expr->type->type.pointer_type;
        if (base->type_kind == TYPE_VOID && !base->is_const && !base->is_volatile && !base->is_restrict && !base->is_atomic)
            return is_null_pointer_constant(expr->expr.cast);
    }
    return 0;
}
ListNode *find_member(List_IR_StructUnionDecl *members, string name) {
    ((void)(name != ((void *)0)));
    for (List *decl__l = (members); decl__l != ((void *)0) && decl__l->head != ((void *)0); decl__l = ((void *)0))
        for (ListNode *decl__n = decl__l->head; decl__n != ((void *)0); decl__n = decl__n->next)
            for (IR_StructUnionDecl *decl = (IR_StructUnionDecl *)decl__n->data; decl != ((void *)0); decl = ((void *)0)) {
                if (decl->name == name)
                    return decl__n;
                if (decl->name == ((void *)0) && (decl->type->type_kind == TYPE_STRUCT || decl->type->type_kind == TYPE_UNION)) {
                    ListNode *node = find_member(decl->type->type.struct_union_type->members, name);
                    if (node != ((void *)0))
                        return decl__n;
                }
            }
    return ((void *)0);
}
IR_StructUnionDecl *find_duplicate_member(List_IR_StructUnionDecl *outer, List_IR_StructUnionDecl *inner) {
    for (List *decl__l = (inner); decl__l != ((void *)0) && decl__l->head != ((void *)0); decl__l = ((void *)0))
        for (ListNode *decl__n = decl__l->head; decl__n != ((void *)0); decl__n = decl__n->next)
            for (IR_StructUnionDecl *decl = (IR_StructUnionDecl *)decl__n->data; decl != ((void *)0); decl = ((void *)0)) {
                if (decl->name != ((void *)0)) {
                    if (find_member(outer, decl->name) != ((void *)0))
                        return decl;
                } else if (decl->type->type_kind == TYPE_STRUCT || decl->type->type_kind == TYPE_UNION) {
                    IR_StructUnionDecl *dup = find_duplicate_member(outer, decl->type->type.struct_union_type->members);
                    if (dup != ((void *)0))
                        return dup;
                }
            }
    return ((void *)0);
}
void convert_init_tree(InitNode *tree, _Bool has_base, List_IR_Initializer *result) {
    ((void)(tree != ((void *)0)));
    ((void)(result != ((void *)0)));
    if (tree->expr != ((void *)0) || (tree->is_set && has_base)) {
        IR_Initializer *init = (IR_Initializer *)alloc_memory(sizeof(IR_Initializer), 1);
        *init = (IR_Initializer){.token = tree->token, .offset = tree->offset, .size = (((tree->type)->type_kind == TYPE_STRUCT || (tree->type)->type_kind == TYPE_UNION) ? (tree->type)->type.struct_union_type->size : (tree->type)->size), .expr = tree->expr, .bitfield_size = 0, .bit_offset = 0};
        if (tree->member != ((void *)0)) {
            init->bitfield_size = tree->member->bitfield_size;
            init->bit_offset = tree->member->bit_offset;
        }
        list_append((result), (void *)(init), _Generic((init), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
        has_base = tree->expr != ((void *)0);
    }
    for (InitNode *child = tree->head; child != ((void *)0); child = child->next)
        convert_init_tree(child, has_base, result);
}
uintmax_t get_type_size(IR_Type *type) {
    switch (type->type_kind) {
    case TYPE_VOID:
        return 0;
    case TYPE_CHAR:
        return sizeof(char);
    case TYPE_S_CHAR:
        return sizeof(signed char);
    case TYPE_U_CHAR:
        return sizeof(unsigned char);
    case TYPE_SHORT:
        return sizeof(short);
    case TYPE_U_SHORT:
        return sizeof(unsigned short);
    case TYPE_INT:
        return sizeof(int);
    case TYPE_U_INT:
        return sizeof(unsigned int);
    case TYPE_LONG:
        return sizeof(long);
    case TYPE_U_LONG:
        return sizeof(unsigned long);
    case TYPE_LONG_LONG:
        return sizeof(long long);
    case TYPE_U_LONG_LONG:
        return sizeof(unsigned long long);
    case TYPE_FLOAT:
        return sizeof(float);
    case TYPE_DOUBLE:
        return sizeof(double);
    case TYPE_LONG_DOUBLE:
        return sizeof(long double);
    case TYPE_BOOL:
        return sizeof(_Bool);
    case TYPE_FLOAT_COMPLEX:
        return sizeof(float _Complex);
    case TYPE_DOUBLE_COMPLEX:
        return sizeof(double _Complex);
    case TYPE_LONG_DOUBLE_COMPLEX:
        return sizeof(long double _Complex);
    case TYPE_FLOAT_IMAGINARY:
        return sizeof(float);
    case TYPE_DOUBLE_IMAGINARY:
        return sizeof(double);
    case TYPE_LONG_DOUBLE_IMAGINARY:
        return sizeof(long double);
    case TYPE_POINTER:
        return sizeof(void *);
    case TYPE_ARRAY:
        return get_type_size(type->type.array.element_type) * type->type.array.length;
    case TYPE_FUNCTION:
        return 0;
    case TYPE_STRUCT:
        return type->type.struct_union_type->size;
    case TYPE_UNION:
        return type->type.struct_union_type->size;
    case TYPE_ENUM:
        return sizeof(int);
    default:
        ((void)(0));
    }
}
uintmax_t get_type_align(IR_Type *type) {
    switch (type->type_kind) {
    case TYPE_VOID:
        return 0;
    case TYPE_CHAR:
        return _Alignof(char);
    case TYPE_S_CHAR:
        return _Alignof(signed char);
    case TYPE_U_CHAR:
        return _Alignof(unsigned char);
    case TYPE_SHORT:
        return _Alignof(short);
    case TYPE_U_SHORT:
        return _Alignof(unsigned short);
    case TYPE_INT:
        return _Alignof(int);
    case TYPE_U_INT:
        return _Alignof(unsigned int);
    case TYPE_LONG:
        return _Alignof(long);
    case TYPE_U_LONG:
        return _Alignof(unsigned long);
    case TYPE_LONG_LONG:
        return _Alignof(long long);
    case TYPE_U_LONG_LONG:
        return _Alignof(unsigned long long);
    case TYPE_FLOAT:
        return _Alignof(float);
    case TYPE_DOUBLE:
        return _Alignof(double);
    case TYPE_LONG_DOUBLE:
        return _Alignof(long double);
    case TYPE_BOOL:
        return _Alignof(_Bool);
    case TYPE_FLOAT_COMPLEX:
        return _Alignof(float _Complex);
    case TYPE_DOUBLE_COMPLEX:
        return _Alignof(double _Complex);
    case TYPE_LONG_DOUBLE_COMPLEX:
        return _Alignof(long double _Complex);
    case TYPE_FLOAT_IMAGINARY:
        return _Alignof(float);
    case TYPE_DOUBLE_IMAGINARY:
        return _Alignof(double);
    case TYPE_LONG_DOUBLE_IMAGINARY:
        return _Alignof(long double);
    case TYPE_POINTER:
        return _Alignof(void *);
    case TYPE_ARRAY:
        return get_type_align(type->type.array.element_type);
    case TYPE_FUNCTION:
        return 0;
    case TYPE_STRUCT:
        return type->type.struct_union_type->align;
    case TYPE_UNION:
        return type->type.struct_union_type->align;
    case TYPE_ENUM:
        return _Alignof(int);
    default:
        ((void)(0));
    }
}
InitNode *create_init_tree(IR_Type *type) {
    InitNode *node = (InitNode *)alloc_memory(sizeof(InitNode), 1);
    *node = (InitNode){.token = ((void *)0), .type = type, .offset = 0, .expr = ((void *)0), .member = ((void *)0), .index = 0, .is_set = 0, .head = ((void *)0), .tail = ((void *)0), .next = ((void *)0)};
    return node;
}
