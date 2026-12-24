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
typedef enum ppTokenType {
    PP_IDENTIFIER,
    PP_NUMBER,
    PP_CHAR,
    PP_STRING,
    PP_SYMBOL,
    PP_OTHER,
    PP_NEWLINE,
    PP_EOF,
    PP_PLACE_MARKER,
    PP_HEADER_NAME,
} ppTokenType;
typedef struct ppToken ppToken;
struct ppToken {
    string value;
    size_t line;
    size_t column;
    string filename;
    List_string hideset;
    ppToken *expanded_from;
    ppTokenType type;
    _Bool space_before;
    _Bool at_line_start;
};
typedef struct ppLexer {
    string source_code;
    size_t length;
    size_t pos;
    string filename;
    List_ppToken *pp_tokens;
    size_t *line_map;
    size_t *column_map;
    int include_state;
    _Bool pending_space;
    _Bool line_start;
    _Bool output_error;
} ppLexer;
typedef struct ppCondFrame {
    ppToken *directive;
    _Bool active;
    _Bool taken;
    _Bool in_else;
} ppCondFrame;
typedef struct ppMacro {
    ppToken *name;
    List_ppToken *params;
    List_ppToken *body;
    _Bool is_variadic;
} ppMacro;
typedef struct ppContext {
    List_ppMacro *macros;
    List_ppCondFrame *cond_stack;
    List_ppToken *output;
    ListNode *current;
    ppLexer *lexer;
    int include_depth;
    _Bool in_directive;
} ppContext;
List_ppToken *preprocess(string filename, string source_code, _Bool *error_flag);
ppToken *create_pp_token(ppTokenType type, string value, ppLexer *lexer, size_t pos);
ppLexer *create_pp_lexer(string filename, string source_code);
_Bool pp_lexer(ppLexer *lexer);
_Bool expand_macro(ppContext *ctx, ppToken *name);
_Bool eval_conditional(ppContext *ctx, _Bool *eval_error);
ppToken *pp_peek(ppContext *ctx);
ppToken *pp_get(ppContext *ctx);
ppMacro *find_macro(ppContext *ctx, string name);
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
static void track_include(ppLexer *lx, ppToken *t) {
    if (t->type == PP_SYMBOL && t->value == SYMBOL_HASH && t->at_line_start)
        lx->include_state = 1;
    else if (lx->include_state == 1 && t->type == PP_IDENTIFIER && t->value == P_INCLUDE)
        lx->include_state = 2;
    else
        lx->include_state = 0;
}
static void add_pp_token(ppLexer *lexer, ppTokenType type, string value, size_t pos) {
    ppToken *t = create_pp_token(type, value, lexer, pos);
    t->space_before = lexer->pending_space;
    t->at_line_start = lexer->line_start;
    track_include(lexer, t);
    list_append((lexer->pp_tokens), (void *)(t), _Generic((t), string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    lexer->pending_space = 0;
    lexer->line_start = (type == PP_NEWLINE);
}
ppToken *create_pp_token(ppTokenType type, string value, ppLexer *lexer, size_t pos) {
    ppToken *t = (ppToken *)alloc_memory(sizeof(ppToken), 1);
    t->type = type;
    t->value = value;
    t->line = ((pos >= lexer->length) ? lexer->line_map[lexer->length] : lexer->line_map[pos]);
    t->column = ((pos >= lexer->length) ? lexer->column_map[lexer->length] : lexer->column_map[pos]);
    t->filename = lexer->filename;
    t->space_before = 0;
    t->at_line_start = 0;
    t->hideset = ((void *)0);
    t->expanded_from = ((void *)0);
    return t;
}
static void normalize(ppLexer *lexer, string source_code) {
    const string src = source_code;
    size_t source_len = strlen(source_code);
    string buffer = (string)alloc_memory(source_len + 2, 0);
    lexer->line_map = alloc_memory(sizeof(size_t) * (source_len + 2), 1);
    lexer->column_map = alloc_memory(sizeof(size_t) * (source_len + 2), 1);
    size_t size = 0;
    size_t line = 1, column = 1;
    for (size_t i = (strncmp(src, "\xEF\xBB\xBF", 3) == 0 ? 3 : 0); i < source_len;) {
        char c = src[i];
        if (c == '\r') {
            if (i + 1 < source_len && src[i + 1] == '\n')
                i++;
            c = '\n';
        }
        if (c == '\\') {
            size_t j = i + 1;
            _Bool has_space = 0;
            while (j < source_len && (src[j] == ' ' || src[j] == '\t')) {
                j++;
                has_space = 1;
            }
            char n = (j < source_len) ? src[j] : '\0';
            _Bool newline = 0;
            if (n == '\n') {
                j++;
                newline = 1;
            } else if (n == '\r') {
                j++;
                if (j < source_len && src[j] == '\n')
                    j++;
                newline = 1;
            }
            if (newline) {
                if (has_space)
                    fprintf(stderr, "[Syntax Warning] at %s:%zu:%zu: Backslash and newline separated by space\n", lexer->filename, line, column);
                line++;
                column = 1;
                i = j;
                continue;
            }
        }
        buffer[size] = c;
        lexer->line_map[size] = line;
        lexer->column_map[size] = column;
        size++;
        if (c == '\n') {
            line++;
            column = 1;
        } else
            column++;
        i++;
    }
    if (size == 0 || buffer[size - 1] != '\n') {
        lexer->line_map[size] = line;
        lexer->column_map[size] = column;
        buffer[size++] = '\n';
        column = 1;
        line++;
    }
    buffer[size] = '\0';
    lexer->line_map[size] = line;
    lexer->column_map[size] = column;
    lexer->source_code = buffer;
    lexer->length = size;
}
ppLexer *create_pp_lexer(string filename, string source_code) {
    ppLexer *lexer = (ppLexer *)alloc_memory(sizeof(ppLexer), 1);
    if (source_code == ((void *)0)) {
        fprintf(stderr, "[Preprocessor Error] at <create_pp_lexer>: Failed to create ppLexer, source_code is NULL\n");
        return ((void *)0);
    }
    lexer->source_code = ((void *)0);
    lexer->length = 0;
    lexer->pos = 0;
    lexer->filename = filename;
    lexer->pp_tokens = list_create(_Generic((ppToken *)0, string: LIST_TYPE_string, ppToken *: LIST_TYPE_ppToken, ppMacro *: LIST_TYPE_ppMacro, ppCondFrame *: LIST_TYPE_ppCondFrame, List_ppToken *: LIST_TYPE_List_ppToken, Token *: LIST_TYPE_Token, AST_ExternDecl *: LIST_TYPE_AST_ExternDecl, AST_DeclSpec *: LIST_TYPE_AST_DeclSpec, AST_InitDecl *: LIST_TYPE_AST_InitDecl, AST_ParamDecl *: LIST_TYPE_AST_ParamDecl, AST_StructDecl *: LIST_TYPE_AST_StructDecl, AST_Enumerator *: LIST_TYPE_AST_Enumerator, AST_InitializerItem *: LIST_TYPE_AST_InitializerItem, AST_Designator *: LIST_TYPE_AST_Designator, AST_StructDeclarator *: LIST_TYPE_AST_StructDeclarator, AST_DeclStmt *: LIST_TYPE_AST_DeclStmt, AST_AssignmentExpression *: LIST_TYPE_AST_AssignmentExpression, AST_GenericAssociation *: LIST_TYPE_AST_GenericAssociation, AST_TypeName *: LIST_TYPE_AST_TypeName, AST_Symbol *: LIST_TYPE_AST_Symbol, IR_Symbol *: LIST_TYPE_IR_Symbol, IR_Initializer *: LIST_TYPE_IR_Initializer, IR_Statement *: LIST_TYPE_IR_Statement, IR_Param *: LIST_TYPE_IR_Param, IR_ExternDecl *: LIST_TYPE_IR_ExternDecl, IR_EnumItem *: LIST_TYPE_IR_EnumItem, IR_StructUnionDecl *: LIST_TYPE_IR_StructUnionDecl, IR_Decl *: LIST_TYPE_IR_Decl, IR_Expression *: LIST_TYPE_IR_Expression, IR_Type *: LIST_TYPE_IR_Type));
    lexer->line_map = ((void *)0);
    lexer->column_map = ((void *)0);
    lexer->include_state = 0;
    lexer->pending_space = 0;
    lexer->line_start = 1;
    lexer->output_error = 1;
    normalize(lexer, source_code);
    return lexer;
}
_Bool pp_lexer(ppLexer *lexer) {
    _Bool lexer_error = 0;
    while (1) {
        char c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
        if (c == '\0') {
            add_pp_token(lexer, PP_EOF, ((void *)0), lexer->length);
            return lexer_error;
        } else if (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f') {
            if (c == '\n')
                add_pp_token(lexer, PP_NEWLINE, ((void *)0), lexer->pos - 1);
            else
                lexer->pending_space = 1;
        } else if ((((c) >= 'a' && (c) <= 'z') || ((c) >= 'A' && (c) <= 'Z')) || c == '_') {
            size_t start = lexer->pos - 1;
            do {
                c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
            } while ((((c) >= 'a' && (c) <= 'z') || ((c) >= 'A' && (c) <= 'Z')) || ((c) >= '0' && (c) <= '9') || c == '_');
            if (lexer->pos > 0)
                lexer->pos -= 1;
            add_pp_token(lexer, PP_IDENTIFIER, create_string(&lexer->source_code[start], ((lexer->pos) < (lexer->length) ? (lexer->pos) : (lexer->length)) - start), start);
        } else if (((c) >= '0' && (c) <= '9') || (((((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos])) >= '0' && (((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos])) <= '9') && (c == '.'))) {
            size_t start = lexer->pos - 1;
            char p = '\0';
            c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
            while (((c) >= '0' && (c) <= '9') || (((c) >= 'a' && (c) <= 'z') || ((c) >= 'A' && (c) <= 'Z')) || c == '_' || c == '.') {
                p = c;
                c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                if (p == 'e' || p == 'E' || p == 'p' || p == 'P') {
                    if (c == '+' || c == '-') {
                        p = c;
                        c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                    }
                }
            }
            if (lexer->pos > 0)
                lexer->pos -= 1;
            add_pp_token(lexer, PP_NUMBER, create_string(&lexer->source_code[start], ((lexer->pos) < (lexer->length) ? (lexer->pos) : (lexer->length)) - start), start);
        } else if (c == '"') {
            _Bool is_header_name = (lexer->include_state == 2);
            size_t start = lexer->pos - 1;
            _Bool error = 0;
            do {
                c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                if (c == '\\' && !is_header_name && ((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) != '\0' && ((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) != '\n')
                    ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                if (c == '\0' || c == '\n') {
                    error = 1;
                    if (c == '\n')
                        if (lexer->pos > 0)
                            lexer->pos -= 1;
                    break;
                }
            } while (c != '"');
            add_pp_token(lexer, error ? PP_OTHER : (is_header_name ? PP_HEADER_NAME : PP_STRING), create_string(&lexer->source_code[start], ((lexer->pos) < (lexer->length) ? (lexer->pos) : (lexer->length)) - start), start);
        } else if (c == '\'') {
            size_t start = lexer->pos - 1;
            _Bool error = 0;
            do {
                c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                if (c == '\\' && ((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) != '\0' && ((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) != '\n')
                    ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                if (c == '\0' || c == '\n') {
                    error = 1;
                    if (c == '\n')
                        if (lexer->pos > 0)
                            lexer->pos -= 1;
                    break;
                }
            } while (c != '\'');
            add_pp_token(lexer, error ? PP_OTHER : PP_CHAR, create_string(&lexer->source_code[start], ((lexer->pos) < (lexer->length) ? (lexer->pos) : (lexer->length)) - start), start);
        } else if (c == '/') {
            size_t start = lexer->pos - 1;
            c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
            if (c == '/') {
                do {
                    c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                } while (c != '\n' && c != '\0');
                lexer->pending_space = 1;
                if (lexer->pos > 0)
                    lexer->pos -= 1;
            } else if (c == '*') {
                while (1) {
                    c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                    if (c == '\0') {
                        if (lexer->output_error)
                            fprintf(stderr, "[Syntax Error] at %s:%zu:%zu: Unterminated comment\n", lexer->filename, ((start >= lexer->length) ? lexer->line_map[lexer->length] : lexer->line_map[start]), ((start >= lexer->length) ? lexer->column_map[lexer->length] : lexer->column_map[start]));
                        lexer_error = 1;
                        break;
                    } else if (c == '*') {
                        c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                        if (c == '/')
                            break;
                        if (lexer->pos > 0)
                            lexer->pos -= 1;
                    }
                }
                lexer->pending_space = 1;
            } else if (c == '=')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_DIV_ASSIGN, start);
            else {
                if (lexer->pos > 0)
                    lexer->pos -= 1;
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_DIV, start);
            }
        } else if (c == '-') {
            c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
            if (c == '-')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_DECREMENT, lexer->pos - 2);
            else if (c == '=')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_SUB_ASSIGN, lexer->pos - 2);
            else if (c == '>')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_ARROW, lexer->pos - 2);
            else {
                if (lexer->pos > 0)
                    lexer->pos -= 1;
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_SUB, lexer->pos - 1);
            }
        } else if (c == '!') {
            if (((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) == '=') {
                c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_NE, lexer->pos - 2);
            } else
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_LOGICAL_NOT, lexer->pos - 1);
        } else if (c == '*') {
            if (((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) == '=') {
                c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_MUL_ASSIGN, lexer->pos - 2);
            } else
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_MUL, lexer->pos - 1);
        } else if (c == '.') {
            c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
            if (c == '.' && ((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) == '.') {
                ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_ELLIPSIS, lexer->pos - 3);
            } else {
                if (lexer->pos > 0)
                    lexer->pos -= 1;
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_DOT, lexer->pos - 1);
            }
        } else if (c == '&') {
            c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
            if (c == '&')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_LOGICAL_AND, lexer->pos - 2);
            else if (c == '=')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_AND_ASSIGN, lexer->pos - 2);
            else {
                if (lexer->pos > 0)
                    lexer->pos -= 1;
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_BITWISE_AND, lexer->pos - 1);
            }
        } else if (c == '%') {
            if (((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) == '=') {
                ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_MOD_ASSIGN, lexer->pos - 2);
            } else
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_MOD, lexer->pos - 1);
        } else if (c == '^') {
            if (((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) == '=') {
                ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_XOR_ASSIGN, lexer->pos - 2);
            } else
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_XOR, lexer->pos - 1);
        } else if (c == '=') {
            if (((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) == '=') {
                ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_EQ, lexer->pos - 2);
            } else
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_ASSIGN, lexer->pos - 1);
        } else if (c == '+') {
            c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
            if (c == '+')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_INCREMENT, lexer->pos - 2);
            else if (c == '=')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_ADD_ASSIGN, lexer->pos - 2);
            else {
                if (lexer->pos > 0)
                    lexer->pos -= 1;
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_ADD, lexer->pos - 1);
            }
        } else if (c == '<') {
            if (lexer->include_state == 2) {
                size_t start = lexer->pos - 1;
                while (1) {
                    c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                    if (c == '\0' || c == '\n') {
                        if (c == '\n')
                            if (lexer->pos > 0)
                                lexer->pos -= 1;
                        add_pp_token(lexer, PP_OTHER, create_string(&lexer->source_code[start], ((lexer->pos) < (lexer->length) ? (lexer->pos) : (lexer->length)) - start), start);
                        break;
                    } else if (c == '>') {
                        add_pp_token(lexer, PP_HEADER_NAME, create_string(&lexer->source_code[start], ((lexer->pos) < (lexer->length) ? (lexer->pos) : (lexer->length)) - start), start);
                        break;
                    }
                }
                continue;
            }
            c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
            if (c == '=')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_LE, lexer->pos - 2);
            else if (c == '<') {
                if (((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) == '=') {
                    c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                    add_pp_token(lexer, PP_SYMBOL, SYMBOL_L_SHIFT_ASSIGN, lexer->pos - 3);
                } else
                    add_pp_token(lexer, PP_SYMBOL, SYMBOL_L_SHIFT, lexer->pos - 2);
            } else {
                if (lexer->pos > 0)
                    lexer->pos -= 1;
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_LT, lexer->pos - 1);
            }
        } else if (c == '>') {
            c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
            if (c == '=')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_GE, lexer->pos - 2);
            else if (c == '>') {
                if (((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) == '=') {
                    c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                    add_pp_token(lexer, PP_SYMBOL, SYMBOL_R_SHIFT_ASSIGN, lexer->pos - 3);
                } else
                    add_pp_token(lexer, PP_SYMBOL, SYMBOL_R_SHIFT, lexer->pos - 2);
            } else {
                if (lexer->pos > 0)
                    lexer->pos -= 1;
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_GT, lexer->pos - 1);
            }
        } else if (c == '|') {
            c = ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
            if (c == '|')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_LOGICAL_OR, lexer->pos - 2);
            else if (c == '=')
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_OR_ASSIGN, lexer->pos - 2);
            else {
                if (lexer->pos > 0)
                    lexer->pos -= 1;
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_BITWISE_OR, lexer->pos - 1);
            }
        } else if (c == ',')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_COMMA, lexer->pos - 1);
        else if (c == ';')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_SEMICOLON, lexer->pos - 1);
        else if (c == ':')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_COLON, lexer->pos - 1);
        else if (c == '?')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_QUESTION, lexer->pos - 1);
        else if (c == '(')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_L_PARENTHESIS, lexer->pos - 1);
        else if (c == ')')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_R_PARENTHESIS, lexer->pos - 1);
        else if (c == '[')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_L_BRACKET, lexer->pos - 1);
        else if (c == ']')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_R_BRACKET, lexer->pos - 1);
        else if (c == '{')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_L_BRACE, lexer->pos - 1);
        else if (c == '}')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_R_BRACE, lexer->pos - 1);
        else if (c == '~')
            add_pp_token(lexer, PP_SYMBOL, SYMBOL_BITWISE_NOT, lexer->pos - 1);
        else if (c == '#') {
            if (((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos]) == '#') {
                ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1]);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_DOUBLE_HASH, lexer->pos - 2);
            } else
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_HASH, lexer->pos - 1);
        } else
            add_pp_token(lexer, PP_OTHER, create_string(&lexer->source_code[lexer->pos - 1], 1), lexer->pos - 1);
    }
}
ppToken *pp_peek(ppContext *ctx) {
    if (ctx == ((void *)0))
        return ((void *)0);
    if (ctx->current == ((void *)0) || ctx->current->data == ((void *)0))
        return create_pp_token(PP_EOF, ((void *)0), ctx->lexer, ctx->lexer->length);
    return (ppToken *)ctx->current->data;
}
ppToken *pp_get(ppContext *ctx) {
    if (ctx == ((void *)0))
        return ((void *)0);
    if (ctx->current == ((void *)0) || ctx->current->data == ((void *)0))
        return create_pp_token(PP_EOF, ((void *)0), ctx->lexer, ctx->lexer->length);
    ppToken *t = (ppToken *)ctx->current->data;
    ctx->current = ctx->current->next;
    return t;
}
static _Bool has_error = 0;
static _Bool expect_token(ppContext *ctx, char *message, size_t line, size_t column, ppTokenType type, string value) {
    ppToken *t = pp_peek(ctx);
    if (((t) == ((void *)0) || (t)->type == PP_EOF) || t->type != type || (value != ((void *)0) && t->value != value)) {
        fprintf(stderr, "[Preprocess Error] at %s:%zu:%zu: %s\n", (has_error = 1, ctx->lexer->filename), line, column, message);
        return 0;
    }
    pp_get(ctx);
    return 1;
}
static Integer eval_number_literal(ppContext *ctx, ppToken *t) {
    ((void)(t != ((void *)0) && t->type == PP_NUMBER));
    TVStatus status;
    Integer literal = parse_literal_to_integer(t->value, &status);
    if (status == TV_OVERFLOW) {
        fprintf(stderr, "[Preprocess Warning] at %s:%zu:%zu: %s\n", ctx->lexer->filename, t->line, t->column, "Integer constant is too large");
        return integer_cast(literal, (sizeof(long long) * 8), strpbrk(t->value, "uU") != ((void *)0));
    } else if (status == TV_LITERAL_FORCED_UNSIGNED)
        fprintf(stderr, "[Preprocess Warning] at %s:%zu:%zu: %s\n", ctx->lexer->filename, t->line, t->column, "Integer constant is forced to be unsigned");
    else if (status == TV_INVALID_LITERAL) {
        parse_literal_to_float(t->value, &status);
        if (status != TV_INVALID_LITERAL)
            fprintf(stderr, "[Preprocess Error] at %s:%zu:%zu: %s\n", (has_error = 1, ctx->lexer->filename), t->line, t->column, "Floating constant in preprocessor expression");
        else
            fprintf(stderr, "[Preprocess Error] at %s:%zu:%zu: %s\n", (has_error = 1, ctx->lexer->filename), t->line, t->column, "Invalid integer constant");
        return intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
    } else if (status != TV_OK)
        ((void)(0));
    _Bool is_unsigned = strpbrk(t->value, "uU") != ((void *)0) || literal.value > (uint64_t)((~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(long long)) * 8)) >> 1);
    return integer_cast(literal, (sizeof(long long) * 8), is_unsigned);
}
typedef struct {
    ppContext *ctx;
    ppToken *t;
} ctx_for_report_escape;
static void report_escape(StringCharEscapeResult result, size_t pos, void *ctx_) {
    ctx_for_report_escape *c = ctx_;
    ppContext *ctx = c->ctx;
    ppToken *t = c->t;
    if (result == ESC_OK)
        return;
    if (((result) == ESC_NO_HEX_DIGITS || (result) == ESC_UCN_INCOMPLETE || (result) == ESC_UCN_INVALID || (result) == LITERAL_NOT_TERMINATED || (result) == CHAR_EMPTY))
        fprintf(stderr, "[Preprocess Error] at %s:%zu:%zu: %s\n", (has_error = 1, ctx->lexer->filename), t->line, t->column + pos, escape_message(result));
    else
        fprintf(stderr, "[Preprocess Warning] at %s:%zu:%zu: %s\n", ctx->lexer->filename, t->line, t->column + pos, escape_message(result));
}
static int eval_char_literal(ppContext *ctx, ppToken *t) {
    ((void)(t != ((void *)0) && t->type == PP_CHAR));
    _Bool error = 0;
    int literal = decode_char_literal(t->value, &error, report_escape, (void *)&(ctx_for_report_escape){.ctx = ctx, .t = t});
    if (error)
        return 0;
    return literal;
}
static Integer eval_conditional_expr(ppContext *ctx, _Bool skip);
static Integer eval_unary_expr(ppContext *ctx, _Bool skip) {
    ppToken *t = pp_peek(ctx);
    if (((t) == ((void *)0) || (t)->type == PP_EOF) || t->type == PP_NEWLINE) {
        fprintf(stderr, "[Preprocess Error] at %s:%zu:%zu: %s\n", (has_error = 1, ctx->lexer->filename), t == ((void *)0) ? 0 : t->line, t == ((void *)0) ? 0 : t->column, "Expected primary expression");
        return intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
    } else if (t->type == PP_IDENTIFIER && t->value == P_DEFINED) {
        pp_get(ctx);
        t = pp_peek(ctx);
        _Bool has_parens = 0;
        if (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && t->value == SYMBOL_L_PARENTHESIS) {
            has_parens = 1;
            pp_get(ctx);
        }
        ppToken *name_token = pp_peek(ctx);
        if (!expect_token(ctx, "Expected identifier after defined", name_token->line, name_token->column, PP_IDENTIFIER, ((void *)0)))
            return intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
        if (has_parens) {
            if (!expect_token(ctx, "Expected ) after defined(identifier)", name_token->line, name_token->column, PP_SYMBOL, SYMBOL_R_PARENTHESIS))
                return intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
        }
        if (name_token->value == P_LINE_ || name_token->value == P_FILE_ || find_macro(ctx, name_token->value) != ((void *)0))
            return intmax_to_integer((1), (sizeof(long long) * 8), ((void *)0));
        return intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
    } else if (t->type == PP_SYMBOL && (t->value == SYMBOL_ADD || t->value == SYMBOL_SUB || t->value == SYMBOL_BITWISE_NOT || t->value == SYMBOL_LOGICAL_NOT)) {
        pp_get(ctx);
        Integer operand = eval_unary_expr(ctx, skip);
        if (t->value == SYMBOL_ADD)
            return operand;
        else if (t->value == SYMBOL_SUB) {
            TVStatus status;
            operand = integer_neg(operand, &status);
            do {
                if ((status) == TV_OVERFLOW && !(skip))
                    fprintf(stderr, "[Preprocess Warning] at %s:%zu:%zu: %s\n", ctx->lexer->filename, (t)->line, (t)->column, "Integer constant expression overflow");
            } while (0);
            return operand;
        } else if (t->value == SYMBOL_BITWISE_NOT)
            return integer_not(operand);
        else
            return (!integer_is_zero((operand))) ? intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0)) : intmax_to_integer((1), (sizeof(long long) * 8), ((void *)0));
    } else if (t->type == PP_IDENTIFIER && t->value == P_PRAGMA_) {
        pp_get(ctx);
        if (expect_token(ctx, "Expected ( after _Pragma", t->line, t->column, PP_SYMBOL, SYMBOL_L_PARENTHESIS))
            if (expect_token(ctx, "Expected string literal after _Pragma(", t->line, t->column, PP_STRING, ((void *)0)))
                expect_token(ctx, "Expected ) after _Pragma(string)", t->line, t->column, PP_SYMBOL, SYMBOL_R_PARENTHESIS);
        return intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
    } else if (t->type == PP_IDENTIFIER) {
        pp_get(ctx);
        if (expand_macro(ctx, t))
            return eval_unary_expr(ctx, skip);
        return intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
    } else if (t->type == PP_NUMBER) {
        t = pp_get(ctx);
        return eval_number_literal(ctx, t);
    } else if (t->type == PP_CHAR) {
        t = pp_get(ctx);
        return intmax_to_integer(((intmax_t)eval_char_literal(ctx, t)), (sizeof(long long) * 8), ((void *)0));
    } else if (t->type == PP_SYMBOL && t->value == SYMBOL_L_PARENTHESIS) {
        t = pp_get(ctx);
        Integer result = eval_conditional_expr(ctx, skip);
        t = pp_peek(ctx);
        if (!expect_token(ctx, "Expected ) after expression", t->line, t->column, PP_SYMBOL, SYMBOL_R_PARENTHESIS))
            return intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
        return result;
    } else {
        fprintf(stderr, "[Preprocess Error] at %s:%zu:%zu: %s\n", (has_error = 1, ctx->lexer->filename), t->line, t->column, "Expected primary expression");
        return intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
    }
}
static Integer eval_multiplicative_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_unary_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    while (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && (t->value == SYMBOL_MUL || t->value == SYMBOL_DIV || t->value == SYMBOL_MOD)) {
        t = pp_get(ctx);
        Integer right = eval_unary_expr(ctx, skip);
        do {
            if ((result).is_unsigned != (right).is_unsigned) {
                (result) = integer_cast((result), (sizeof(long long) * 8), 1);
                (right) = integer_cast((right), (sizeof(long long) * 8), 1);
            }
        } while (0);
        if (t->value == SYMBOL_MUL) {
            TVStatus status;
            result = integer_mul(result, right, &status);
            do {
                if ((status) == TV_OVERFLOW && !(skip))
                    fprintf(stderr, "[Preprocess Warning] at %s:%zu:%zu: %s\n", ctx->lexer->filename, (t)->line, (t)->column, "Integer constant expression overflow");
            } while (0);
        } else {
            TVStatus status;
            if (t->value == SYMBOL_DIV)
                result = integer_div(result, right, &status);
            else
                result = integer_mod(result, right, &status);
            if (status == TV_DIV_BY_ZERO) {
                if (!skip)
                    fprintf(stderr, "[Preprocess Error] at %s:%zu:%zu: %s\n", (has_error = 1, ctx->lexer->filename), t->line, t->column, t->value == SYMBOL_DIV ? "Division by zero" : "Modulo by zero");
            } else
                do {
                    if ((status) == TV_OVERFLOW && !(skip))
                        fprintf(stderr, "[Preprocess Warning] at %s:%zu:%zu: %s\n", ctx->lexer->filename, (t)->line, (t)->column, "Integer constant expression overflow");
                } while (0);
        }
        t = pp_peek(ctx);
    }
    return result;
}
static Integer eval_additive_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_multiplicative_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    while (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && (t->value == SYMBOL_ADD || t->value == SYMBOL_SUB)) {
        t = pp_get(ctx);
        Integer right = eval_multiplicative_expr(ctx, skip);
        do {
            if ((result).is_unsigned != (right).is_unsigned) {
                (result) = integer_cast((result), (sizeof(long long) * 8), 1);
                (right) = integer_cast((right), (sizeof(long long) * 8), 1);
            }
        } while (0);
        TVStatus status;
        if (t->value == SYMBOL_ADD)
            result = integer_add(result, right, &status);
        else
            result = integer_sub(result, right, &status);
        do {
            if ((status) == TV_OVERFLOW && !(skip))
                fprintf(stderr, "[Preprocess Warning] at %s:%zu:%zu: %s\n", ctx->lexer->filename, (t)->line, (t)->column, "Integer constant expression overflow");
        } while (0);
        t = pp_peek(ctx);
    }
    return result;
}
static Integer eval_shift_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_additive_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    while (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && (t->value == SYMBOL_L_SHIFT || t->value == SYMBOL_R_SHIFT)) {
        t = pp_get(ctx);
        Integer right = eval_additive_expr(ctx, skip);
        TVStatus status;
        if (t->value == SYMBOL_L_SHIFT)
            result = integer_shl(result, right, &status);
        else
            result = integer_shr(result, right, &status);
        if (status == TV_SHIFT_NEGATIVE || status == TV_SHIFT_TOO_LARGE) {
            if (!skip)
                fprintf(stderr, "[Preprocess Warning] at %s:%zu:%zu: %s\n", ctx->lexer->filename, t->line, t->column, status == TV_SHIFT_NEGATIVE ? "Negative shift count" : "Shift count too large");
        } else
            do {
                if ((status) == TV_OVERFLOW && !(skip))
                    fprintf(stderr, "[Preprocess Warning] at %s:%zu:%zu: %s\n", ctx->lexer->filename, (t)->line, (t)->column, "Integer constant expression overflow");
            } while (0);
        t = pp_peek(ctx);
    }
    return result;
}
static Integer eval_relational_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_shift_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    while (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && (t->value == SYMBOL_LT || t->value == SYMBOL_GT || t->value == SYMBOL_LE || t->value == SYMBOL_GE)) {
        t = pp_get(ctx);
        Integer right = eval_shift_expr(ctx, skip);
        do {
            if ((result).is_unsigned != (right).is_unsigned) {
                (result) = integer_cast((result), (sizeof(long long) * 8), 1);
                (right) = integer_cast((right), (sizeof(long long) * 8), 1);
            }
        } while (0);
        TVCompare cmp = integer_cmp(result, right);
        _Bool b;
        if (t->value == SYMBOL_LT)
            b = cmp == TV_LESS;
        else if (t->value == SYMBOL_GT)
            b = cmp == TV_GREATER;
        else if (t->value == SYMBOL_LE)
            b = cmp != TV_GREATER;
        else
            b = cmp != TV_LESS;
        result = b ? intmax_to_integer((1), (sizeof(long long) * 8), ((void *)0)) : intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
        t = pp_peek(ctx);
    }
    return result;
}
static Integer eval_equality_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_relational_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    while (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && (t->value == SYMBOL_EQ || t->value == SYMBOL_NE)) {
        t = pp_get(ctx);
        Integer right = eval_relational_expr(ctx, skip);
        do {
            if ((result).is_unsigned != (right).is_unsigned) {
                (result) = integer_cast((result), (sizeof(long long) * 8), 1);
                (right) = integer_cast((right), (sizeof(long long) * 8), 1);
            }
        } while (0);
        _Bool eq = integer_cmp(result, right) == TV_EQUAL;
        result = ((t->value == SYMBOL_EQ) == eq) ? intmax_to_integer((1), (sizeof(long long) * 8), ((void *)0)) : intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
        t = pp_peek(ctx);
    }
    return result;
}
static Integer eval_and_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_equality_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    while (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && t->value == SYMBOL_BITWISE_AND) {
        pp_get(ctx);
        Integer right = eval_equality_expr(ctx, skip);
        do {
            if ((result).is_unsigned != (right).is_unsigned) {
                (result) = integer_cast((result), (sizeof(long long) * 8), 1);
                (right) = integer_cast((right), (sizeof(long long) * 8), 1);
            }
        } while (0);
        result = integer_and(result, right);
        t = pp_peek(ctx);
    }
    return result;
}
static Integer eval_exclusive_or_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_and_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    while (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && t->value == SYMBOL_XOR) {
        pp_get(ctx);
        Integer right = eval_and_expr(ctx, skip);
        do {
            if ((result).is_unsigned != (right).is_unsigned) {
                (result) = integer_cast((result), (sizeof(long long) * 8), 1);
                (right) = integer_cast((right), (sizeof(long long) * 8), 1);
            }
        } while (0);
        result = integer_xor(result, right);
        t = pp_peek(ctx);
    }
    return result;
}
static Integer eval_inclusive_or_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_exclusive_or_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    while (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && t->value == SYMBOL_BITWISE_OR) {
        pp_get(ctx);
        Integer right = eval_exclusive_or_expr(ctx, skip);
        do {
            if ((result).is_unsigned != (right).is_unsigned) {
                (result) = integer_cast((result), (sizeof(long long) * 8), 1);
                (right) = integer_cast((right), (sizeof(long long) * 8), 1);
            }
        } while (0);
        result = integer_or(result, right);
        t = pp_peek(ctx);
    }
    return result;
}
static Integer eval_logic_and_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_inclusive_or_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    while (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && t->value == SYMBOL_LOGICAL_AND) {
        pp_get(ctx);
        if ((!integer_is_zero((result))))
            result = intmax_to_integer(((!integer_is_zero((eval_inclusive_or_expr(ctx, skip)))) ? 1 : 0), (sizeof(long long) * 8), ((void *)0));
        else {
            eval_inclusive_or_expr(ctx, 1);
            result = intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
        }
        t = pp_peek(ctx);
    }
    return result;
}
static Integer eval_logic_or_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_logic_and_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    while (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && t->value == SYMBOL_LOGICAL_OR) {
        pp_get(ctx);
        if (!(!integer_is_zero((result))))
            result = intmax_to_integer(((!integer_is_zero((eval_logic_and_expr(ctx, skip)))) ? 1 : 0), (sizeof(long long) * 8), ((void *)0));
        else {
            eval_logic_and_expr(ctx, 1);
            result = intmax_to_integer((1), (sizeof(long long) * 8), ((void *)0));
        }
        t = pp_peek(ctx);
    }
    return result;
}
static Integer eval_conditional_expr(ppContext *ctx, _Bool skip) {
    Integer result = eval_logic_or_expr(ctx, skip);
    ppToken *t = pp_peek(ctx);
    if (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type == PP_SYMBOL && t->value == SYMBOL_QUESTION) {
        pp_get(ctx);
        Integer skipped = integer_cast(intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0)), (sizeof(long long) * 8), result.is_unsigned);
        if ((!integer_is_zero((result)))) {
            result = eval_conditional_expr(ctx, skip);
            t = pp_peek(ctx);
            if (!expect_token(ctx, "Expected : in conditional expression", t->line, t->column, PP_SYMBOL, SYMBOL_COLON))
                result = intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
            else
                skipped = eval_conditional_expr(ctx, 1);
        } else {
            skipped = eval_conditional_expr(ctx, 1);
            t = pp_peek(ctx);
            if (!expect_token(ctx, "Expected : in conditional expression", t->line, t->column, PP_SYMBOL, SYMBOL_COLON))
                result = intmax_to_integer((0), (sizeof(long long) * 8), ((void *)0));
            else
                result = eval_conditional_expr(ctx, skip);
        }
        if (skipped.is_unsigned && !result.is_unsigned)
            result = integer_cast(result, (sizeof(long long) * 8), 1);
    }
    return result;
}
_Bool eval_conditional(ppContext *ctx, _Bool *eval_error) {
    has_error = 0;
    _Bool result = (!integer_is_zero((eval_conditional_expr(ctx, 0))));
    ppToken *t = pp_peek(ctx);
    if (!((t) == ((void *)0) || (t)->type == PP_EOF) && t->type != PP_NEWLINE)
        fprintf(stderr, "[Preprocess Error] at %s:%zu:%zu: %s\n", (has_error = 1, ctx->lexer->filename), t->line, t->column, "Unexpected token after conditional expression");
    if (has_error) {
        *eval_error = 1;
        return 0;
    }
    return result;
}
