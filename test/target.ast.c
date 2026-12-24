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
int isinf(long double x);
int isnan(long double x);
int signbit(long double x);
long double fabsl(long double x);
long double frexpl(long double x, int *exp);
long double ldexpl(long double x, int exp);
long double copysignl(long double x, long double y);
long double nanl(const char *tag);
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
int hex_digit_value(char c) {
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}
static const uint64_t one_u64 = 1;
static IntegerSourceType default_source_type(uint8_t count_of_bits, _Bool is_unsigned) {
    if (count_of_bits <= sizeof(char) * 8)
        return is_unsigned ? SOURCE_TYPE_UNSIGNED_CHAR : SOURCE_TYPE_SIGNED_CHAR;
    if (count_of_bits <= sizeof(short) * 8)
        return is_unsigned ? SOURCE_TYPE_UNSIGNED_SHORT : SOURCE_TYPE_SHORT;
    if (count_of_bits <= sizeof(int) * 8)
        return is_unsigned ? SOURCE_TYPE_UNSIGNED_INT : SOURCE_TYPE_INT;
    if (count_of_bits <= sizeof(long) * 8)
        return is_unsigned ? SOURCE_TYPE_UNSIGNED_LONG : SOURCE_TYPE_LONG;
    return is_unsigned ? SOURCE_TYPE_UNSIGNED_LONG_LONG : SOURCE_TYPE_LONG_LONG;
}
static Integer normalize_integer(Integer a, _Bool *changed) {
    ((void)((a).count_of_bits >= 1 && (a).count_of_bits <= 64));
    uint64_t old = a.value;
    uint64_t mask = a.count_of_bits == 64 ? 18446744073709551615ULL : (one_u64 << a.count_of_bits) - 1;
    uint64_t sign = one_u64 << (a.count_of_bits - 1);
    a.value &= mask;
    if (!a.is_unsigned && (a.value & sign) != 0)
        a.value |= ~mask;
    if (changed != ((void *)0))
        *changed = a.value != old;
    return a;
}
Integer uintmax_to_integer(uintmax_t v, uint8_t count_of_bits, TVStatus *status) {
    ((void)(count_of_bits >= 1 && count_of_bits <= 64));
    if (v > 18446744073709551615ULL) {
        if (status)
            *status = TV_OVERFLOW;
        return (Integer){.value = 0, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, 1), .is_unsigned = 1};
    }
    _Bool changed = 0;
    Integer r = normalize_integer((Integer){.value = v, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, 1), .is_unsigned = 1}, &changed);
    if (status)
        *status = changed ? TV_OVERFLOW : TV_OK;
    return r;
}
Integer intmax_to_integer(intmax_t v, uint8_t count_of_bits, TVStatus *status) {
    ((void)(count_of_bits >= 1 && count_of_bits <= 64));
    if (v < (-9223372036854775807LL - 1) || v > 9223372036854775807LL) {
        if (status)
            *status = TV_OVERFLOW;
        return (Integer){.value = 0, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, 0), .is_unsigned = 0};
    }
    _Bool changed = 0;
    Integer r = normalize_integer((Integer){.value = (uint64_t)v, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, 0), .is_unsigned = 0}, &changed);
    if (status)
        *status = changed ? TV_OVERFLOW : TV_OK;
    return r;
}
uintmax_t integer_to_uintmax(Integer v, TVStatus *status) {
    ((void)((v).count_of_bits >= 1 && (v).count_of_bits <= 64));
    if (status)
        *status = TV_OK;
    if (!v.is_unsigned && v.value > (uint64_t)9223372036854775807LL) {
        if (status)
            *status = TV_OVERFLOW;
        return 0;
    }
    return (uintmax_t)v.value;
}
intmax_t integer_to_intmax(Integer v, TVStatus *status) {
    ((void)((v).count_of_bits >= 1 && (v).count_of_bits <= 64));
    if (status)
        *status = TV_OK;
    if (v.is_unsigned && v.value > (uint64_t)9223372036854775807LL) {
        if (status)
            *status = TV_OVERFLOW;
        return 0;
    }
    return (v.value <= (uint64_t)9223372036854775807LL ? (int64_t)v.value : -(int64_t)~v.value - 1);
}
Integer integer_add(Integer a, Integer b, TVStatus *status) {
    ((void)(a.count_of_bits >= 1 && a.count_of_bits <= 64 && a.count_of_bits == b.count_of_bits && a.is_unsigned == b.is_unsigned));
    _Bool changed = 0;
    Integer r = normalize_integer((Integer){.value = a.value + b.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, &changed);
    _Bool overflow = a.count_of_bits < 64 ? changed : (!a.is_unsigned && ((a.value >> 63) & 1) != 0) == (!b.is_unsigned && ((b.value >> 63) & 1) != 0) && (!r.is_unsigned && ((r.value >> 63) & 1) != 0) != (!a.is_unsigned && ((a.value >> 63) & 1) != 0);
    if (status)
        *status = (!a.is_unsigned && overflow) ? TV_OVERFLOW : TV_OK;
    return r;
}
Integer integer_sub(Integer a, Integer b, TVStatus *status) {
    ((void)(a.count_of_bits >= 1 && a.count_of_bits <= 64 && a.count_of_bits == b.count_of_bits && a.is_unsigned == b.is_unsigned));
    _Bool changed = 0;
    Integer r = normalize_integer((Integer){.value = a.value - b.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, &changed);
    _Bool overflow = a.count_of_bits < 64 ? changed : (!a.is_unsigned && ((a.value >> 63) & 1) != 0) != (!b.is_unsigned && ((b.value >> 63) & 1) != 0) && (!r.is_unsigned && ((r.value >> 63) & 1) != 0) != (!a.is_unsigned && ((a.value >> 63) & 1) != 0);
    if (status)
        *status = (!a.is_unsigned && overflow) ? TV_OVERFLOW : TV_OK;
    return r;
}
Integer integer_mul(Integer a, Integer b, TVStatus *status) {
    ((void)(a.count_of_bits >= 1 && a.count_of_bits <= 64 && a.count_of_bits == b.count_of_bits && a.is_unsigned == b.is_unsigned));
    Integer r = normalize_integer((Integer){.value = a.value * b.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
    _Bool overflow = 0;
    if (!a.is_unsigned) {
        uint64_t ma = (!a.is_unsigned && ((a.value >> 63) & 1) != 0) ? 0 - a.value : a.value;
        uint64_t mb = (!b.is_unsigned && ((b.value >> 63) & 1) != 0) ? 0 - b.value : b.value;
        _Bool neg = (!a.is_unsigned && ((a.value >> 63) & 1) != 0) != (!b.is_unsigned && ((b.value >> 63) & 1) != 0);
        uint64_t limit = (one_u64 << (a.count_of_bits - 1)) - (neg ? 0 : 1);
        overflow = ma != 0 && mb > limit / ma;
    }
    if (status)
        *status = overflow ? TV_OVERFLOW : TV_OK;
    return r;
}
Integer integer_div(Integer a, Integer b, TVStatus *status) {
    ((void)(a.count_of_bits >= 1 && a.count_of_bits <= 64 && a.count_of_bits == b.count_of_bits && a.is_unsigned == b.is_unsigned));
    if (b.value == 0) {
        if (status)
            *status = TV_DIV_BY_ZERO;
        return normalize_integer((Integer){.value = 0, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
    }
    if (status)
        *status = TV_OK;
    if (a.is_unsigned)
        return normalize_integer((Integer){.value = a.value / b.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
    if (a.value == ((uint64_t)-1 << (a.count_of_bits - 1)) && (b.value <= (uint64_t)9223372036854775807LL ? (int64_t)b.value : -(int64_t)~b.value - 1) == -1) {
        if (status)
            *status = TV_OVERFLOW;
        return a;
    }
    return normalize_integer((Integer){.value = (uint64_t)((a.value <= (uint64_t)9223372036854775807LL ? (int64_t)a.value : -(int64_t)~a.value - 1) / (b.value <= (uint64_t)9223372036854775807LL ? (int64_t)b.value : -(int64_t)~b.value - 1)), .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
}
Integer integer_mod(Integer a, Integer b, TVStatus *status) {
    ((void)(a.count_of_bits >= 1 && a.count_of_bits <= 64 && a.count_of_bits == b.count_of_bits && a.is_unsigned == b.is_unsigned));
    if (b.value == 0) {
        if (status)
            *status = TV_DIV_BY_ZERO;
        return normalize_integer((Integer){.value = 0, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
    }
    if (status)
        *status = TV_OK;
    if (a.is_unsigned)
        return normalize_integer((Integer){.value = a.value % b.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
    if (a.value == ((uint64_t)-1 << (a.count_of_bits - 1)) && (b.value <= (uint64_t)9223372036854775807LL ? (int64_t)b.value : -(int64_t)~b.value - 1) == -1) {
        if (status)
            *status = TV_OVERFLOW;
        return normalize_integer((Integer){.value = 0, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
    }
    return normalize_integer((Integer){.value = (uint64_t)((a.value <= (uint64_t)9223372036854775807LL ? (int64_t)a.value : -(int64_t)~a.value - 1) % (b.value <= (uint64_t)9223372036854775807LL ? (int64_t)b.value : -(int64_t)~b.value - 1)), .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
}
Integer integer_neg(Integer a, TVStatus *status) {
    ((void)((a).count_of_bits >= 1 && (a).count_of_bits <= 64));
    if (status)
        *status = !a.is_unsigned && a.value == ((uint64_t)-1 << (a.count_of_bits - 1)) ? TV_OVERFLOW : TV_OK;
    return normalize_integer((Integer){.value = 0 - a.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
}
Integer integer_and(Integer a, Integer b) {
    ((void)(a.count_of_bits >= 1 && a.count_of_bits <= 64 && a.count_of_bits == b.count_of_bits && a.is_unsigned == b.is_unsigned));
    return normalize_integer((Integer){.value = a.value & b.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
}
Integer integer_or(Integer a, Integer b) {
    ((void)(a.count_of_bits >= 1 && a.count_of_bits <= 64 && a.count_of_bits == b.count_of_bits && a.is_unsigned == b.is_unsigned));
    return normalize_integer((Integer){.value = a.value | b.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
}
Integer integer_xor(Integer a, Integer b) {
    ((void)(a.count_of_bits >= 1 && a.count_of_bits <= 64 && a.count_of_bits == b.count_of_bits && a.is_unsigned == b.is_unsigned));
    return normalize_integer((Integer){.value = a.value ^ b.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
}
Integer integer_not(Integer a) {
    ((void)((a).count_of_bits >= 1 && (a).count_of_bits <= 64));
    return normalize_integer((Integer){.value = ~a.value, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
}
Integer integer_shl(Integer a, Integer b, TVStatus *status) {
    ((void)((a).count_of_bits >= 1 && (a).count_of_bits <= 64));
    ((void)((b).count_of_bits >= 1 && (b).count_of_bits <= 64));
    if ((!b.is_unsigned && ((b.value >> 63) & 1) != 0) || b.value >= a.count_of_bits) {
        if (status)
            *status = (!b.is_unsigned && ((b.value >> 63) & 1) != 0) ? TV_SHIFT_NEGATIVE : TV_SHIFT_TOO_LARGE;
        return normalize_integer((Integer){.value = 0, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
    }
    unsigned n = (unsigned)b.value;
    uint64_t signed_max = (one_u64 << (a.count_of_bits - 1)) - 1;
    _Bool overflow = !a.is_unsigned && ((!a.is_unsigned && ((a.value >> 63) & 1) != 0) || a.value > (signed_max >> n));
    if (status)
        *status = overflow ? TV_OVERFLOW : TV_OK;
    return normalize_integer((Integer){.value = a.value << n, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
}
Integer integer_shr(Integer a, Integer b, TVStatus *status) {
    ((void)((a).count_of_bits >= 1 && (a).count_of_bits <= 64));
    ((void)((b).count_of_bits >= 1 && (b).count_of_bits <= 64));
    if ((!b.is_unsigned && ((b.value >> 63) & 1) != 0) || b.value >= a.count_of_bits) {
        if (status)
            *status = (!b.is_unsigned && ((b.value >> 63) & 1) != 0) ? TV_SHIFT_NEGATIVE : TV_SHIFT_TOO_LARGE;
        if (!(!b.is_unsigned && ((b.value >> 63) & 1) != 0) && (!a.is_unsigned && ((a.value >> 63) & 1) != 0))
            return normalize_integer((Integer){.value = 18446744073709551615ULL, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
        return normalize_integer((Integer){.value = 0, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
    }
    unsigned n = (unsigned)b.value;
    if (status)
        *status = TV_OK;
    if ((!a.is_unsigned && ((a.value >> 63) & 1) != 0))
        return normalize_integer((Integer){.value = ~(~a.value >> n), .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
    return normalize_integer((Integer){.value = a.value >> n, .count_of_bits = a.count_of_bits, .source_type = a.source_type, .is_unsigned = a.is_unsigned}, ((void *)0));
}
TVCompare integer_cmp(Integer a, Integer b) {
    ((void)(a.count_of_bits >= 1 && a.count_of_bits <= 64 && a.count_of_bits == b.count_of_bits && a.is_unsigned == b.is_unsigned));
    if (a.value == b.value)
        return TV_EQUAL;
    if (a.is_unsigned)
        return a.value < b.value ? TV_LESS : TV_GREATER;
    return (a.value <= (uint64_t)9223372036854775807LL ? (int64_t)a.value : -(int64_t)~a.value - 1) < (b.value <= (uint64_t)9223372036854775807LL ? (int64_t)b.value : -(int64_t)~b.value - 1) ? TV_LESS : TV_GREATER;
}
_Bool integer_is_zero(Integer a) {
    ((void)((a).count_of_bits >= 1 && (a).count_of_bits <= 64));
    return a.value == 0;
}
Integer integer_cast(Integer a, uint8_t count_of_bits, _Bool is_unsigned) {
    ((void)((a).count_of_bits >= 1 && (a).count_of_bits <= 64));
    return normalize_integer((Integer){.value = a.value, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, is_unsigned), .is_unsigned = is_unsigned}, ((void *)0));
}
static const int float_exp_bits[] = { [FLOAT_KIND_32] = 8, [FLOAT_KIND_64] = 11, [FLOAT_KIND_80] = 15, [FLOAT_KIND_128] = 15 };
static const int float_precision[] = { [FLOAT_KIND_32] = 24, [FLOAT_KIND_64] = 53, [FLOAT_KIND_80] = 64, [FLOAT_KIND_128] = 113 };
static const int float_bias[] = { [FLOAT_KIND_32] = 127, [FLOAT_KIND_64] = 1023, [FLOAT_KIND_80] = 16383, [FLOAT_KIND_128] = 16383 };
typedef struct {
    uint64_t hi, lo;
} U128;
static inline _Bool float_is_valid(Float a) {
    if (a.kind > FLOAT_KIND_128)
        return 0;
    if (a.flag != TV_FLOAT_NORMAL)
        return a.flag == TV_FLOAT_NAN || a.flag == TV_FLOAT_INF;
    int p = float_precision[a.kind];
    if (a.exp >= (1u << float_exp_bits[a.kind]) - 1)
        return 0;
    _Bool fits = p >= 64 ? (a.hi >> (p - 64)) == 0 : a.hi == 0 && (a.lo >> p) == 0;
    _Bool int_bit = p - 1 >= 64 ? ((a.hi >> (p - 1 - 64)) & 1) != 0 : ((a.lo >> (p - 1)) & 1) != 0;
    return fits && int_bit == (a.exp != 0);
}
static Float float_format(uint8_t count_of_bits) {
    Float r = { .lo = 0, .hi = 0, .flag = TV_FLOAT_NORMAL, .exp = 0, .sign = 0 };
    switch (count_of_bits) {
    case 32:
        r.kind = FLOAT_KIND_32;
        break;
    case 64:
        r.kind = FLOAT_KIND_64;
        break;
    case 80:
        r.kind = FLOAT_KIND_80;
        break;
    case 128:
        r.kind = FLOAT_KIND_128;
        break;
    default:
        ((void)(0));
        break;
    }
    if (count_of_bits == sizeof(float) * 8)
        r.source_type = SOURCE_TYPE_FLOAT;
    else if (count_of_bits == sizeof(double) * 8)
        r.source_type = SOURCE_TYPE_DOUBLE;
    else
        r.source_type = SOURCE_TYPE_LONG_DOUBLE;
    return r;
}
static int u128_len(U128 a) {
    int n = 0;
    for (uint64_t t = a.hi != 0 ? a.hi : a.lo; t != 0; t >>= 1)
        n++;
    return a.hi != 0 ? n + 64 : n;
}
static U128 u128_shl(U128 a, int n) {
    if (n == 0)
        return a;
    if (n >= 64)
        return (U128){.hi = a.lo << (n - 64), .lo = 0};
    return (U128){.hi = (a.hi << n) | (a.lo >> (64 - n)), .lo = a.lo << n};
}
static U128 u128_shr(U128 a, int n) {
    if (n >= 128)
        return (U128){.hi = 0, .lo = 0};
    if (n == 0)
        return a;
    if (n >= 64)
        return (U128){.hi = 0, .lo = a.hi >> (n - 64)};
    return (U128){.hi = a.hi >> n, .lo = (a.lo >> n) | (a.hi << (64 - n))};
}
static _Bool u128_low_nonzero(U128 a, int n) {
    if (n <= 0)
        return 0;
    if (n >= 128)
        return !(a.hi == 0 && a.lo == 0);
    if (n >= 64)
        return a.lo != 0 || (a.hi & (((one_u64) << (n - 64)) - 1)) != 0;
    return (a.lo & (((one_u64) << n) - 1)) != 0;
}
static U128 u128_add(U128 a, U128 b) {
    uint64_t lo = a.lo + b.lo;
    return (U128){.hi = a.hi + b.hi + (uint64_t)(lo < a.lo), .lo = lo};
}
static U128 u128_sub(U128 a, U128 b) {
    return (U128){.hi = a.hi - b.hi - (uint64_t)(a.lo < b.lo), .lo = a.lo - b.lo};
}
static int u128_cmp(U128 a, U128 b) {
    if (a.hi != b.hi)
        return a.hi < b.hi ? -1 : 1;
    if (a.lo != b.lo)
        return a.lo < b.lo ? -1 : 1;
    return 0;
}
static U128 u64_mul(uint64_t a, uint64_t b) {
    uint64_t a0 = a & 4294967295U, a1 = a >> 32, b0 = b & 4294967295U, b1 = b >> 32;
    uint64_t p00 = a0 * b0, p01 = a0 * b1, p10 = a1 * b0, p11 = a1 * b1;
    uint64_t mid = (p00 >> 32) + (p01 & 4294967295U) + (p10 & 4294967295U);
    return (U128){.hi = p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32), .lo = (mid << 32) | (p00 & 4294967295U)};
}
static U128 float_mant(Float a, int *e) {
    *e = (a.exp == 0 ? 1 : (int)a.exp) - float_bias[a.kind] - (float_precision[a.kind] - 1);
    return (U128){.hi = a.hi, .lo = a.lo};
}
static Float float_special(Float fmt, unsigned flag, _Bool sign) {
    fmt.lo = fmt.hi = 0;
    fmt.exp = 0;
    fmt.flag = flag;
    fmt.sign = sign;
    return fmt;
}
static Float float_pack(Float fmt, _Bool sign, U128 mant, int exp, _Bool sticky, TVStatus *status) {
    int p = float_precision[fmt.kind];
    int bias = float_bias[fmt.kind];
    int exp_max = (1 << float_exp_bits[fmt.kind]) - 1;
    Float r = float_special(fmt, TV_FLOAT_NORMAL, sign);
    if (status)
        *status = TV_OK;
    if ((mant.hi == 0 && mant.lo == 0))
        return r;
    int lead = exp + u128_len(mant) - 1;
    int q_min = (1 - bias) - (p - 1);
    int q = lead - (p - 1);
    if (q < q_min)
        q = q_min;
    U128 m;
    if (q > exp) {
        int shift = q - exp;
        m = u128_shr(mant, shift);
        _Bool round = (u128_shr(mant, shift - 1).lo & 1) != 0;
        _Bool rest = sticky || u128_low_nonzero(mant, shift - 1);
        if (round && (rest || (m.lo & 1) != 0))
            m = u128_add(m, (U128){.hi = 0, .lo = 1});
        if ((m.hi == 0 && m.lo == 0)) {
            if (status)
                *status = TV_FLOAT_UNDERFLOW;
            return r;
        }
        if (u128_len(m) > p) {
            m = u128_shr(m, 1);
            q++;
        }
    } else {
        ((void)(!sticky));
        m = u128_shl(mant, exp - q);
    }
    lead = q + u128_len(m) - 1;
    if (lead - q == p - 1) {
        if (lead + bias >= exp_max) {
            if (status)
                *status = TV_FLOAT_OUT_OF_RANGE;
            r.flag = TV_FLOAT_INF;
            return r;
        }
        r.exp = (uint16_t)(lead + bias);
    }
    r.hi = m.hi;
    r.lo = m.lo;
    ((void)(float_is_valid(r)));
    return r;
}
Float long_double_to_float(long double v, uint8_t count_of_bits, TVStatus *status) {
    Float fmt = float_format(count_of_bits);
    _Bool sign = signbit(v) != 0;
    if (isnan(v) || isinf(v)) {
        if (status)
            *status = TV_OK;
        return float_special(fmt, isnan(v) ? TV_FLOAT_NAN : TV_FLOAT_INF, sign);
    }
    int e = 0;
    long double m = ldexpl(frexpl(fabsl(v), &e), 64);
    uint64_t hi = (uint64_t)m;
    m = ldexpl(m - (long double)hi, 64);
    uint64_t lo = (uint64_t)m;
    _Bool sticky = m > (long double)lo;
    return float_pack(fmt, sign, (U128){.hi = hi, .lo = lo}, e - 128, sticky, status);
}
long double float_to_long_double(Float a, TVStatus *status) {
    ((void)(float_is_valid(a)));
    if (status)
        *status = TV_OK;
    if (a.flag == TV_FLOAT_NAN)
        return copysignl(nanl(""), a.sign ? -1.0L : 1.0L);
    Float f = float_cast(a, 64 <= 53 ? 64 : (64 <= 64 ? 80 : 128));
    if (f.flag == TV_FLOAT_INF) {
        if (status && a.flag != TV_FLOAT_INF)
            *status = TV_FLOAT_OUT_OF_RANGE;
        return a.sign ? -(1.0L / 0.0L) : (1.0L / 0.0L);
    }
    if (status && float_is_zero(f) && !float_is_zero(a))
        *status = TV_FLOAT_UNDERFLOW;
    int e;
    U128 m = float_mant(f, &e);
    long double r = ldexpl((long double)m.hi, e + 64) + ldexpl((long double)m.lo, e);
    return a.sign ? -r : r;
}
Float float_addsub(Float a, Float b, _Bool subtract) {
    ((void)(float_is_valid(a)));
    ((void)(float_is_valid(b)));
    ((void)(a.kind == b.kind));
    if (a.flag == TV_FLOAT_NAN)
        return a;
    if (b.flag == TV_FLOAT_NAN)
        return b;
    _Bool sa = a.sign, sb = b.sign != subtract;
    if (a.flag == TV_FLOAT_INF)
        return b.flag == TV_FLOAT_INF && sa != sb ? float_special(a, TV_FLOAT_NAN, 0) : a;
    if (b.flag == TV_FLOAT_INF)
        return float_special(b, TV_FLOAT_INF, sb);
    int ea, eb;
    U128 ma = float_mant(a, &ea), mb = float_mant(b, &eb);
    if ((ma.hi == 0 && ma.lo == 0) && (mb.hi == 0 && mb.lo == 0))
        return float_special(a, TV_FLOAT_NORMAL, sa && sb);
    if ((ma.hi == 0 && ma.lo == 0)) {
        b.sign = sb;
        return b;
    }
    if ((mb.hi == 0 && mb.lo == 0))
        return a;
    int ua = 126 - u128_len(ma), ub = 126 - u128_len(mb);
    ma = u128_shl(ma, ua);
    mb = u128_shl(mb, ub);
    ea -= ua;
    eb -= ub;
    if (eb > ea || (eb == ea && u128_cmp(mb, ma) > 0)) {
        U128 mc = ma;
        ma = mb;
        mb = mc;
        int ec = ea;
        ea = eb;
        eb = ec;
        _Bool sc = sa;
        sa = sb;
        sb = sc;
    }
    _Bool sticky = u128_low_nonzero(mb, ea - eb);
    mb = u128_shr(mb, ea - eb);
    U128 r;
    if (sa != sb) {
        r = u128_sub(ma, mb);
        if (sticky)
            r = u128_sub(r, (U128){.hi = 0, .lo = 1});
        if ((r.hi == 0 && r.lo == 0) && !sticky)
            return float_special(a, TV_FLOAT_NORMAL, 0);
    } else
        r = u128_add(ma, mb);
    return float_pack(a, sa, r, ea, sticky, ((void *)0));
}
Float float_mul(Float a, Float b) {
    ((void)(float_is_valid(a)));
    ((void)(float_is_valid(b)));
    ((void)(a.kind == b.kind));
    if (a.flag == TV_FLOAT_NAN)
        return a;
    if (b.flag == TV_FLOAT_NAN)
        return b;
    _Bool sign = a.sign != b.sign;
    _Bool za = float_is_zero(a), zb = float_is_zero(b);
    if (a.flag == TV_FLOAT_INF || b.flag == TV_FLOAT_INF) {
        if (za || zb)
            return float_special(a, TV_FLOAT_NAN, 0);
        return float_special(a, TV_FLOAT_INF, sign);
    }
    if (za || zb)
        return float_special(a, TV_FLOAT_NORMAL, sign);
    int ea, eb;
    U128 ma = float_mant(a, &ea), mb = float_mant(b, &eb);
    uint64_t w[4] = { 0 };
    U128 parts[4] = { u64_mul(ma.lo, mb.lo), u64_mul(ma.lo, mb.hi), u64_mul(ma.hi, mb.lo), u64_mul(ma.hi, mb.hi) };
    int at[4] = { 0, 1, 1, 2 };
    for (int k = 0; k < 4; k++) {
        uint64_t add[2] = { parts[k].lo, parts[k].hi };
        for (int j = 0; j < 2; j++)
            for (int i = at[k] + j; add[j] != 0 && i < 4; i++) {
                w[i] += add[j];
                add[j] = (uint64_t)(w[i] < add[j]);
            }
    }
    int len = w[3] != 0 ? 192 : 128;
    for (uint64_t t = w[len / 64]; t != 0; t >>= 1)
        len++;
    int s = len > 128 ? len - 128 : 0, k = s / 64, n = s % 64;
    U128 r = { .lo = w[k] >> n, .hi = w[k + 1] >> n };
    if (n != 0) {
        r.lo |= w[k + 1] << (64 - n);
        r.hi |= w[k + 2] << (64 - n);
    }
    _Bool sticky = (n != 0 && (w[k] & (((one_u64) << n) - 1)) != 0) || (k == 1 && w[0] != 0);
    return float_pack(a, sign, r, ea + eb + s, sticky, ((void *)0));
}
Float float_div(Float a, Float b) {
    ((void)(float_is_valid(a)));
    ((void)(float_is_valid(b)));
    ((void)(a.kind == b.kind));
    if (a.flag == TV_FLOAT_NAN)
        return a;
    if (b.flag == TV_FLOAT_NAN)
        return b;
    _Bool sign = a.sign != b.sign;
    _Bool za = float_is_zero(a), zb = float_is_zero(b);
    if (a.flag == TV_FLOAT_INF)
        return b.flag == TV_FLOAT_INF ? float_special(a, TV_FLOAT_NAN, 0) : float_special(a, TV_FLOAT_INF, sign);
    if (b.flag == TV_FLOAT_INF)
        return float_special(a, TV_FLOAT_NORMAL, sign);
    if (zb)
        return za ? float_special(a, TV_FLOAT_NAN, 0) : float_special(a, TV_FLOAT_INF, sign);
    if (za)
        return float_special(a, TV_FLOAT_NORMAL, sign);
    int ea, eb;
    U128 ma = float_mant(a, &ea), mb = float_mant(b, &eb);
    int ua = 113 - u128_len(ma), ub = 113 - u128_len(mb);
    ma = u128_shl(ma, ua);
    mb = u128_shl(mb, ub);
    ea -= ua;
    eb -= ub;
    int k = float_precision[a.kind] + 2;
    U128 q = { .hi = 0, .lo = 0 };
    for (int i = 0; i <= k; i++) {
        q = u128_shl(q, 1);
        if (u128_cmp(ma, mb) >= 0) {
            ma = u128_sub(ma, mb);
            q.lo |= 1;
        }
        ma = u128_shl(ma, 1);
    }
    return float_pack(a, sign, q, ea - eb - k, !(ma.hi == 0 && ma.lo == 0), ((void *)0));
}
Float float_neg(Float a) {
    ((void)(float_is_valid(a)));
    a.sign = !a.sign;
    return a;
}
TVCompare float_cmp(Float a, Float b) {
    ((void)(float_is_valid(a)));
    ((void)(float_is_valid(b)));
    ((void)(a.kind == b.kind));
    if (a.flag == TV_FLOAT_NAN || b.flag == TV_FLOAT_NAN)
        return TV_UNORDERED;
    _Bool za = float_is_zero(a), zb = float_is_zero(b);
    if (za && zb)
        return TV_EQUAL;
    _Bool na = a.sign && !za, nb = b.sign && !zb;
    if (na != nb)
        return na ? TV_LESS : TV_GREATER;
    int c;
    if (a.flag == TV_FLOAT_INF || b.flag == TV_FLOAT_INF) {
        if (a.flag == b.flag)
            c = 0;
        else
            c = a.flag == TV_FLOAT_INF ? 1 : -1;
    } else if (a.exp != b.exp)
        c = a.exp < b.exp ? -1 : 1;
    else
        c = u128_cmp((U128){.hi = a.hi, .lo = a.lo}, (U128){.hi = b.hi, .lo = b.lo});
    if (na)
        c = -c;
    if (c == 0)
        return TV_EQUAL;
    return c < 0 ? TV_LESS : TV_GREATER;
}
_Bool float_is_zero(Float a) {
    ((void)(float_is_valid(a)));
    return a.flag == TV_FLOAT_NORMAL && a.exp == 0 && a.hi == 0 && a.lo == 0;
}
Float float_cast(Float a, uint8_t count_of_bits) {
    ((void)(float_is_valid(a)));
    Float fmt = float_format(count_of_bits);
    if (a.flag != TV_FLOAT_NORMAL)
        return float_special(fmt, a.flag, a.sign);
    int e;
    U128 m = float_mant(a, &e);
    return float_pack(fmt, a.sign, m, e, 0, ((void *)0));
}
Float integer_to_float(Integer a, uint8_t count_of_bits) {
    ((void)((a).count_of_bits >= 1 && (a).count_of_bits <= 64));
    uint64_t mag = (!a.is_unsigned && ((a.value >> 63) & 1) != 0) ? 0 - a.value : a.value;
    return float_pack(float_format(count_of_bits), (!a.is_unsigned && ((a.value >> 63) & 1) != 0), (U128){.hi = 0, .lo = mag}, 0, 0, ((void *)0));
}
Integer float_to_integer(Float a, uint8_t count_of_bits, _Bool is_unsigned, TVStatus *status) {
    ((void)(float_is_valid(a)));
    Integer zero = normalize_integer((Integer){.value = 0, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, is_unsigned), .is_unsigned = is_unsigned}, ((void *)0));
    if (status)
        *status = TV_FLOAT_OUT_OF_RANGE;
    if (a.flag != TV_FLOAT_NORMAL)
        return zero;
    int e;
    U128 m = float_mant(a, &e);
    U128 t;
    if (e >= 0) {
        if (u128_len(m) + e > 64)
            return zero;
        t = u128_shl(m, e);
    } else {
        t = u128_shr(m, -e);
        if (t.hi != 0)
            return zero;
    }
    uint64_t mag = t.lo;
    _Bool neg = a.sign && mag != 0;
    uint64_t limit;
    if (is_unsigned) {
        if (neg)
            return zero;
        limit = 18446744073709551615ULL >> (64 - count_of_bits);
    } else {
        limit = (one_u64 << (count_of_bits - 1)) - 1;
        if (neg)
            limit++;
    }
    if (mag > limit)
        return zero;
    if (status)
        *status = TV_OK;
    return normalize_integer((Integer){.value = neg ? 0 - mag : mag, .count_of_bits = count_of_bits, .source_type = default_source_type(count_of_bits, is_unsigned), .is_unsigned = is_unsigned}, ((void *)0));
}
Integer parse_literal_to_integer(const char *s, TVStatus *status) {
    static const uint8_t rank_bits[] = { sizeof(int) * 8, sizeof(long) * 8, sizeof(long long) * 8 };
    static const IntegerSourceType rank_signed[] = { SOURCE_TYPE_INT, SOURCE_TYPE_LONG, SOURCE_TYPE_LONG_LONG };
    static const IntegerSourceType rank_unsigned[] = { SOURCE_TYPE_UNSIGNED_INT, SOURCE_TYPE_UNSIGNED_LONG, SOURCE_TYPE_UNSIGNED_LONG_LONG };
    Integer r = { .value = 0, .count_of_bits = sizeof(int) * 8, .source_type = SOURCE_TYPE_INT, .is_unsigned = 0 };
    if (status)
        *status = TV_INVALID_LITERAL;
    unsigned base = 10;
    size_t i = 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        base = 16;
        i = 2;
    } else if (s[0] == '0' && (s[1] == 'b' || s[1] == 'B')) {
        base = 2;
        i = 2;
    } else if (s[0] == '0')
        base = 8;
    size_t digits_start = i;
    uint64_t v = 0;
    _Bool overflow = 0;
    for (;; i++) {
        int d = hex_digit_value(s[i]);
        if (d < 0 || (unsigned)d >= base)
            break;
        if (v > (18446744073709551615ULL - (unsigned)d) / base)
            overflow = 1;
        v = v * base + (unsigned)d;
    }
    if (i == digits_start)
        return r;
    _Bool u = 0;
    int l = 0;
    while (1) {
        if ((s[i] == 'u' || s[i] == 'U') && !u) {
            u = 1;
            i++;
        } else if ((s[i] == 'l' || s[i] == 'L') && l == 0) {
            l = 1;
            i++;
            if (s[i] == s[i - 1]) {
                l = 2;
                i++;
            }
        } else
            break;
    }
    if (s[i] != '\0')
        return r;
    r.value = v;
    r.count_of_bits = sizeof(long long) * 8;
    r.source_type = SOURCE_TYPE_UNSIGNED_LONG_LONG;
    r.is_unsigned = 1;
    if (overflow) {
        if (status)
            *status = TV_OVERFLOW;
        return normalize_integer(r, ((void *)0));
    }
    if (status)
        *status = TV_OK;
    for (int k = l; k < 3; k++) {
        uint64_t umax = 18446744073709551615ULL >> (64 - rank_bits[k]);
        if (!u && v <= (umax >> 1)) {
            r.count_of_bits = rank_bits[k];
            r.source_type = rank_signed[k];
            r.is_unsigned = 0;
            return r;
        }
        if ((u || base != 10) && v <= umax) {
            r.count_of_bits = rank_bits[k];
            r.source_type = rank_unsigned[k];
            return r;
        }
    }
    if (status)
        *status = TV_LITERAL_FORCED_UNSIGNED;
    return r;
}
typedef struct {
    uint32_t *d;
    size_t n, cap;
} BigInt;
static void big_trim(BigInt *b) {
    while (b->n > 0 && b->d[b->n - 1] == 0)
        b->n--;
}
static void big_mul_add(BigInt *b, uint32_t m, uint32_t add) {
    uint64_t carry = add;
    for (size_t i = 0; i < b->n; i++) {
        uint64_t t = (uint64_t)b->d[i] * m + carry;
        b->d[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry != 0) {
        ((void)(b->n < b->cap));
        b->d[b->n++] = (uint32_t)carry;
    }
}
static long long big_bitlen(const BigInt *b) {
    if (b->n == 0)
        return 0;
    long long n = (long long)(b->n - 1) * 32;
    for (uint32_t t = b->d[b->n - 1]; t != 0; t >>= 1)
        n++;
    return n;
}
static void big_shl(BigInt *b, long long bits) {
    if (b->n == 0 || bits == 0)
        return;
    size_t limbs = (size_t)bits / 32;
    unsigned r = (unsigned)bits % 32;
    ((void)(b->n + limbs + 1 <= b->cap));
    b->d[b->n + limbs] = 0;
    for (size_t i = b->n; i-- > 0;) {
        uint64_t v = (uint64_t)b->d[i] << r;
        b->d[i + limbs + 1] |= (uint32_t)(v >> 32);
        b->d[i + limbs] = (uint32_t)v;
    }
    for (size_t i = 0; i < limbs; i++)
        b->d[i] = 0;
    b->n += limbs + 1;
    big_trim(b);
}
static const size_t MAX_DIGITS = 12000;
static const long long QUOTIENT_BITS = 120;
Float parse_literal_to_float(const char *s, TVStatus *status) {
    Float r = float_format(sizeof(double) * 8);
    if (status)
        *status = TV_INVALID_LITERAL;
    _Bool is_hex = s[0] == '0' && (s[1] == 'x' || s[1] == 'X');
    int base = is_hex ? 16 : 10;
    size_t i = is_hex ? 2 : 0;
    size_t int_begin = i;
    while (hex_digit_value(s[i]) >= 0 && hex_digit_value(s[i]) < base)
        i++;
    size_t int_len = i - int_begin;
    _Bool has_point = s[i] == '.';
    if (has_point)
        i++;
    size_t frac_begin = i;
    while (hex_digit_value(s[i]) >= 0 && hex_digit_value(s[i]) < base)
        i++;
    size_t frac_len = i - frac_begin;
    if (int_len + frac_len == 0)
        return r;
    long long exp10 = 0;
    _Bool has_exp = is_hex ? (s[i] == 'p' || s[i] == 'P') : (s[i] == 'e' || s[i] == 'E');
    if (has_exp) {
        i++;
        _Bool neg = s[i] == '-';
        if (s[i] == '+' || s[i] == '-')
            i++;
        if (s[i] < '0' || s[i] > '9')
            return r;
        for (; s[i] >= '0' && s[i] <= '9'; i++)
            if (exp10 < 1000000)
                exp10 = exp10 * 10 + (s[i] - '0');
        if (neg)
            exp10 = -exp10;
    }
    if (is_hex ? !has_exp : !has_point && !has_exp)
        return r;
    uint8_t bits = sizeof(double) * 8;
    FloatSourceType source_type = SOURCE_TYPE_DOUBLE;
    if (s[i] == 'f' || s[i] == 'F') {
        bits = sizeof(float) * 8;
        source_type = SOURCE_TYPE_FLOAT;
        i++;
    } else if (s[i] == 'l' || s[i] == 'L') {
        bits = 80;
        source_type = SOURCE_TYPE_LONG_DOUBLE;
        i++;
    }
    if (s[i] != '\0')
        return r;
    r = float_format(bits);
    r.source_type = source_type;
    TVStatus st = TV_OK;
    if (is_hex) {
        U128 m = { .hi = 0, .lo = 0 };
        long long e = exp10;
        _Bool sticky = 0;
        for (size_t k = 0; k < int_len + frac_len; k++) {
            int d = hex_digit_value(s[(k) < int_len ? int_begin + (k) : frac_begin + (k) - int_len]);
            if ((m.hi >> 56) == 0) {
                m = u128_shl(m, 4);
                m.lo |= (uint64_t)d;
                if (k >= int_len)
                    e -= 4;
            } else {
                sticky = sticky || d != 0;
                if (k < int_len)
                    e += 4;
            }
        }
        if (e > 2000000)
            e = 2000000;
        if (e < -2000000)
            e = -2000000;
        r = float_pack(r, 0, m, (int)e, sticky, &st);
    } else {
        size_t total = int_len + frac_len, first = 0, last = total;
        while (first < total && s[(first) < int_len ? int_begin + (first) : frac_begin + (first) - int_len] == '0')
            first++;
        while (last > first && s[(last - 1) < int_len ? int_begin + (last - 1) : frac_begin + (last - 1) - int_len] == '0')
            last--;
        size_t nd = last - first;
        long long e = nd == 0 ? 0 : exp10 - (long long)frac_len + (long long)(total - last);
        static const int exact_pow10[] = { [FLOAT_KIND_32] = 10, [FLOAT_KIND_64] = 22, [FLOAT_KIND_80] = 27, [FLOAT_KIND_128] = 48 };
        long long abs_e = e < 0 ? -e : e;
        U128 D = { .hi = 0, .lo = 0 };
        _Bool fast = nd <= 38 && abs_e <= exact_pow10[r.kind];
        for (size_t k = first; fast && k < last; k++)
            D = u128_add(u128_add(u128_shl(D, 3), u128_shl(D, 1)), (U128){.hi = 0, .lo = (uint64_t)(s[(k) < int_len ? int_begin + (k) : frac_begin + (k) - int_len] - '0')});
        fast = fast && u128_len(D) <= float_precision[r.kind];
        _Bool dropped = nd > MAX_DIGITS;
        if (dropped) {
            e += (long long)(nd - MAX_DIGITS) - 1;
            last = first + MAX_DIGITS;
            nd = MAX_DIGITS + 1;
        }
        long long mag10 = e + (long long)nd;
        if (fast) {
            U128 p5 = { .hi = 0, .lo = 1 };
            for (long long k = 0; k < abs_e; k++)
                p5 = u128_add(u128_shl(p5, 2), p5);
            Float dv = float_pack(r, 0, D, 0, 0, ((void *)0)), pv = float_pack(r, 0, p5, (int)abs_e, 0, ((void *)0));
            r = e >= 0 ? float_mul(dv, pv) : float_div(dv, pv);
        } else if (mag10 > 5000) {
            r = float_special(r, TV_FLOAT_INF, 0);
            st = TV_FLOAT_OUT_OF_RANGE;
        } else if (mag10 < -5000) {
            st = TV_FLOAT_UNDERFLOW;
        } else {
            long long n_bits = (long long)(e >= 0 ? mag10 : (long long)nd) * 3322 / 1000 + 2;
            long long b_bits = (e >= 0 ? 0 : -e * 3322 / 1000) + 2;
            size_t cap = (size_t)((n_bits > b_bits ? n_bits : b_bits) + QUOTIENT_BITS + 64) / 32 + 2;
            uint32_t *mem = malloc(2 * cap * sizeof(uint32_t));
            if (mem == ((void *)0)) {
                fprintf(stderr, "[target Fatal] at <parse_literal_to_float>: Cannot allocate memory\n");
                abort();
            }
            BigInt N = { .d = mem, .n = 0, .cap = cap }, B = { .d = mem + cap, .n = 0, .cap = cap };
            for (size_t k = first; k < last;) {
                uint32_t chunk = 0, scale = 1;
                for (; k < last && scale < 1000000000u; k++, scale *= 10)
                    chunk = chunk * 10 + (uint32_t)(s[(k) < int_len ? int_begin + (k) : frac_begin + (k) - int_len] - '0');
                big_mul_add(&N, scale, chunk);
            }
            if (dropped)
                big_mul_add(&N, 10, 1);
            B.d[0] = 1;
            B.n = 1;
            for (long long k = 0, n = e >= 0 ? e : -e; k < n; k += 9) {
                uint32_t m = 1;
                for (long long j = k; j < n && j < k + 9; j++)
                    m *= 10;
                big_mul_add(e >= 0 ? &N : &B, m, 0);
            }
            long long k = big_bitlen(&B) - big_bitlen(&N);
            big_shl(k >= 0 ? &N : &B, k >= 0 ? k : -k);
            U128 q = { .hi = 0, .lo = 0 };
            for (int bit = 0; bit <= QUOTIENT_BITS; bit++) {
                size_t top = N.n;
                if (N.n == B.n)
                    while (top > 0 && N.d[top - 1] == B.d[top - 1])
                        top--;
                q = u128_shl(q, 1);
                if (N.n > B.n || (N.n == B.n && (top == 0 || N.d[top - 1] > B.d[top - 1]))) {
                    uint64_t borrow = 0;
                    for (size_t j = 0; j < N.n; j++) {
                        uint64_t t = (uint64_t)N.d[j] - (j < B.n ? B.d[j] : 0) - borrow;
                        N.d[j] = (uint32_t)t;
                        borrow = (t >> 63) & 1;
                    }
                    big_trim(&N);
                    q.lo |= 1;
                }
                big_shl(&N, 1);
            }
            _Bool sticky = N.n != 0;
            free(mem);
            r = float_pack(r, 0, q, (int)(-k - QUOTIENT_BITS), sticky, &st);
        }
    }
    if (status)
        *status = st;
    return r;
}
CharLiteral read_source_char(const char *s, size_t *pos, StringCharEscapeResult *result) {
    *result = ESC_OK;
    unsigned char b = (unsigned char)s[*pos];
    if (b != '\\') {
        ++*pos;
        if (b < 0x80 || CHARSET_UTF8 == CHARSET_ASCII)
            return (CharLiteral){.value = b, .is_raw = b >= 0x80};
        int n;
        uint32_t v, min;
        if (b >= 0xC2 && b <= 0xDF) {
            n = 1;
            v = b & 0x1F;
            min = 0x80;
        } else if (b >= 0xE0 && b <= 0xEF) {
            n = 2;
            v = b & 0x0F;
            min = 0x800;
        } else if (b >= 0xF0 && b <= 0xF4) {
            n = 3;
            v = b & 0x07;
            min = 0x10000;
        } else
            return (CharLiteral){.value = b, .is_raw = 1};
        for (int i = 0; i < n; i++) {
            unsigned char t = (unsigned char)s[*pos + (size_t)i];
            if ((t & 0xC0) != 0x80)
                return (CharLiteral){.value = b, .is_raw = 1};
            v = (v << 6) | (t & 0x3F);
        }
        if (v < min || (v >= 0xD800 && v <= 0xDFFF) || v > 0x10FFFF)
            return (CharLiteral){.value = b, .is_raw = 1};
        *pos += (size_t)n;
        return (CharLiteral){.value = v, .is_raw = 0};
    }
    ++*pos;
    char c = s[*pos];
    if (c == '\0') {
        *result = ESC_UNKNOWN;
        return (CharLiteral){.value = '\\', .is_raw = 0};
    }
    ++*pos;
    switch (c) {
    case 'a':
        return (CharLiteral){.value = 7, .is_raw = 0};
    case 'b':
        return (CharLiteral){.value = 8, .is_raw = 0};
    case 'f':
        return (CharLiteral){.value = 12, .is_raw = 0};
    case 'n':
        return (CharLiteral){.value = 10, .is_raw = 0};
    case 'r':
        return (CharLiteral){.value = 13, .is_raw = 0};
    case 't':
        return (CharLiteral){.value = 9, .is_raw = 0};
    case 'v':
        return (CharLiteral){.value = 11, .is_raw = 0};
    case '\\':
    case '\'':
    case '"':
    case '?':
        return (CharLiteral){.value = (unsigned char)c, .is_raw = 0};
    case 'e':
    case 'E':
        *result = ESC_NON_STANDARD;
        return (CharLiteral){.value = 27, .is_raw = 0};
    case '(':
    case '{':
    case '[':
    case '%':
        *result = ESC_NON_STANDARD;
        return (CharLiteral){.value = (unsigned char)c, .is_raw = 0};
    case 'u':
    case 'U':
        {
            int digits = c == 'u' ? 4 : 8;
            uint32_t v = 0;
            int i = 0;
            for (; i < digits && hex_digit_value(s[*pos]) >= 0; i++, ++*pos)
                v = v * 16 + (uint32_t)hex_digit_value(s[*pos]);
            if (i < digits)
                *result = ESC_UCN_INCOMPLETE;
            else if ((((v) < 0xA0 && (v) != 0x24 && (v) != 0x40 && (v) != 0x60) || ((v) >= 0xD800 && (v) <= 0xDFFF) || (v) > 0x10FFFF))
                *result = ESC_UCN_INVALID;
            else if ((1) && CHARSET_UTF8 == CHARSET_ASCII && v >= 0x80)
                *result = ESC_UCN_UNSUPPORTED;
            return (CharLiteral){.value = v, .is_raw = 0};
        }
    case 'x':
        {
            if (hex_digit_value(s[*pos]) < 0) {
                *result = ESC_NO_HEX_DIGITS;
                return (CharLiteral){.value = 0, .is_raw = 1};
            }
            uint32_t v = 0;
            for (; hex_digit_value(s[*pos]) >= 0; ++*pos) {
                v = v * 16 + (uint32_t)hex_digit_value(s[*pos]);
                if (v > (~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(unsigned char)) * 8))) {
                    *result = ESC_HEX_OUT_OF_RANGE;
                    v &= (~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(unsigned char)) * 8));
                }
            }
            return (CharLiteral){.value = v, .is_raw = 1};
        }
    default:
        {
            if (c < '0' || c > '7') {
                *result = ESC_UNKNOWN;
                return (CharLiteral){.value = (unsigned char)c, .is_raw = (unsigned char)c >= 0x80};
            }
            uint32_t v = (uint32_t)(c - '0');
            for (int i = 0; i < 2 && s[*pos] >= '0' && s[*pos] <= '7'; i++, ++*pos)
                v = v * 8 + (uint32_t)(s[*pos] - '0');
            if (v > (~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(unsigned char)) * 8)))
                *result = ESC_OCT_OUT_OF_RANGE;
            return (CharLiteral){.value = v & (~0ULL >> (sizeof(unsigned long long) * 8 - (sizeof(unsigned char)) * 8)), .is_raw = 1};
        }
    }
}
size_t encode_literal_char(CharLiteral c, unsigned char out[4]) {
    uint32_t v = c.value;
    size_t n = 0;
    switch (CHARSET_UTF8) {
    case CHARSET_ASCII:
        for (int shift = 24; shift >= 0; shift -= 8)
            if ((v >> shift) != 0 || shift == 0)
                out[n++] = (unsigned char)(v >> shift);
        break;
    case CHARSET_UTF8:
        if (c.is_raw || v < 0x80) {
            out[n++] = (unsigned char)v;
        } else if (v < 0x800) {
            out[n++] = (unsigned char)(0xC0 | (v >> 6));
            out[n++] = (unsigned char)(0x80 | (v & 0x3F));
        } else if (v < 0x10000) {
            out[n++] = (unsigned char)(0xE0 | (v >> 12));
            out[n++] = (unsigned char)(0x80 | ((v >> 6) & 0x3F));
            out[n++] = (unsigned char)(0x80 | (v & 0x3F));
        } else {
            out[n++] = (unsigned char)(0xF0 | (v >> 18));
            out[n++] = (unsigned char)(0x80 | ((v >> 12) & 0x3F));
            out[n++] = (unsigned char)(0x80 | ((v >> 6) & 0x3F));
            out[n++] = (unsigned char)(0x80 | (v & 0x3F));
        }
        break;
    case CHARSET_UTF16:
        if (c.is_raw || v < 0x10000) {
            for (int k = 0; k < 2; k++)
                out[n++] = (unsigned char)(v >> ((0 ? (1 - k) : k) * 8));
        } else {
            int u = 0xD800 | ((v - 0x10000) >> 10);
            for (int k = 0; k < 2; k++)
                out[n++] = (unsigned char)(u >> ((0 ? (1 - k) : k) * 8));
            u = 0xDC00 | ((v - 0x10000) & 0x3FF);
            for (int k = 0; k < 2; k++)
                out[n++] = (unsigned char)(u >> ((0 ? (1 - k) : k) * 8));
        }
        break;
    case CHARSET_UTF32:
        for (int k = 0; k < 4; k++)
            out[n++] = (unsigned char)(v >> ((0 ? (3 - k) : k) * 8));
        break;
    default:
        ((void)(0));
        break;
    }
    return n;
}
int decode_char_literal(const char *s, _Bool *has_error, void report_error(StringCharEscapeResult result, size_t pos, void *ctx), void *ctx) {
    unsigned int acc = 0;
    size_t count = 0;
    size_t index = 0;
    if (s[index] == '\'')
        index++;
    _Bool has_quote = index > 0;
    _Bool error = 0;
    while (s[index] != '\0') {
        if (s[index] == '\'' && has_quote) {
            index++;
            has_quote = 0;
            break;
        }
        size_t pos = index;
        StringCharEscapeResult err = ESC_OK;
        CharLiteral c = read_source_char(s, &index, &err);
        if (err != ESC_OK)
            report_error(err, pos, ctx);
        if (((err) == ESC_NO_HEX_DIGITS || (err) == ESC_UCN_INCOMPLETE || (err) == ESC_UCN_INVALID || (err) == LITERAL_NOT_TERMINATED || (err) == CHAR_EMPTY)) {
            error = 1;
            continue;
        }
        unsigned char bytes[4];
        size_t n = encode_literal_char(c, bytes);
        for (size_t k = 0; k < n; k++, count++)
            acc = (acc << (sizeof(char) * 8)) | bytes[k];
    }
    if (has_quote) {
        report_error(LITERAL_NOT_TERMINATED, index, ctx);
        error = 1;
    }
    ((void)(s[index] == '\0'));
    if (!error && count == 0) {
        report_error(CHAR_EMPTY, 0, ctx);
        error = 1;
    } else if (count > 1)
        report_error(count > sizeof(int) ? CHAR_TOO_LONG : CHAR_MULTI, 0, ctx);
    *has_error = error;
    if (error)
        return 0;
    return ((count) == 1 ? (((char)-1 < 0) ? (int)(signed char)(acc) : (int)(unsigned char)(acc)) : (int)(acc));
}
StringLiteral decode_string_literal(const char *s, void report_error(StringCharEscapeResult result, size_t pos, void *ctx), void *ctx) {
    char *result = malloc(4 * strlen(s) + 1);
    if (result == ((void *)0)) {
        fprintf(stderr, "[target Fatal] at <decode_string_literal>: Cannot allocate memory\n");
        abort();
    }
    size_t index = 0;
    size_t length = 0;
    if (s[index] == '"')
        index++;
    _Bool has_quote = index > 0;
    _Bool has_error = 0;
    while (s[index] != '\0') {
        if (s[index] == '"' && has_quote) {
            index++;
            has_quote = 0;
            break;
        }
        size_t pos = index;
        StringCharEscapeResult error = ESC_OK;
        CharLiteral c = read_source_char(s, &index, &error);
        if (error != ESC_OK)
            report_error(error, pos, ctx);
        if (((error) == ESC_NO_HEX_DIGITS || (error) == ESC_UCN_INCOMPLETE || (error) == ESC_UCN_INVALID || (error) == LITERAL_NOT_TERMINATED || (error) == CHAR_EMPTY)) {
            has_error = 1;
            continue;
        }
        unsigned char bytes[4];
        size_t n = encode_literal_char(c, bytes);
        for (size_t k = 0; k < n; k++)
            result[length++] = (char)bytes[k];
    }
    if (has_quote) {
        report_error(LITERAL_NOT_TERMINATED, index, ctx);
        has_error = 1;
    }
    ((void)(s[index] == '\0'));
    if (has_error) {
        free(result);
        return (StringLiteral){.data = ((void *)0), .length = 0};
    }
    result[length] = '\0';
    char *data = alloc_memory(length + 1, 0);
    memcpy(data, result, length + 1);
    free(result);
    return (StringLiteral){.data = data, .length = length};
}
const char *escape_message(StringCharEscapeResult result) {
    switch (result) {
    case ESC_OK:
        return ((void *)0);
    case ESC_UNKNOWN:
        return "Unknown escape sequence";
    case ESC_NON_STANDARD:
        return "Non-standard escape sequence";
    case ESC_NO_HEX_DIGITS:
        return "Hexadecimal escape sequence has no digits";
    case ESC_HEX_OUT_OF_RANGE:
        return "Hexadecimal escape sequence is out of range";
    case ESC_OCT_OUT_OF_RANGE:
        return "Octal escape sequence is out of range";
    case ESC_UCN_INCOMPLETE:
        return "Universal character name is incomplete";
    case ESC_UCN_INVALID:
        return "Universal character name is invalid";
    case ESC_UCN_UNSUPPORTED:
        return "Universal character name is not supported in the current execution character set";
    case LITERAL_NOT_TERMINATED:
        return "String or character literal is not terminated";
    case CHAR_EMPTY:
        return "Character literal is empty";
    case CHAR_MULTI:
        return "Character literal has multiple characters";
    case CHAR_TOO_LONG:
        return "Character literal is too long for the target character type";
    default:
        ((void)(0));
        return ((void *)0);
    }
}
