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
static IR_Type *integer_promote(IR_Type *type) {
    if (is_integer_type(type)) {
        if (type->type_kind == TYPE_BOOL || ((type)->type_kind == TYPE_CHAR || (type)->type_kind == TYPE_S_CHAR || (type)->type_kind == TYPE_U_CHAR) || type->type_kind == TYPE_SHORT || type->type_kind == TYPE_U_SHORT || type->type_kind == TYPE_ENUM)
            type = create_basic_type(type->token, is_unsigned_type(type) && type->size == sizeof(int) ? TYPE_U_INT : TYPE_INT, sizeof(int), _Alignof(int));
    } else if (!is_floating_type(type))
        ((void)(0));
    return type;
}
static IR_Type *usual_arith_convert(IR_Type *a, IR_Type *b) {
    ((void)(a != ((void *)0) && b != ((void *)0)));
    ((void)((is_integer_type(a) || is_floating_type(a)) && (is_integer_type(b) || is_floating_type(b))));
    ((void)(!((a->type_kind) == TYPE_FLOAT_IMAGINARY || (a->type_kind) == TYPE_DOUBLE_IMAGINARY || (a->type_kind) == TYPE_LONG_DOUBLE_IMAGINARY) && !((b->type_kind) == TYPE_FLOAT_IMAGINARY || (b->type_kind) == TYPE_DOUBLE_IMAGINARY || (b->type_kind) == TYPE_LONG_DOUBLE_IMAGINARY)));
    if (is_floating_type(a) || is_floating_type(b)) {
        _Bool has_complex = ((a->type_kind) == TYPE_FLOAT_COMPLEX || (a->type_kind) == TYPE_DOUBLE_COMPLEX || (a->type_kind) == TYPE_LONG_DOUBLE_COMPLEX) || ((b->type_kind) == TYPE_FLOAT_COMPLEX || (b->type_kind) == TYPE_DOUBLE_COMPLEX || (b->type_kind) == TYPE_LONG_DOUBLE_COMPLEX);
        if ((!is_floating_type(a) ? 0 : ((a->type_kind) == TYPE_FLOAT || (a->type_kind) == TYPE_FLOAT_COMPLEX ? 1 : ((a->type_kind) == TYPE_DOUBLE || (a->type_kind) == TYPE_DOUBLE_COMPLEX ? 2 : 3))) == 3 || (!is_floating_type(b) ? 0 : ((b->type_kind) == TYPE_FLOAT || (b->type_kind) == TYPE_FLOAT_COMPLEX ? 1 : ((b->type_kind) == TYPE_DOUBLE || (b->type_kind) == TYPE_DOUBLE_COMPLEX ? 2 : 3))) == 3) {
            if (has_complex)
                return create_basic_type(((void *)0), TYPE_LONG_DOUBLE_COMPLEX, sizeof(long double _Complex), _Alignof(long double _Complex));
            return create_basic_type(((void *)0), TYPE_LONG_DOUBLE, sizeof(long double), _Alignof(long double));
        } else if ((!is_floating_type(a) ? 0 : ((a->type_kind) == TYPE_FLOAT || (a->type_kind) == TYPE_FLOAT_COMPLEX ? 1 : ((a->type_kind) == TYPE_DOUBLE || (a->type_kind) == TYPE_DOUBLE_COMPLEX ? 2 : 3))) == 2 || (!is_floating_type(b) ? 0 : ((b->type_kind) == TYPE_FLOAT || (b->type_kind) == TYPE_FLOAT_COMPLEX ? 1 : ((b->type_kind) == TYPE_DOUBLE || (b->type_kind) == TYPE_DOUBLE_COMPLEX ? 2 : 3))) == 2) {
            if (has_complex)
                return create_basic_type(((void *)0), TYPE_DOUBLE_COMPLEX, sizeof(double _Complex), _Alignof(double _Complex));
            return create_basic_type(((void *)0), TYPE_DOUBLE, sizeof(double), _Alignof(double));
        } else {
            if (has_complex)
                return create_basic_type(((void *)0), TYPE_FLOAT_COMPLEX, sizeof(float _Complex), _Alignof(float _Complex));
            return create_basic_type(((void *)0), TYPE_FLOAT, sizeof(float), _Alignof(float));
        }
    }
    a = integer_promote(a);
    b = integer_promote(b);
    if (((a->type_kind) == TYPE_INT || (a->type_kind) == TYPE_U_INT ? 1 : ((a->type_kind) == TYPE_LONG || (a->type_kind) == TYPE_U_LONG ? 2 : 3)) < ((b->type_kind) == TYPE_INT || (b->type_kind) == TYPE_U_INT ? 1 : ((b->type_kind) == TYPE_LONG || (b->type_kind) == TYPE_U_LONG ? 2 : 3))) {
        IR_Type *tmp = a;
        a = b;
        b = tmp;
    }
    if (!is_unsigned_type(a) && is_unsigned_type(b) && a->size == b->size) {
        if (a->type_kind == TYPE_INT)
            return create_basic_type(((void *)0), TYPE_U_INT, sizeof(unsigned int), _Alignof(unsigned int));
        if (a->type_kind == TYPE_LONG)
            return create_basic_type(((void *)0), TYPE_U_LONG, sizeof(unsigned long), _Alignof(unsigned long));
        if (a->type_kind == TYPE_LONG_LONG)
            return create_basic_type(((void *)0), TYPE_U_LONG_LONG, sizeof(unsigned long long), _Alignof(unsigned long long));
    }
    return a;
}
static IR_Type *create_size_type(Token *token, _Bool is_signed) {
    if (is_signed) {
        if (sizeof(ptrdiff_t) == sizeof(long))
            return create_basic_type(token, TYPE_LONG, sizeof(long), _Alignof(long));
        ((void)(sizeof(ptrdiff_t) == sizeof(long long)));
        return create_basic_type(token, TYPE_LONG_LONG, sizeof(long long), _Alignof(long long));
    }
    if (sizeof(size_t) == sizeof(unsigned long))
        return create_basic_type(token, TYPE_U_LONG, sizeof(unsigned long), _Alignof(unsigned long));
    ((void)(sizeof(size_t) == sizeof(unsigned long long)));
    return create_basic_type(token, TYPE_U_LONG_LONG, sizeof(unsigned long long), _Alignof(unsigned long long));
}
static _Bool has_const_member(IR_Type *type) {
    while (type->type_kind == TYPE_ARRAY)
        type = type->type.array.element_type;
    if (type->type_kind != TYPE_STRUCT && type->type_kind != TYPE_UNION)
        return 0;
    for (List *member__l = (type->type.struct_union_type->members); member__l != ((void *)0) && member__l->head != ((void *)0); member__l = ((void *)0))
        for (ListNode *member__n = member__l->head; member__n != ((void *)0); member__n = member__n->next)
            for (IR_StructUnionDecl *member = (IR_StructUnionDecl *)member__n->data; member != ((void *)0); member = ((void *)0)) {
                type = member->type;
                while (type->type_kind == TYPE_ARRAY)
                    type = type->type.array.element_type;
                if (type->is_const || has_const_member(type))
                    return 1;
            }
    return 0;
}
static _Bool check_pointer_arith(Semantic *ctx, IR_Type *ptr_type, Token *token) {
    IR_Type *base = ptr_type->type.pointer_type;
    if (base->type_kind != TYPE_VOID && !is_complete_type(base)) {
        report_error(ctx, (token), ("Arithmetic on pointer to an incomplete type"), 0);
        return 0;
    }
    return 1;
}
static _Bool check_modifiable_lvalue(Semantic *ctx, IR_Expression *expr, Token *token) {
    if (!expr->is_lvalue) {
        report_error(ctx, (token), ("Expression is not assignable"), 0);
        return 0;
    }
    if (expr->type->type_kind == TYPE_ARRAY) {
        report_error(ctx, (token), ("Array type is not assignable"), 0);
        return 0;
    }
    if (!is_complete_type(expr->type)) {
        report_error(ctx, (token), ("Incomplete type is not assignable"), 0);
        return 0;
    }
    if (expr->type->is_const || has_const_member(expr->type)) {
        report_error(ctx, (token), ("Cannot assign to const-qualified object"), 0);
        return 0;
    }
    return 1;
}
static _Bool get_size_align(Semantic *ctx, IR_Type *type, _Bool is_sizeof, Token *token, uintmax_t *out) {
    if (type->type_kind == TYPE_VOID || type->type_kind == TYPE_FUNCTION) {
        report_error(ctx, (token), ("Invalid application of sizeof or _Alignof to a void or function type"), 1);
        *out = 1;
        return 1;
    }
    if (!is_complete_type(type)) {
        report_error(ctx, (token), ("Invalid application of sizeof or _Alignof to an incomplete type"), 0);
        return 0;
    }
    if (is_sizeof)
        *out = get_type_size(type);
    else
        *out = get_type_align(type);
    return 1;
}
static void check_const_right(Semantic *ctx, _Bool is_shift, IR_Type *left_type, IR_Expression *right, Token *token) {
    intmax_t value;
    if (!is_integer_type(right->type) || !eval_const_int(right, &value))
        return;
    if (is_shift) {
        if (value < 0)
            report_error(ctx, (token), ("Shift count is negative"), 1);
        else if ((uintmax_t)value >= get_type_size(left_type) * 8)
            report_error(ctx, (token), ("Shift count >= width of type"), 1);
    } else if (value == 0)
        report_error(ctx, (token), ("Division by zero"), 1);
}
static IR_Type *get_type_by_integer_literal(Integer *literal, Token *token) {
    switch (literal->source_type) {
    case SOURCE_TYPE_INT:
        return create_basic_type(token, TYPE_INT, sizeof(int), _Alignof(int));
    case SOURCE_TYPE_UNSIGNED_INT:
        return create_basic_type(token, TYPE_U_INT, sizeof(unsigned int), _Alignof(unsigned int));
    case SOURCE_TYPE_LONG:
        return create_basic_type(token, TYPE_LONG, sizeof(long), _Alignof(long));
    case SOURCE_TYPE_UNSIGNED_LONG:
        return create_basic_type(token, TYPE_U_LONG, sizeof(unsigned long), _Alignof(unsigned long));
    case SOURCE_TYPE_LONG_LONG:
        return create_basic_type(token, TYPE_LONG_LONG, sizeof(long long), _Alignof(long long));
    case SOURCE_TYPE_UNSIGNED_LONG_LONG:
        return create_basic_type(token, TYPE_U_LONG_LONG, sizeof(unsigned long long), _Alignof(unsigned long long));
    case SOURCE_TYPE_CHAR:
    case SOURCE_TYPE_SIGNED_CHAR:
    case SOURCE_TYPE_UNSIGNED_CHAR:
    case SOURCE_TYPE_SHORT:
    case SOURCE_TYPE_UNSIGNED_SHORT:
    default:
        ((void)(0));
        return ((void *)0);
    }
}
static IR_Symbol *get_label(Semantic *ctx, Token *id) {
    ((void)(ctx->func != ((void *)0)));
    for (List *label__l = (ctx->func->labels); label__l != ((void *)0) && label__l->head != ((void *)0); label__l = ((void *)0))
        for (ListNode *label__n = label__l->head; label__n != ((void *)0); label__n = label__n->next)
            for (IR_Symbol *label = (IR_Symbol *)label__n->data; label != ((void *)0); label = ((void *)0)) {
                if (label->name == id->value)
                    return label;
            }
    IR_Symbol *symbol = create_symbol(id, id->value, ((void *)0), SYMBOL_LABEL);
    list_append((ctx->func->labels), (void *)(symbol), _Generic((symbol), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    return symbol;
}
static IR_Expression *analyze_expression(Semantic *ctx, List_AST_AssignmentExpression *exprs);
static IR_Expression *analyze_primary_expression(Semantic *ctx, AST_PrimaryExpression *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    IR_Expression *expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    expr->token = node->token;
    expr->is_lvalue = 0;
    switch (node->primary_type) {
    case PRIMARY_IDENTIFIER:
        expr->expr.symbol = find_symbol(ctx->scope, node->primary.identifier->value, 1, 0);
        if (expr->expr.symbol == ((void *)0)) {
            if (ctx->func != ((void *)0) && strcmp(node->primary.identifier->value, "__func__") == 0) {
                uintmax_t len = strlen(ctx->func->proto->name) + 1;
                IR_Type *char_type = create_basic_type(node->token, TYPE_CHAR, sizeof(char), _Alignof(char));
                char_type->is_const = 1;
                expr->expr_type = EXPR_STRING;
                expr->expr.string_literal = (StringLiteral){.data = ctx->func->proto->name, .length = len - 1};
                expr->type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
                *expr->type = (IR_Type){.token = node->token, .type.array = { .element_type = char_type, .length = len }, .type_kind = TYPE_ARRAY, .size = len * sizeof(char), .align = _Alignof(char)};
                expr->is_lvalue = 1;
                return expr;
            }
            report_error(ctx, (node->token), (string_splice("Undeclared identifier '%s'", node->primary.identifier->value)), 0);
            return ((void *)0);
        }
        switch (expr->expr.symbol->kind) {
        case SYMBOL_VAR:
            expr->expr_type = EXPR_VAR;
            expr->is_lvalue = 1;
            expr->type = expr->expr.symbol->type;
            break;
        case SYMBOL_FUNC:
            expr->expr_type = EXPR_VAR;
            expr->type = expr->expr.symbol->type;
            break;
        case SYMBOL_ENUM_CONST:
            expr->expr_type = EXPR_CONSTANT_INT;
            expr->expr.int_value = intmax_to_integer(expr->expr.symbol->enum_value, sizeof(int) * 8, ((void *)0));
            expr->type = get_type_by_integer_literal(&expr->expr.int_value, node->token);
            break;
        case SYMBOL_TYPEDEF:
        case SYMBOL_TAG:
        case SYMBOL_LABEL:
        default:
            ((void)(0));
        }
        break;
    case PRIMARY_INTEGER_CONSTANT:
        expr->expr_type = EXPR_CONSTANT_INT;
        expr->expr.int_value = node->primary.integer_constant->literal.integer;
        expr->type = get_type_by_integer_literal(&expr->expr.int_value, node->token);
        break;
    case PRIMARY_CHARACTER_CONSTANT:
        expr->expr_type = EXPR_CONSTANT_INT;
        expr->expr.int_value = node->primary.character_constant->literal.integer;
        expr->type = get_type_by_integer_literal(&expr->expr.int_value, node->token);
        break;
    case PRIMARY_FLOATING_CONSTANT:
        expr->expr_type = EXPR_CONSTANT_FLOAT;
        expr->expr.float_value = node->primary.floating_constant->literal.floating;
        switch (expr->expr.float_value.source_type) {
        case SOURCE_TYPE_FLOAT:
            expr->type = create_basic_type(node->token, TYPE_FLOAT, sizeof(float), _Alignof(float));
            break;
        case SOURCE_TYPE_DOUBLE:
            expr->type = create_basic_type(node->token, TYPE_DOUBLE, sizeof(double), _Alignof(double));
            break;
        case SOURCE_TYPE_LONG_DOUBLE:
            expr->type = create_basic_type(node->token, TYPE_LONG_DOUBLE, sizeof(long double), _Alignof(long double));
            break;
        default:
            ((void)(0));
        }
        break;
    case PRIMARY_STRING_LITERAL:
        {
            expr->expr_type = EXPR_STRING;
            expr->expr.string_literal = node->primary.string_literal->literal.str;
            expr->type = (IR_Type *)alloc_memory(sizeof(IR_Type), 1);
            uintmax_t length = node->primary.string_literal->literal.str.length + 1;
            *expr->type = (IR_Type){.token = node->token, .type.array = { .element_type = create_basic_type(node->token, TYPE_CHAR, sizeof(char), _Alignof(char)), .length = length }, .type_kind = TYPE_ARRAY, .size = length * sizeof(char), .align = _Alignof(char)};
            expr->is_lvalue = 1;
            break;
        }
    case PRIMARY_EXPRESSION:
        return analyze_expression(ctx, node->primary.expr);
    case PRIMARY_GENERIC_SELECTION:
        {
            IR_Expression *exp = analyze_assignment_expression(ctx, node->primary.generic_selection.expr);
            if (exp == ((void *)0))
                return ((void *)0);
            IR_Type *target_type = value_convert(ctx, exp)->type;
            IR_Expression *default_expr = ((void *)0);
            IR_Expression *result = ((void *)0);
            _Bool has_error = 0, has_default = 0;
            List_IR_Type *generic_types = list_create(_Generic((IR_Type *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
            for (List *assoc__l = (node->primary.generic_selection.generic_assoc_list); assoc__l != ((void *)0) && assoc__l->head != ((void *)0); assoc__l = ((void *)0))
                for (ListNode *assoc__n = assoc__l->head; assoc__n != ((void *)0); assoc__n = assoc__n->next)
                    for (AST_GenericAssociation *assoc = (AST_GenericAssociation *)assoc__n->data; assoc != ((void *)0); assoc = ((void *)0)) {
                        IR_Expression *assoc_expr = analyze_assignment_expression(ctx, assoc->assignment_expr);
                        if (assoc_expr == ((void *)0))
                            has_error = 1;
                        if (assoc->type_name != ((void *)0)) {
                            IR_Type *assoc_type = analyze_type_name(ctx, assoc->type_name);
                            if (assoc_type == ((void *)0))
                                has_error = 1;
                            else if (!is_complete_type(assoc_type)) {
                                report_error(ctx, (assoc->token), ("Generic association has incomplete type"), 0);
                                has_error = 1;
                            } else if (assoc_type->type_kind == TYPE_FUNCTION) {
                                report_error(ctx, (assoc->token), ("Generic association has function type"), 0);
                                has_error = 1;
                            } else {
                                for (List *t__l = (generic_types); t__l != ((void *)0) && t__l->head != ((void *)0); t__l = ((void *)0))
                                    for (ListNode *t__n = t__l->head; t__n != ((void *)0); t__n = t__n->next)
                                        for (IR_Type *t = (IR_Type *)t__n->data; t != ((void *)0); t = ((void *)0)) {
                                            if (is_compatible_type(t, assoc_type)) {
                                                report_error(ctx, (assoc->token), ("Duplicate generic association type"), 0);
                                                has_error = 1;
                                                goto break_foreach_in_analyze_primary_expression;
                                            }
                                        }
                                list_append((generic_types), (void *)(assoc_type), _Generic((assoc_type), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
                                if (is_compatible_type(target_type, assoc_type))
                                    result = assoc_expr;
                            break_foreach_in_analyze_primary_expression:
                                ;
                            }
                        } else {
                            if (has_default) {
                                report_error(ctx, (assoc->token), ("Duplicate default association in generic selection"), 0);
                                has_error = 1;
                            }
                            default_expr = assoc_expr;
                            has_default = 1;
                        }
                    }
            if (has_error)
                return ((void *)0);
            else if (result != ((void *)0))
                return result;
            else if (default_expr != ((void *)0))
                return default_expr;
            report_error(ctx, (node->token), ("No matching generic association and no default association"), 0);
            return ((void *)0);
        }
    default:
        ((void)(0));
    }
    return expr;
}
static IR_Expression *analyze_postfix_compound_literal(Semantic *ctx, Token *token, AST_TypeName *type_name, List_AST_InitializerItem *initializer_list) {
    IR_Expression *expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    expr->token = token;
    IR_Type *type = analyze_type_name(ctx, type_name);
    if (type == ((void *)0))
        return ((void *)0);
    if (type->type_kind == TYPE_FUNCTION) {
        report_error(ctx, (token), ("Compound literal has function type"), 0);
        return ((void *)0);
    }
    if (type->type_kind != TYPE_ARRAY && !is_complete_type(type)) {
        report_error(ctx, (token), ("Compound literal has incomplete type"), 0);
        return ((void *)0);
    }
    expr->expr_type = EXPR_COMPOUND_LITERAL;
    AST_Initializer init_node = { .token = token, .init.inits = initializer_list, .is_assignment_expr = 0 };
    InitNode *tree = create_init_tree(type);
    analyze_initializer(ctx, &init_node, &type, tree);
    expr->expr.compound_literal.init_list = list_create(_Generic((IR_Initializer *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    convert_init_tree(tree, 0, expr->expr.compound_literal.init_list);
    expr->expr.compound_literal.memory = declare_name(ctx, ((void *)0), type, SYMBOL_VAR, ((void *)0));
    if (expr->expr.compound_literal.memory == ((void *)0))
        return ((void *)0);
    expr->expr.compound_literal.memory->token = token;
    expr->expr.compound_literal.type_name = expr->type = type;
    expr->is_lvalue = 1;
    return expr;
}
static IR_Expression *analyze_postfix_expression(Semantic *ctx, AST_PostfixExpression *node);
static IR_Expression *analyze_postfix_array_access(Semantic *ctx, Token *token, AST_PostfixExpression *postfix_expr, List_AST_AssignmentExpression *index_expr) {
    IR_Expression *expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    expr->token = token;
    IR_Expression *array = analyze_postfix_expression(ctx, postfix_expr);
    if (array == ((void *)0))
        return ((void *)0);
    IR_Expression *index = analyze_expression(ctx, index_expr);
    if (index == ((void *)0))
        return ((void *)0);
    if (is_integer_type(array->type) && (index->type->type_kind == TYPE_ARRAY || index->type->type_kind == TYPE_POINTER)) {
        IR_Expression *tmp = array;
        array = index;
        index = tmp;
    }
    array = value_convert(ctx, array);
    IR_Type *type = array->type;
    if (type->type_kind != TYPE_POINTER) {
        report_error(ctx, (token), ("Array access requires array or pointer type"), 0);
        return ((void *)0);
    }
    if (!check_pointer_arith(ctx, type, token))
        return ((void *)0);
    IR_Type *element_type = type->type.pointer_type;
    if (element_type->type_kind == TYPE_FUNCTION) {
        report_error(ctx, (token), ("Subscript of pointer to function"), 0);
        return ((void *)0);
    }
    if (element_type->type_kind == TYPE_VOID)
        report_error(ctx, (token), ("Dereferencing 'void *' pointer"), 1);
    index = value_convert(ctx, index);
    if (!is_integer_type(index->type)) {
        report_error(ctx, (token), ("Array index must be an integer type"), 0);
        return ((void *)0);
    }
    index = cast_to(ctx, index, create_size_type(token, 1));
    IR_Expression *ptr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    *ptr = (IR_Expression){.token = token, .expr_type = EXPR_BINARY, .expr.binary = { .left = array, .op = SYMBOL_ADD, .right = index }, .type = create_pointer_type(token, element_type), .is_lvalue = 0};
    expr->expr_type = EXPR_PREFIX;
    expr->expr.prefix.expr = ptr;
    expr->expr.prefix.op = SYMBOL_MUL;
    expr->type = element_type;
    expr->is_lvalue = 1;
    return expr;
}
static IR_Expression *analyze_postfix_func_call(Semantic *ctx, Token *token, AST_PostfixExpression *postfix_expr, List_AST_AssignmentExpression *args) {
    IR_Expression *expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    expr->token = token;
    expr->expr_type = EXPR_CALL;
    expr->expr.call.callee = analyze_postfix_expression(ctx, postfix_expr);
    if (expr->expr.call.callee == ((void *)0))
        return ((void *)0);
    IR_Type *type = expr->expr.call.callee->type;
    if (type->type_kind != TYPE_FUNCTION && (type->type_kind != TYPE_POINTER || type->type.pointer_type->type_kind != TYPE_FUNCTION)) {
        report_error(ctx, (token), ("Callee is not a function or pointer to function"), 0);
        return ((void *)0);
    }
    IR_FuncProto *proto = type->type_kind == TYPE_FUNCTION ? type->type.func_type : type->type.pointer_type->type.func_type;
    expr->expr.call.args = list_create(_Generic((IR_Expression *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    ListNode *arg_n = args->head;
    ListNode *param_n = proto->params->head;
    while (arg_n != ((void *)0) && param_n != ((void *)0)) {
        AST_AssignmentExpression *arg = arg_n->data;
        IR_Param *param = param_n->data;
        IR_Expression *arg_expr = analyze_assignment_expression(ctx, arg);
        if (arg_expr == ((void *)0))
            return ((void *)0);
        arg_expr = convert_for_assignment(ctx, value_convert(ctx, arg_expr), param->type, arg->token);
        if (arg_expr == ((void *)0))
            return ((void *)0);
        list_append((expr->expr.call.args), (void *)(arg_expr), _Generic((arg_expr), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
        arg_n = arg_n->next;
        param_n = param_n->next;
    }
    if (arg_n != ((void *)0)) {
        if (!proto->is_variadic) {
            report_error(ctx, (token), ("Too many arguments in function call"), 0);
            return ((void *)0);
        } else {
            for (; arg_n != ((void *)0); arg_n = arg_n->next) {
                IR_Expression *arg_expr = analyze_assignment_expression(ctx, arg_n->data);
                if (arg_expr == ((void *)0))
                    return ((void *)0);
                arg_expr = value_convert(ctx, arg_expr);
                if (arg_expr->type->type_kind == TYPE_VOID) {
                    report_error(ctx, (arg_expr->token), ("Void expression passed as argument"), 0);
                    return ((void *)0);
                }
                if (is_integer_type(arg_expr->type))
                    arg_expr = cast_to(ctx, arg_expr, integer_promote(arg_expr->type));
                else if (arg_expr->type->type_kind == TYPE_FLOAT)
                    arg_expr = cast_to(ctx, arg_expr, create_basic_type(arg_expr->token, TYPE_DOUBLE, sizeof(double), _Alignof(double)));
                list_append((expr->expr.call.args), (void *)(arg_expr), _Generic((arg_expr), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
            }
        }
    }
    if (param_n != ((void *)0)) {
        report_error(ctx, (token), ("Too few arguments in function call"), 0);
        return ((void *)0);
    }
    if (proto->return_type->type_kind != TYPE_VOID && !is_complete_type(proto->return_type)) {
        report_error(ctx, (token), ("Calling function with incomplete return type"), 0);
        return ((void *)0);
    }
    expr->type = remove_qualifier(proto->return_type);
    expr->is_lvalue = 0;
    return expr;
}
static IR_Expression *analyze_postfix_crem(Semantic *ctx, Token *token, AST_PostfixExpression *postfix_expr, _Bool is_increment) {
    IR_Expression *expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    expr->token = token;
    IR_Expression *operand = analyze_postfix_expression(ctx, postfix_expr);
    if (operand == ((void *)0))
        return ((void *)0);
    if (!((is_integer_type(operand->type) || is_floating_type(operand->type)) || (operand->type)->type_kind == TYPE_POINTER)) {
        report_error(ctx, (token), ("Invalid operand type for increment or decrement"), 0);
        return ((void *)0);
    }
    if (!check_modifiable_lvalue(ctx, operand, token))
        return ((void *)0);
    if (operand->type->type_kind == TYPE_POINTER && !check_pointer_arith(ctx, operand->type, token))
        return ((void *)0);
    expr->expr_type = EXPR_POSTFIX;
    expr->expr.postfix.is_increment = is_increment;
    expr->expr.postfix.expr = operand;
    expr->type = remove_qualifier(operand->type);
    expr->is_lvalue = 0;
    return expr;
}
static IR_Expression *analyze_postfix_member_access(Semantic *ctx, Token *token, AST_PostfixExpression *postfix_expr, Token *identifier, _Bool is_ptr_access) {
    IR_Expression *expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    expr->token = token;
    expr->expr_type = EXPR_MEMBER;
    expr->expr.member.obj = analyze_postfix_expression(ctx, postfix_expr);
    if (expr->expr.member.obj == ((void *)0))
        return ((void *)0);
    expr->is_lvalue = expr->expr.member.obj->is_lvalue;
    if (is_ptr_access) {
        expr->expr.member.obj = value_convert(ctx, expr->expr.member.obj);
        if (expr->expr.member.obj->type->type_kind != TYPE_POINTER) {
            report_error(ctx, (token), ("Member access through pointer requires pointer type"), 0);
            return ((void *)0);
        }
        IR_Expression *p = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
        p->expr_type = EXPR_PREFIX;
        p->expr.prefix.op = SYMBOL_MUL;
        p->expr.prefix.expr = expr->expr.member.obj;
        p->type = p->expr.prefix.expr->type->type.pointer_type;
        p->is_lvalue = p->type->type_kind != TYPE_FUNCTION;
        p->token = token;
        expr->expr.member.obj = p;
        expr->is_lvalue = 1;
    }
    if (expr->expr.member.obj->type->type_kind != TYPE_STRUCT && expr->expr.member.obj->type->type_kind != TYPE_UNION) {
        report_error(ctx, (token), ("Member access requires struct or union type"), 0);
        return ((void *)0);
    }
    if (expr->expr.member.obj->type->type.struct_union_type->members == ((void *)0)) {
        report_error(ctx, (token), ("Member access requires complete struct or union type"), 0);
        return ((void *)0);
    }
    if (expr->expr.member.obj->type->is_atomic)
        report_error(ctx, (token), ("Accessing a member of an atomic struct or union"), 1);
    string name = identifier->value;
    while (1) {
        ListNode *n = find_member(expr->expr.member.obj->type->type.struct_union_type->members, name);
        if (n == ((void *)0)) {
            report_error(ctx, (token), (string_splice("Member '%s' not found in struct/union", name)), 0);
            return ((void *)0);
        }
        expr->expr.member.member = n->data;
        expr->type = add_qualifier(expr->expr.member.member->type, expr->expr.member.obj->type->is_const, expr->expr.member.obj->type->is_volatile, 0);
        if (expr->expr.member.member->name == name)
            break;
        IR_Expression *anonymous = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
        *anonymous = *expr;
        expr->expr.member.obj = anonymous;
    }
    return expr;
}
static IR_Expression *analyze_postfix_expression(Semantic *ctx, AST_PostfixExpression *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    switch (node->expr_type) {
    case POSTFIX_PRIMARY:
        return analyze_primary_expression(ctx, node->expr.primary_expr);
    case POSTFIX_COMPOUND_LITERAL:
        return analyze_postfix_compound_literal(ctx, node->token, node->expr.compound_literal.type_name, node->expr.compound_literal.initializer_list);
    case POSTFIX_ARRAY_ACCESS:
        return analyze_postfix_array_access(ctx, node->token, node->expr.array_access.postfix_expr, node->expr.array_access.index_expr);
    case POSTFIX_FUNC_CALL:
        return analyze_postfix_func_call(ctx, node->token, node->expr.func_call.postfix_expr, node->expr.func_call.args);
    case POSTFIX_OP:
        if (node->expr.postfix_op.op_type == POSTFIX_INCREMENT || node->expr.postfix_op.op_type == POSTFIX_DECREMENT) {
            ((void)(node->expr.postfix_op.identifier == ((void *)0)));
            return analyze_postfix_crem(ctx, node->token, node->expr.postfix_op.postfix_expr, node->expr.postfix_op.op_type == POSTFIX_INCREMENT);
        } else
            return analyze_postfix_member_access(ctx, node->token, node->expr.postfix_op.postfix_expr, node->expr.postfix_op.identifier, node->expr.postfix_op.op_type == POSTFIX_MEMBER_ACCESS_PTR);
    default:
        ((void)(0));
    }
    return ((void *)0);
}
static IR_Expression *analyze_cast_expression(Semantic *ctx, AST_CastExpression *node);
static IR_Expression *analyze_unary_expression(Semantic *ctx, AST_UnaryExpression *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    if (node->expr_type == UNARY_POSTFIX)
        return analyze_postfix_expression(ctx, node->expr.postfix);
    IR_Expression *expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    expr->token = node->token;
    if (node->expr_type == UNARY_FUNCTION_LIKE) {
        IR_Type *type = analyze_type_name(ctx, node->expr.function_like.type_name);
        if (type == ((void *)0))
            return ((void *)0);
        uintmax_t value;
        if (!get_size_align(ctx, type, node->expr.function_like.is_sizeof, node->token, &value))
            return ((void *)0);
        expr->expr_type = EXPR_CONSTANT_INT;
        expr->is_lvalue = 0;
        expr->expr.int_value = uintmax_to_integer(value, sizeof(size_t) * 8, ((void *)0));
        expr->type = create_size_type(node->token, 0);
    } else if (node->expr_type == UNARY_UNARY_OP) {
        string op = node->expr.unary_op.op;
        IR_Expression *operand = analyze_cast_expression(ctx, node->expr.unary_op.cast_expr);
        if (operand == ((void *)0))
            return ((void *)0);
        ((void)(op == SYMBOL_MUL || op == SYMBOL_BITWISE_AND || op == SYMBOL_ADD || op == SYMBOL_SUB || op == SYMBOL_BITWISE_NOT || op == SYMBOL_LOGICAL_NOT));
        expr->expr_type = EXPR_PREFIX;
        expr->is_lvalue = 0;
        expr->expr.prefix.op = op;
        if (op == SYMBOL_BITWISE_AND) {
            IR_Expression *base = operand;
            while (base->expr_type == EXPR_MEMBER)
                base = base->expr.member.obj;
            if (((operand)->expr_type == EXPR_MEMBER && (operand)->expr.member.member->bitfield_size >= 0))
                report_error(ctx, (node->token), ("Cannot take address of bit-field"), 0);
            else if (base->expr_type == EXPR_VAR && base->expr.symbol->is_register)
                report_error(ctx, (node->token), ("Cannot take address of register variable"), 0);
            else if (!operand->is_lvalue && operand->type->type_kind != TYPE_FUNCTION)
                report_error(ctx, (node->token), ("Cannot take address of rvalue"), 0);
            else {
                expr->expr.prefix.expr = operand;
                expr->type = create_pointer_type(node->token, operand->type);
                return expr;
            }
            return ((void *)0);
        }
        operand = value_convert(ctx, operand);
        IR_Type *type = operand->type;
        _Bool is_valid;
        if (op == SYMBOL_MUL)
            is_valid = type->type_kind == TYPE_POINTER;
        else if (op == SYMBOL_ADD || op == SYMBOL_SUB)
            is_valid = (is_integer_type(type) || is_floating_type(type));
        else if (op == SYMBOL_BITWISE_NOT)
            is_valid = is_integer_type(type);
        else
            is_valid = ((is_integer_type(type) || is_floating_type(type)) || (type)->type_kind == TYPE_POINTER);
        if (!is_valid) {
            report_error(ctx, (node->token), ("Invalid operand type for unary operator"), 0);
            return ((void *)0);
        }
        if (op == SYMBOL_ADD) {
            operand = cast_to(ctx, operand, integer_promote(type));
            operand->token = node->token;
            return operand;
        }
        if (op == SYMBOL_MUL) {
            expr->expr.prefix.expr = operand;
            expr->type = type->type.pointer_type;
            expr->is_lvalue = expr->type->type_kind != TYPE_FUNCTION;
            if (expr->type->type_kind == TYPE_VOID)
                report_error(ctx, (node->token), ("Dereferencing 'void *' pointer"), 1);
        } else if (op == SYMBOL_LOGICAL_NOT) {
            expr->expr.prefix.expr = operand;
            expr->type = create_basic_type(node->token, TYPE_INT, sizeof(int), _Alignof(int));
        } else {
            expr->type = integer_promote(type);
            expr->expr.prefix.expr = cast_to(ctx, operand, expr->type);
        }
    } else if (node->expr_type == UNARY_PREFIX) {
        IR_Expression *operand = analyze_unary_expression(ctx, node->expr.prefix.unary_expr);
        if (operand == ((void *)0))
            return ((void *)0);
        if (node->expr.prefix.op == KEYWORD_SIZEOF) {
            if (((operand)->expr_type == EXPR_MEMBER && (operand)->expr.member.member->bitfield_size >= 0)) {
                report_error(ctx, (node->token), ("Invalid application of sizeof to a bit-field"), 0);
                return ((void *)0);
            }
            uintmax_t value;
            if (!get_size_align(ctx, operand->type, 1, node->token, &value))
                return ((void *)0);
            expr->expr_type = EXPR_CONSTANT_INT;
            expr->is_lvalue = 0;
            expr->expr.int_value = uintmax_to_integer(value, sizeof(size_t) * 8, ((void *)0));
            expr->type = create_size_type(node->token, 0);
        } else if (node->expr.prefix.op == SYMBOL_INCREMENT || node->expr.prefix.op == SYMBOL_DECREMENT) {
            if (!((is_integer_type(operand->type) || is_floating_type(operand->type)) || (operand->type)->type_kind == TYPE_POINTER)) {
                report_error(ctx, (node->token), ("Invalid operand type for increment or decrement"), 0);
                return ((void *)0);
            }
            if (!check_modifiable_lvalue(ctx, operand, node->token))
                return ((void *)0);
            if (operand->type->type_kind == TYPE_POINTER && !check_pointer_arith(ctx, operand->type, node->token))
                return ((void *)0);
            expr->expr_type = EXPR_PREFIX;
            expr->is_lvalue = 0;
            expr->expr.prefix.op = node->expr.prefix.op;
            expr->expr.prefix.expr = operand;
            expr->type = remove_qualifier(operand->type);
        } else {
            ((void)(0));
            return ((void *)0);
        }
    } else {
        ((void)(0));
        return ((void *)0);
    }
    return expr;
}
static IR_Expression *analyze_cast_expression(Semantic *ctx, AST_CastExpression *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    if (!node->is_cast)
        return analyze_unary_expression(ctx, node->expr.unary_expr);
    IR_Type *type = analyze_type_name(ctx, node->expr.cast.type_name);
    if (type == ((void *)0))
        return ((void *)0);
    IR_Expression *expr = analyze_cast_expression(ctx, node->expr.cast.cast_expr);
    if (expr == ((void *)0))
        return ((void *)0);
    expr = value_convert(ctx, expr);
    if ((type->type_kind == TYPE_STRUCT || type->type_kind == TYPE_UNION) && is_compatible_type(remove_qualifier(type), remove_qualifier(expr->type))) {
        report_error(ctx, (node->token), ("Cast to the same struct or union type"), 1);
        return expr;
    }
    if (type->type_kind != TYPE_VOID && (!((is_integer_type(type) || is_floating_type(type)) || (type)->type_kind == TYPE_POINTER) || !((is_integer_type(expr->type) || is_floating_type(expr->type)) || (expr->type)->type_kind == TYPE_POINTER) || (type->type_kind == TYPE_POINTER && is_floating_type(expr->type)) || (is_floating_type(type) && expr->type->type_kind == TYPE_POINTER))) {
        report_error(ctx, (node->token), ("Invalid type conversion in cast expression"), 0);
        return ((void *)0);
    }
    expr = cast_to(ctx, expr, type);
    expr->token = node->token;
    expr->is_lvalue = 0;
    expr->type = type;
    return expr;
}
static IR_Expression *analyze_binary_expression(Semantic *ctx, AST_BinaryExpression *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    if (node->is_cast)
        return analyze_cast_expression(ctx, node->expr.cast);
    IR_Expression *expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    expr->token = node->token;
    expr->expr_type = EXPR_BINARY;
    expr->is_lvalue = 0;
    string op = node->expr.binary.op;
    ((void)(op == SYMBOL_LOGICAL_OR || op == SYMBOL_LOGICAL_AND || op == SYMBOL_BITWISE_OR || op == SYMBOL_XOR || op == SYMBOL_BITWISE_AND || op == SYMBOL_EQ || op == SYMBOL_NE || op == SYMBOL_LT || op == SYMBOL_GT || op == SYMBOL_LE || op == SYMBOL_GE || op == SYMBOL_L_SHIFT || op == SYMBOL_R_SHIFT || op == SYMBOL_ADD || op == SYMBOL_SUB || op == SYMBOL_MUL || op == SYMBOL_DIV || op == SYMBOL_MOD));
    expr->expr.binary.op = op;
    IR_Expression *left = analyze_binary_expression(ctx, node->expr.binary.left);
    IR_Expression *right = analyze_binary_expression(ctx, node->expr.binary.right);
    if (left == ((void *)0) || right == ((void *)0))
        return ((void *)0);
    left = value_convert(ctx, left);
    right = value_convert(ctx, right);
    _Bool left_is_ptr = left->type->type_kind == TYPE_POINTER;
    _Bool right_is_ptr = right->type->type_kind == TYPE_POINTER;
    _Bool use_same_type = 0;
    if (op == SYMBOL_LOGICAL_OR || op == SYMBOL_LOGICAL_AND) {
        if (!((is_integer_type(left->type) || is_floating_type(left->type)) || (left->type)->type_kind == TYPE_POINTER) || !((is_integer_type(right->type) || is_floating_type(right->type)) || (right->type)->type_kind == TYPE_POINTER)) {
            report_error(ctx, (node->token), ("Invalid operands for `&&` or `||` operator"), 0);
            return ((void *)0);
        }
        expr->type = create_basic_type(node->token, TYPE_INT, sizeof(int), _Alignof(int));
    } else if (op == SYMBOL_EQ || op == SYMBOL_NE || op == SYMBOL_LT || op == SYMBOL_GT || op == SYMBOL_LE || op == SYMBOL_GE) {
        if ((is_integer_type(left->type) || is_floating_type(left->type)) && (is_integer_type(right->type) || is_floating_type(right->type)))
            use_same_type = 1;
        else if (left_is_ptr && right_is_ptr) {
            IR_Type *left_base = left->type->type.pointer_type;
            IR_Type *right_base = right->type->type.pointer_type;
            if (((op != SYMBOL_EQ && op != SYMBOL_NE) || (left_base->type_kind != TYPE_VOID && right_base->type_kind != TYPE_VOID)) && !is_compatible_type(remove_qualifier(left_base), remove_qualifier(right_base)))
                report_error(ctx, (node->token), ("Comparison of distinct pointer types"), 1);
        } else if ((op == SYMBOL_EQ || op == SYMBOL_NE) && left_is_ptr && is_null_pointer_constant(right))
            right = cast_to(ctx, right, left->type);
        else if ((op == SYMBOL_EQ || op == SYMBOL_NE) && is_null_pointer_constant(left) && right_is_ptr)
            left = cast_to(ctx, left, right->type);
        else if ((left_is_ptr && is_integer_type(right->type)) || (is_integer_type(left->type) && right_is_ptr)) {
            report_error(ctx, (node->token), ("Comparison between pointer and integer"), 1);
            if (left_is_ptr)
                right = cast_to(ctx, right, left->type);
            else
                left = cast_to(ctx, left, right->type);
        } else {
            report_error(ctx, (node->token), ("Invalid operands for relational operator"), 0);
            return ((void *)0);
        }
        expr->type = create_basic_type(node->token, TYPE_INT, sizeof(int), _Alignof(int));
    } else if (op == SYMBOL_L_SHIFT || op == SYMBOL_R_SHIFT) {
        if (is_integer_type(left->type) && is_integer_type(right->type)) {
            expr->type = integer_promote(left->type);
            check_const_right(ctx, 1, expr->type, right, node->token);
            left = cast_to(ctx, left, expr->type);
            right = cast_to(ctx, right, integer_promote(right->type));
        } else {
            report_error(ctx, (node->token), ("Invalid operands for shift operator"), 0);
            return ((void *)0);
        }
    } else if (op == SYMBOL_ADD) {
        if (left_is_ptr && is_integer_type(right->type)) {
            if (!check_pointer_arith(ctx, left->type, node->token))
                return ((void *)0);
            expr->type = left->type;
            right = cast_to(ctx, right, create_size_type(node->token, 1));
        } else if (is_integer_type(left->type) && right_is_ptr) {
            if (!check_pointer_arith(ctx, right->type, node->token))
                return ((void *)0);
            expr->type = right->type;
            left = cast_to(ctx, left, create_size_type(node->token, 1));
        } else if ((is_integer_type(left->type) || is_floating_type(left->type)) && (is_integer_type(right->type) || is_floating_type(right->type)))
            use_same_type = 1;
        else {
            report_error(ctx, (node->token), ("Invalid operands to binary expression"), 0);
            return ((void *)0);
        }
    } else if (op == SYMBOL_SUB) {
        if (left_is_ptr && right_is_ptr) {
            if (!is_compatible_type(remove_qualifier(left->type->type.pointer_type), remove_qualifier(right->type->type.pointer_type))) {
                report_error(ctx, (node->token), ("Pointer subtraction of distinct pointer types"), 0);
                return ((void *)0);
            }
            if (!check_pointer_arith(ctx, left->type, node->token))
                return ((void *)0);
            expr->type = create_size_type(node->token, 1);
        } else if (left_is_ptr && is_integer_type(right->type)) {
            if (!check_pointer_arith(ctx, left->type, node->token))
                return ((void *)0);
            expr->type = left->type;
            right = cast_to(ctx, right, create_size_type(node->token, 1));
        } else if ((is_integer_type(left->type) || is_floating_type(left->type)) && (is_integer_type(right->type) || is_floating_type(right->type)))
            use_same_type = 1;
        else {
            report_error(ctx, (node->token), ("Invalid operands to binary expression"), 0);
            return ((void *)0);
        }
    } else if (op == SYMBOL_MUL || op == SYMBOL_DIV) {
        if ((is_integer_type(left->type) || is_floating_type(left->type)) && (is_integer_type(right->type) || is_floating_type(right->type))) {
            use_same_type = 1;
            if (op == SYMBOL_DIV)
                check_const_right(ctx, 0, left->type, right, node->token);
        } else {
            report_error(ctx, (node->token), ("Invalid operands to binary expression"), 0);
            return ((void *)0);
        }
    } else {
        if (is_integer_type(left->type) && is_integer_type(right->type)) {
            use_same_type = 1;
            if (op == SYMBOL_MOD)
                check_const_right(ctx, 0, left->type, right, node->token);
        } else {
            report_error(ctx, (node->token), ("Invalid operands to binary expression"), 0);
            return ((void *)0);
        }
    }
    if (use_same_type) {
        IR_Type *same_type = usual_arith_convert(left->type, right->type);
        left = cast_to(ctx, left, same_type);
        right = cast_to(ctx, right, same_type);
        if (expr->type == ((void *)0))
            expr->type = same_type;
    }
    expr->expr.binary.left = left;
    expr->expr.binary.right = right;
    return expr;
}
IR_Expression *analyze_conditional_expression(Semantic *ctx, AST_ConditionalExpression *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    if (node->true_expr == ((void *)0) || node->false_expr == ((void *)0)) {
        ((void)(node->true_expr == ((void *)0) && node->false_expr == ((void *)0)));
        return analyze_binary_expression(ctx, node->binary_expr);
    }
    IR_Expression *expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    expr->token = node->token;
    expr->expr_type = EXPR_CONDITIONAL;
    expr->is_lvalue = 0;
    IR_Expression *cond_expr = analyze_binary_expression(ctx, node->binary_expr);
    IR_Expression *true_expr = analyze_expression(ctx, node->true_expr);
    IR_Expression *false_expr = analyze_conditional_expression(ctx, node->false_expr);
    if (cond_expr == ((void *)0) || true_expr == ((void *)0) || false_expr == ((void *)0))
        return ((void *)0);
    cond_expr = value_convert(ctx, cond_expr);
    true_expr = value_convert(ctx, true_expr);
    false_expr = value_convert(ctx, false_expr);
    if (!((is_integer_type(cond_expr->type) || is_floating_type(cond_expr->type)) || (cond_expr->type)->type_kind == TYPE_POINTER)) {
        report_error(ctx, (node->token), ("Condition of conditional expression must have scalar type"), 0);
        return ((void *)0);
    }
    IR_Type *true_type = true_expr->type;
    IR_Type *false_type = false_expr->type;
    _Bool true_is_ptr = true_type->type_kind == TYPE_POINTER;
    _Bool false_is_ptr = false_type->type_kind == TYPE_POINTER;
    if ((is_integer_type(true_type) || is_floating_type(true_type)) && (is_integer_type(false_type) || is_floating_type(false_type))) {
        expr->type = usual_arith_convert(true_type, false_type);
        true_expr = cast_to(ctx, true_expr, expr->type);
        false_expr = cast_to(ctx, false_expr, expr->type);
    } else if (true_is_ptr && false_is_ptr) {
        IR_Type *true_base = true_type->type.pointer_type;
        IR_Type *false_base = false_type->type.pointer_type;
        if (is_null_pointer_constant(false_expr))
            expr->type = true_type;
        else if (is_null_pointer_constant(true_expr))
            expr->type = false_type;
        else if (is_compatible_type(remove_qualifier(true_base), remove_qualifier(false_base)))
            expr->type = true_type;
        else if (true_base->type_kind == TYPE_VOID)
            expr->type = true_type;
        else if (false_base->type_kind == TYPE_VOID)
            expr->type = false_type;
        else {
            report_error(ctx, (node->token), ("Pointer type mismatch in conditional expression"), 1);
            expr->type = create_pointer_type(node->token, create_basic_type(node->token, TYPE_VOID, 0, 0));
        }
    } else if (true_is_ptr && is_integer_type(false_type)) {
        if (!is_null_pointer_constant(false_expr))
            report_error(ctx, (node->token), ("Pointer/integer type mismatch in conditional expression"), 1);
        expr->type = true_type;
        false_expr = cast_to(ctx, false_expr, true_type);
    } else if (false_is_ptr && is_integer_type(true_type)) {
        if (!is_null_pointer_constant(true_expr))
            report_error(ctx, (node->token), ("Pointer/integer type mismatch in conditional expression"), 1);
        expr->type = false_type;
        true_expr = cast_to(ctx, true_expr, false_type);
    } else if (true_type->type_kind == TYPE_VOID || false_type->type_kind == TYPE_VOID) {
        if (true_type->type_kind != false_type->type_kind)
            report_error(ctx, (node->token), ("Only one operand of conditional expression is void"), 1);
        expr->type = create_basic_type(node->token, TYPE_VOID, 0, 0);
    } else if ((true_type->type_kind == TYPE_STRUCT || true_type->type_kind == TYPE_UNION) && is_compatible_type(remove_qualifier(true_type), remove_qualifier(false_type)))
        expr->type = remove_qualifier(true_type);
    else {
        report_error(ctx, (node->token), ("Incompatible operand types in conditional expression"), 0);
        return ((void *)0);
    }
    expr->expr.conditional.cond_expr = cond_expr;
    expr->expr.conditional.true_expr = true_expr;
    expr->expr.conditional.false_expr = false_expr;
    return expr;
}
IR_Expression *analyze_assignment_expression(Semantic *ctx, AST_AssignmentExpression *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    if (node->is_conditional)
        return analyze_conditional_expression(ctx, node->expr.cond_expr);
    IR_Expression *expr = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    expr->token = node->token;
    expr->expr_type = EXPR_ASSIGN;
    expr->is_lvalue = 0;
    string op = node->expr.binary.op;
    ((void)(op == SYMBOL_ASSIGN || op == SYMBOL_MUL_ASSIGN || op == SYMBOL_DIV_ASSIGN || op == SYMBOL_MOD_ASSIGN || op == SYMBOL_ADD_ASSIGN || op == SYMBOL_SUB_ASSIGN || op == SYMBOL_L_SHIFT_ASSIGN || op == SYMBOL_R_SHIFT_ASSIGN || op == SYMBOL_AND_ASSIGN || op == SYMBOL_XOR_ASSIGN || op == SYMBOL_OR_ASSIGN));
    expr->expr.assign.op = op;
    IR_Expression *left = analyze_unary_expression(ctx, node->expr.binary.left);
    IR_Expression *right = analyze_assignment_expression(ctx, node->expr.binary.right);
    if (left == ((void *)0) || right == ((void *)0))
        return ((void *)0);
    if (!check_modifiable_lvalue(ctx, left, node->token))
        return ((void *)0);
    IR_Type *type = remove_qualifier(left->type);
    right = value_convert(ctx, right);
    if (op == SYMBOL_ASSIGN) {
        right = convert_for_assignment(ctx, right, type, node->token);
        if (right == ((void *)0))
            return ((void *)0);
    } else {
        _Bool is_ptr = (op == SYMBOL_ADD_ASSIGN || op == SYMBOL_SUB_ASSIGN) && type->type_kind == TYPE_POINTER && is_integer_type(right->type);
        _Bool is_valid = 0;
        if (op == SYMBOL_L_SHIFT_ASSIGN || op == SYMBOL_R_SHIFT_ASSIGN || op == SYMBOL_MOD_ASSIGN || op == SYMBOL_AND_ASSIGN || op == SYMBOL_XOR_ASSIGN || op == SYMBOL_OR_ASSIGN)
            is_valid = is_integer_type(type) && is_integer_type(right->type);
        else
            is_valid = is_ptr || ((is_integer_type(type) || is_floating_type(type)) && (is_integer_type(right->type) || is_floating_type(right->type)));
        if (!is_valid) {
            report_error(ctx, (node->token), ("Invalid operands to compound assignment"), 0);
            return ((void *)0);
        }
        if (is_ptr && !check_pointer_arith(ctx, type, node->token))
            return ((void *)0);
        if (op == SYMBOL_L_SHIFT_ASSIGN || op == SYMBOL_R_SHIFT_ASSIGN)
            check_const_right(ctx, 1, integer_promote(type), right, node->token);
        else if (op == SYMBOL_DIV_ASSIGN || op == SYMBOL_MOD_ASSIGN)
            check_const_right(ctx, 0, type, right, node->token);
        if (is_ptr)
            right = cast_to(ctx, right, create_size_type(node->token, 1));
        else if (op == SYMBOL_L_SHIFT_ASSIGN || op == SYMBOL_R_SHIFT_ASSIGN)
            right = cast_to(ctx, right, integer_promote(right->type));
        else
            right = cast_to(ctx, right, usual_arith_convert(type, right->type));
    }
    expr->expr.assign.left = left;
    expr->expr.assign.right = right;
    expr->type = type;
    return expr;
}
static IR_Expression *analyze_expression(Semantic *ctx, List_AST_AssignmentExpression *exprs) {
    if (((exprs) == ((void *)0) || (exprs)->head == ((void *)0)))
        return ((void *)0);
    if (exprs->head == exprs->tail)
        return analyze_assignment_expression(ctx, ((AST_AssignmentExpression *)list_peek_front((exprs), _Generic((AST_AssignmentExpression *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type))));
    List_IR_Expression *ir_exprs = list_create(_Generic((IR_Expression *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    _Bool has_error = 0;
    IR_Expression *last_expr = ((void *)0);
    for (List *expr__l = (exprs); expr__l != ((void *)0) && expr__l->head != ((void *)0); expr__l = ((void *)0))
        for (ListNode *expr__n = expr__l->head; expr__n != ((void *)0); expr__n = expr__n->next)
            for (AST_AssignmentExpression *expr = (AST_AssignmentExpression *)expr__n->data; expr != ((void *)0); expr = ((void *)0)) {
                IR_Expression *ir_expr = analyze_assignment_expression(ctx, expr);
                if (ir_expr != ((void *)0)) {
                    last_expr = ir_expr;
                    list_append((ir_exprs), (void *)(ir_expr), _Generic((ir_expr), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
                } else
                    has_error = 1;
            }
    if (has_error || last_expr == ((void *)0))
        return ((void *)0);
    last_expr = value_convert(ctx, last_expr);
    ir_exprs->tail->data = last_expr;
    IR_Expression *result = (IR_Expression *)alloc_memory(sizeof(IR_Expression), 1);
    *result = (IR_Expression){.token = last_expr->token, .type = last_expr->type, .expr_type = EXPR_COMMA, .is_lvalue = 0, .expr.comma_exprs = ir_exprs};
    return result;
}
static IR_Statement *analyze_statement(Semantic *ctx, AST_Statement *node);
static IR_Statement *analyze_label_stmt(Semantic *ctx, AST_LabeledStatement *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    IR_Statement *stmt = (IR_Statement *)alloc_memory(sizeof(IR_Statement), 1);
    stmt->token = node->token;
    IR_Statement **child = ((void *)0);
    switch (node->label_type) {
    case LABEL_IDENTIFIER:
        stmt->stmt_type = IR_STMT_ID_LABEL;
        stmt->stmt.id_label.symbol = get_label(ctx, node->label.identifier);
        if (stmt->stmt.id_label.symbol->is_defined)
            report_error(ctx, (node->label.identifier), ("Duplicate label"), 0);
        stmt->stmt.id_label.symbol->is_defined = 1;
        child = &stmt->stmt.id_label.stmt;
        break;
    case LABEL_CASE:
        stmt->stmt_type = IR_STMT_CASE_LABEL;
        if (ctx->switch_stmt == ((void *)0)) {
            report_error(ctx, (node->token), ("Case label not within a switch statement"), 0);
            break;
        }
        IR_Expression *expr = analyze_conditional_expression(ctx, node->label.case_stmt);
        if (expr == ((void *)0))
            break;
        if (!is_integer_type(expr->type)) {
            report_error(ctx, (expr->token), ("Case label must have integer type"), 0);
            break;
        }
        if (ctx->switch_stmt->stmt.switch_stmt.cond_expr != ((void *)0))
            expr = cast_to(ctx, value_convert(ctx, expr), ctx->switch_stmt->stmt.switch_stmt.cond_expr->type);
        if (!eval_const_int(expr, &stmt->stmt.case_label.value)) {
            report_error(ctx, (node->label.case_stmt->token), ("Case label expression is not a constant integer"), 0);
            break;
        }
        for (List *st__l = (ctx->switch_stmt->stmt.switch_stmt.cases); st__l != ((void *)0) && st__l->head != ((void *)0); st__l = ((void *)0))
            for (ListNode *st__n = st__l->head; st__n != ((void *)0); st__n = st__n->next)
                for (IR_Statement *st = (IR_Statement *)st__n->data; st != ((void *)0); st = ((void *)0)) {
                    if (st->stmt.case_label.value == stmt->stmt.case_label.value) {
                        report_error(ctx, (node->label.case_stmt->token), ("Duplicate case label value"), 0);
                        goto break_foreach_in_analyze_label_stmt;
                    }
                }
    break_foreach_in_analyze_label_stmt:
        list_append((ctx->switch_stmt->stmt.switch_stmt.cases), (void *)(stmt), _Generic((stmt), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
        child = &stmt->stmt.case_label.stmt;
        break;
    case LABEL_DEFAULT:
        stmt->stmt_type = IR_STMT_DEFAULT_LABEL;
        if (ctx->switch_stmt == ((void *)0)) {
            report_error(ctx, (node->token), ("Default label not within a switch statement"), 0);
            break;
        }
        if (ctx->switch_stmt->stmt.switch_stmt.default_stmt != ((void *)0)) {
            report_error(ctx, (node->token), ("Multiple default labels in one switch statement"), 0);
            break;
        }
        ctx->switch_stmt->stmt.switch_stmt.default_stmt = stmt;
        child = &stmt->stmt.default_label;
        break;
    default:
        ((void)(0));
        return ((void *)0);
    }
    IR_Statement *s = analyze_statement(ctx, node->stmt);
    if (child == ((void *)0))
        return s;
    *child = s;
    return stmt;
}
IR_CompoundStatement *analyze_compound_stmt(Semantic *ctx, List_AST_DeclStmt *stmts, Token *token, IR_Scope *scope) {
    IR_CompoundStatement *result = (IR_CompoundStatement *)alloc_memory(sizeof(IR_CompoundStatement), 1);
    result->token = token;
    result->statements = list_create(_Generic((IR_Statement *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    result->scope = scope;
    IR_Scope *prev_scope = ctx->scope;
    ctx->scope = scope;
    for (List *item__l = (stmts); item__l != ((void *)0) && item__l->head != ((void *)0); item__l = ((void *)0))
        for (ListNode *item__n = item__l->head; item__n != ((void *)0); item__n = item__n->next)
            for (AST_DeclStmt *item = (AST_DeclStmt *)item__n->data; item != ((void *)0); item = ((void *)0)) {
                if (item->is_var_decl) {
                    for (List *decl__l = (analyze_var_decl(ctx, item->item.var_decl)); decl__l != ((void *)0) && decl__l->head != ((void *)0); decl__l = ((void *)0))
                        for (ListNode *decl__n = decl__l->head; decl__n != ((void *)0); decl__n = decl__n->next)
                            for (IR_Decl *decl = (IR_Decl *)decl__n->data; decl != ((void *)0); decl = ((void *)0)) {
                                IR_Statement *stmt = (IR_Statement *)alloc_memory(sizeof(IR_Statement), 1);
                                *stmt = (IR_Statement){.token = decl->token, .stmt.decl = decl, .stmt_type = IR_STMT_DECL};
                                list_append((result->statements), (void *)(stmt), _Generic((stmt), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
                            }
                } else {
                    IR_Statement *stmt = analyze_statement(ctx, item->item.statement);
                    if (stmt != ((void *)0))
                        list_append((result->statements), (void *)(stmt), _Generic((stmt), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
                }
            }
    ctx->scope = prev_scope;
    return result;
}
static IR_Statement *analyze_expression_stmt(Semantic *ctx, List_AST_AssignmentExpression *exprs, Token *token) {
    if (((exprs) == ((void *)0) || (exprs)->head == ((void *)0))) {
        IR_Statement *stmt = (IR_Statement *)alloc_memory(sizeof(IR_Statement), 1);
        stmt->token = token;
        stmt->stmt_type = IR_STMT_EXPRESSION;
        stmt->stmt.expr = ((void *)0);
        return stmt;
    }
    IR_Expression *expr = analyze_expression(ctx, exprs);
    IR_Statement *stmt = (IR_Statement *)alloc_memory(sizeof(IR_Statement), 1);
    if (expr == ((void *)0))
        stmt->token = token;
    else
        stmt->token = expr->token;
    stmt->stmt_type = IR_STMT_EXPRESSION;
    stmt->stmt.expr = expr;
    return stmt;
}
static IR_Statement *analyze_selection_stmt(Semantic *ctx, AST_SelectionStatement *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    IR_Statement *stmt = (IR_Statement *)alloc_memory(sizeof(IR_Statement), 1);
    stmt->token = node->token;
    if (node->is_switch) {
        stmt->stmt_type = IR_STMT_SWITCH;
        stmt->stmt.switch_stmt.cases = list_create(_Generic((IR_Statement *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
        stmt->stmt.switch_stmt.default_stmt = ((void *)0);
        IR_Expression *cond = analyze_expression(ctx, node->selection.switch_stmt.cond_expr);
        if (cond != ((void *)0)) {
            cond = value_convert(ctx, cond);
            if (!is_integer_type(cond->type))
                report_error(ctx, (cond->token), ("Switch condition must have integer type"), 0);
            else
                cond = cast_to(ctx, cond, integer_promote(cond->type));
        }
        stmt->stmt.switch_stmt.cond_expr = cond;
        IR_Statement *prev_switch = ctx->switch_stmt;
        IR_Statement *prev_break = ctx->break_stmt;
        ctx->switch_stmt = stmt;
        ctx->break_stmt = stmt;
        IR_Statement *body = analyze_statement(ctx, node->selection.switch_stmt.stmt);
        ctx->switch_stmt = prev_switch;
        ctx->break_stmt = prev_break;
        if (body == ((void *)0))
            return ((void *)0);
        stmt->stmt.switch_stmt.body = body;
    } else {
        ((void)(node->selection.if_stmt.cond_expr != ((void *)0)));
        ((void)(node->selection.if_stmt.then_stmt != ((void *)0)));
        stmt->stmt_type = IR_STMT_IF;
        IR_Expression *cond = analyze_expression(ctx, node->selection.if_stmt.cond_expr);
        if (cond != ((void *)0)) {
            cond = value_convert(ctx, cond);
            if (!((is_integer_type(cond->type) || is_floating_type(cond->type)) || (cond->type)->type_kind == TYPE_POINTER))
                report_error(ctx, (cond->token), ("If condition must have scalar type"), 0);
        }
        stmt->stmt.if_stmt.cond_expr = cond;
        stmt->stmt.if_stmt.then_stmt = analyze_statement(ctx, node->selection.if_stmt.then_stmt);
        stmt->stmt.if_stmt.else_stmt = ((void *)0);
        if (node->selection.if_stmt.else_stmt != ((void *)0))
            stmt->stmt.if_stmt.else_stmt = analyze_statement(ctx, node->selection.if_stmt.else_stmt);
    }
    return stmt;
}
static IR_Statement *analyze_iteration_stmt(Semantic *ctx, AST_IterationStatement *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    IR_Statement *stmt = (IR_Statement *)alloc_memory(sizeof(IR_Statement), 1);
    stmt->token = node->token;
    stmt->stmt_type = IR_STMT_DO_WHILE;
    switch (node->loop_type) {
    case LOOP_WHILE:
        stmt->stmt_type = IR_STMT_WHILE;
        __attribute__((fallthrough));
    case LOOP_DO_WHILE:
        stmt->stmt.while_stmt.cond_expr = analyze_expression(ctx, node->loop.while_stmt.expr);
        if (stmt->stmt.while_stmt.cond_expr != ((void *)0)) {
            stmt->stmt.while_stmt.cond_expr = value_convert(ctx, stmt->stmt.while_stmt.cond_expr);
            if (!((is_integer_type(stmt->stmt.while_stmt.cond_expr->type) || is_floating_type(stmt->stmt.while_stmt.cond_expr->type)) || (stmt->stmt.while_stmt.cond_expr->type)->type_kind == TYPE_POINTER))
                report_error(ctx, (stmt->stmt.while_stmt.cond_expr->token), ("Loop condition must have scalar type"), 0);
        }
        IR_Statement *prev_loop1 = ctx->loop_stmt;
        IR_Statement *prev_break1 = ctx->break_stmt;
        ctx->loop_stmt = stmt;
        ctx->break_stmt = stmt;
        stmt->stmt.while_stmt.body = analyze_statement(ctx, node->loop.while_stmt.stmt);
        ctx->loop_stmt = prev_loop1;
        ctx->break_stmt = prev_break1;
        if (stmt->stmt.while_stmt.cond_expr == ((void *)0))
            return ((void *)0);
        break;
    case LOOP_FOR:
        ctx->scope = create_scope(ctx->scope, SCOPE_BLOCK);
        stmt->stmt_type = IR_STMT_FOR;
        stmt->stmt.for_stmt.init_decls = ((void *)0);
        stmt->stmt.for_stmt.init_expr = ((void *)0);
        _Bool has_error = 0;
        if (node->loop.for_stmt.is_init_decl) {
            AST_VarDecl *init_decl = node->loop.for_stmt.init.init_decl;
            if (!init_decl->is_static_assert_decl) {
                for (List *spec__l = (init_decl->decl.general_decl.decl_specs); spec__l != ((void *)0) && spec__l->head != ((void *)0); spec__l = ((void *)0))
                    for (ListNode *spec__n = spec__l->head; spec__n != ((void *)0); spec__n = spec__n->next)
                        for (AST_DeclSpec *spec = (AST_DeclSpec *)spec__n->data; spec != ((void *)0); spec = ((void *)0)) {
                            if (spec->specifier_type != SPEC_KEYWORD)
                                continue;
                            string keyword = spec->specifier.keyword;
                            if (keyword == KEYWORD_TYPEDEF || keyword == KEYWORD_EXTERN || keyword == KEYWORD_STATIC || keyword == KEYWORD_THREAD_LOCAL) {
                                report_error(ctx, (spec->token), ("Invalid storage class in for loop initialization"), 0);
                                has_error = 1;
                            }
                        }
            }
            List_IR_Decl *decls = analyze_var_decl(ctx, init_decl);
            for (List *decl__l = (decls); decl__l != ((void *)0) && decl__l->head != ((void *)0); decl__l = ((void *)0))
                for (ListNode *decl__n = decl__l->head; decl__n != ((void *)0); decl__n = decl__n->next)
                    for (IR_Decl *decl = (IR_Decl *)decl__n->data; decl != ((void *)0); decl = ((void *)0)) {
                        if (decl->is_func_proto) {
                            report_error(ctx, (decl->token), ("Function prototype is not allowed in for loop initialization"), 0);
                            has_error = 1;
                        }
                    }
            stmt->stmt.for_stmt.init_decls = decls;
        } else {
            stmt->stmt.for_stmt.init_expr = analyze_expression(ctx, node->loop.for_stmt.init.init_expr);
            if (stmt->stmt.for_stmt.init_expr == ((void *)0) && !((node->loop.for_stmt.init.init_expr) == ((void *)0) || (node->loop.for_stmt.init.init_expr)->head == ((void *)0)))
                has_error = 1;
        }
        stmt->stmt.for_stmt.cond_expr = analyze_expression(ctx, node->loop.for_stmt.cond_expr);
        if (stmt->stmt.for_stmt.cond_expr == ((void *)0) && !((node->loop.for_stmt.cond_expr) == ((void *)0) || (node->loop.for_stmt.cond_expr)->head == ((void *)0)))
            has_error = 1;
        if (stmt->stmt.for_stmt.cond_expr != ((void *)0)) {
            stmt->stmt.for_stmt.cond_expr = value_convert(ctx, stmt->stmt.for_stmt.cond_expr);
            if (!((is_integer_type(stmt->stmt.for_stmt.cond_expr->type) || is_floating_type(stmt->stmt.for_stmt.cond_expr->type)) || (stmt->stmt.for_stmt.cond_expr->type)->type_kind == TYPE_POINTER))
                report_error(ctx, (stmt->stmt.for_stmt.cond_expr->token), ("Loop condition must have scalar type"), 0);
        }
        stmt->stmt.for_stmt.incr_expr = analyze_expression(ctx, node->loop.for_stmt.loop_expr);
        if (stmt->stmt.for_stmt.incr_expr == ((void *)0) && !((node->loop.for_stmt.loop_expr) == ((void *)0) || (node->loop.for_stmt.loop_expr)->head == ((void *)0)))
            has_error = 1;
        IR_Statement *prev_loop2 = ctx->loop_stmt;
        IR_Statement *prev_break2 = ctx->break_stmt;
        ctx->loop_stmt = stmt;
        ctx->break_stmt = stmt;
        stmt->stmt.for_stmt.body = analyze_statement(ctx, node->loop.for_stmt.stmt);
        ctx->loop_stmt = prev_loop2;
        ctx->break_stmt = prev_break2;
        ctx->scope = ctx->scope->parent;
        if (has_error)
            return ((void *)0);
        break;
    default:
        ((void)(0));
        return ((void *)0);
    }
    return stmt;
}
static IR_Statement *analyze_jump_stmt(Semantic *ctx, AST_JumpStatement *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    IR_Statement *stmt = (IR_Statement *)alloc_memory(sizeof(IR_Statement), 1);
    stmt->token = node->token;
    switch (node->jump_type) {
    case JUMP_GOTO:
        stmt->stmt_type = IR_STMT_GOTO;
        stmt->stmt.goto_label = get_label(ctx, node->jump.identifier);
        break;
    case JUMP_CONTINUE:
        stmt->stmt_type = IR_STMT_CONTINUE;
        stmt->stmt.continue_ = ctx->loop_stmt;
        if (ctx->loop_stmt == ((void *)0)) {
            report_error(ctx, (node->token), ("Continue statement not within a loop"), 0);
            return ((void *)0);
        }
        break;
    case JUMP_BREAK:
        stmt->stmt_type = IR_STMT_BREAK;
        stmt->stmt.break_ = ctx->break_stmt;
        if (ctx->break_stmt == ((void *)0)) {
            report_error(ctx, (node->token), ("Break statement not within a loop or switch"), 0);
            return ((void *)0);
        }
        break;
    case JUMP_RETURN:
        ((void)(ctx->func != ((void *)0)));
        stmt->stmt_type = IR_STMT_RETURN;
        stmt->stmt.return_expr = ((void *)0);
        if (!((node->jump.expr) == ((void *)0) || (node->jump.expr)->head == ((void *)0))) {
            stmt->stmt.return_expr = analyze_expression(ctx, node->jump.expr);
            if (stmt->stmt.return_expr == ((void *)0))
                return ((void *)0);
        }
        IR_Type *return_type = ctx->func->proto->return_type;
        IR_Expression *expr = stmt->stmt.return_expr;
        if (expr == ((void *)0)) {
            if (return_type->type_kind != TYPE_VOID)
                report_error(ctx, (node->token), ("Return statement has no expression in a non-void function"), 1);
        } else if (expr->type->type_kind == TYPE_VOID) {
            if (return_type->type_kind != TYPE_VOID) {
                report_error(ctx, (expr->token), ("Void value returned in a non-void function"), 0);
                return ((void *)0);
            }
        } else if (return_type->type_kind == TYPE_VOID)
            report_error(ctx, (node->token), ("Return statement has an expression in a void function"), 1);
        else {
            stmt->stmt.return_expr = convert_for_assignment(ctx, expr, return_type, node->token);
            if (stmt->stmt.return_expr == ((void *)0))
                return ((void *)0);
        }
        break;
    default:
        ((void)(0));
        return ((void *)0);
    }
    return stmt;
}
static IR_Statement *analyze_statement(Semantic *ctx, AST_Statement *node) {
    ((void)(node != ((void *)0)));
    ((void)(node->token != ((void *)0)));
    switch (node->stmt_type) {
    case STMT_LABELED:
        return analyze_label_stmt(ctx, node->stmt.label);
    case STMT_COMPOUND:
        {
            IR_Statement *stmt = (IR_Statement *)alloc_memory(sizeof(IR_Statement), 1);
            stmt->token = node->token;
            stmt->stmt_type = IR_STMT_COMPOUND;
            stmt->stmt.compound_stmt = analyze_compound_stmt(ctx, node->stmt.compound, node->token, create_scope(ctx->scope, SCOPE_BLOCK));
            return stmt;
        }
    case STMT_EXPRESSION:
        return analyze_expression_stmt(ctx, node->stmt.expression, node->token);
    case STMT_SELECTION:
        return analyze_selection_stmt(ctx, node->stmt.selection);
    case STMT_ITERATION:
        return analyze_iteration_stmt(ctx, node->stmt.iteration);
    case STMT_JUMP:
        return analyze_jump_stmt(ctx, node->stmt.jump);
    default:
        ((void)(0));
        return ((void *)0);
    }
}
