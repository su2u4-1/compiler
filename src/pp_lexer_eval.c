#include "lib.h"
#include "preprocessor.h"
#include "target.h"

#define line_pos(lexer, pos) ((pos >= lexer->length) ? lexer->line_map[lexer->length] : lexer->line_map[pos])
#define column_pos(lexer, pos) ((pos >= lexer->length) ? lexer->column_map[lexer->length] : lexer->column_map[pos])
#define peek_char(lexer) ((lexer->pos >= lexer->length) ? '\0' : lexer->source_code[lexer->pos])
#define next_char(lexer) ((lexer->pos++ >= lexer->length) ? '\0' : lexer->source_code[lexer->pos - 1])
#define unget_char(lexer) \
    if (lexer->pos > 0) lexer->pos -= 1
#define content_string(start) create_string(&lexer->source_code[start], min(lexer->pos, lexer->length) - start)

static void track_include(ppLexer* lx, ppToken* t) {
    if (t->type == PP_SYMBOL && t->value == SYMBOL_HASH && t->at_line_start)
        lx->include_state = 1;
    else if (lx->include_state == 1 && t->type == PP_IDENTIFIER && t->value == P_INCLUDE)
        lx->include_state = 2;
    else
        lx->include_state = 0;
}

static void add_pp_token(ppLexer* lexer, ppTokenType type, string value, size_t pos) {
    ppToken* t = create_pp_token(type, value, lexer, pos);
    t->space_before = lexer->pending_space;
    t->at_line_start = lexer->line_start;
    track_include(lexer, t);
    append(lexer->pp_tokens, t);
    lexer->pending_space = false;
    lexer->line_start = (type == PP_NEWLINE);
}

ppToken* create_pp_token(ppTokenType type, string value, ppLexer* lexer, size_t pos) {
    ppToken* t = create_struct(ppToken);
    t->type = type;
    t->value = value;
    t->line = line_pos(lexer, pos);
    t->column = column_pos(lexer, pos);
    t->filename = lexer->filename;
    t->space_before = false;
    t->at_line_start = false;
    t->hideset = NULL;
    t->expanded_from = NULL;
    return t;
}

static void normalize(ppLexer* lexer, string source_code) {
    const string src = source_code;
    size_t source_len = strlen(source_code);
    string buffer = (string)alloc_memory(source_len + 2, false);
    lexer->line_map = alloc_memory(sizeof(size_t) * (source_len + 2), true);
    lexer->column_map = alloc_memory(sizeof(size_t) * (source_len + 2), true);
    size_t size = 0;
    size_t line = 1, column = 1;
    for (size_t i = (strncmp(src, "\xEF\xBB\xBF", 3) == 0 ? 3 : 0); i < source_len;) {  // skip UTF-8 BOM
        char c = src[i];
        if (c == '\r') {
            if (i + 1 < source_len && src[i + 1] == '\n')
                i++;
            c = '\n';
        }
        if (c == '\\') {
            size_t j = i + 1;
            bool has_space = false;
            while (j < source_len && (src[j] == ' ' || src[j] == '\t')) {
                j++;
                has_space = true;
            }
            char n = (j < source_len) ? src[j] : '\0';
            bool newline = false;
            if (n == '\n') {
                j++;
                newline = true;
            } else if (n == '\r') {
                j++;
                if (j < source_len && src[j] == '\n')
                    j++;
                newline = true;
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

ppLexer* create_pp_lexer(string filename, string source_code) {
    ppLexer* lexer = create_struct(ppLexer);
    if (source_code == NULL) {
        fprintf(stderr, "[Preprocessor Error] at <create_pp_lexer>: Failed to create ppLexer, source_code is NULL\n");
        return NULL;
    }
    lexer->source_code = NULL;
    lexer->length = 0;
    lexer->pos = 0;
    lexer->filename = filename;
    lexer->pp_tokens = create_list(ppToken*);
    lexer->line_map = NULL;
    lexer->column_map = NULL;
    lexer->include_state = 0;
    lexer->pending_space = false;
    lexer->line_start = true;
    lexer->output_error = true;
    normalize(lexer, source_code);
    return lexer;
}

bool pp_lexer(ppLexer* lexer) {
    bool lexer_error = false;
    while (true) {
        char c = next_char(lexer);
        if (c == '\0') {
            add_pp_token(lexer, PP_EOF, NULL, lexer->length);
            return lexer_error;
        } else if (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f') {
            if (c == '\n') add_pp_token(lexer, PP_NEWLINE, NULL, lexer->pos - 1);
            else lexer->pending_space = true;
        } else if (is_alphabet(c) || c == '_') {
            size_t start = lexer->pos - 1;
            do {
                c = next_char(lexer);
            } while (is_alphabet(c) || is_digit(c) || c == '_');
            unget_char(lexer);
            add_pp_token(lexer, PP_IDENTIFIER, content_string(start), start);
        } else if (is_digit(c) || (is_digit(peek_char(lexer)) && (c == '.'))) {
            size_t start = lexer->pos - 1;
            char p = '\0';
            c = next_char(lexer);
            while (is_digit(c) || is_alphabet(c) || c == '_' || c == '.') {
                p = c;
                c = next_char(lexer);
                if (p == 'e' || p == 'E' || p == 'p' || p == 'P') {
                    if (c == '+' || c == '-') {
                        p = c;
                        c = next_char(lexer);
                    }
                }
            }
            unget_char(lexer);
            add_pp_token(lexer, PP_NUMBER, content_string(start), start);
        } else if (c == '"') {
            bool is_header_name = (lexer->include_state == 2);
            size_t start = lexer->pos - 1;
            bool error = false;
            do {
                c = next_char(lexer);
                if (c == '\\' && !is_header_name && peek_char(lexer) != '\0' && peek_char(lexer) != '\n') next_char(lexer);
                if (c == '\0' || c == '\n') {
                    error = true;
                    if (c == '\n') unget_char(lexer);
                    break;
                }
            } while (c != '"');
            add_pp_token(lexer, error ? PP_OTHER : (is_header_name ? PP_HEADER_NAME : PP_STRING), content_string(start), start);
        } else if (c == '\'') {
            size_t start = lexer->pos - 1;
            bool error = false;
            do {
                c = next_char(lexer);
                if (c == '\\' && peek_char(lexer) != '\0' && peek_char(lexer) != '\n') next_char(lexer);
                if (c == '\0' || c == '\n') {
                    error = true;
                    if (c == '\n') unget_char(lexer);
                    break;
                }
            } while (c != '\'');
            add_pp_token(lexer, error ? PP_OTHER : PP_CHAR, content_string(start), start);
        } else if (c == '/') {
            size_t start = lexer->pos - 1;
            c = next_char(lexer);
            if (c == '/') {
                do {
                    c = next_char(lexer);
                } while (c != '\n' && c != '\0');
                lexer->pending_space = true;
                unget_char(lexer);
            } else if (c == '*') {
                while (true) {
                    c = next_char(lexer);
                    if (c == '\0') {
                        if (lexer->output_error)
                            fprintf(stderr, "[Syntax Error] at %s:%zu:%zu: Unterminated comment\n", lexer->filename, line_pos(lexer, start), column_pos(lexer, start));
                        lexer_error = true;
                        break;
                    } else if (c == '*') {
                        c = next_char(lexer);
                        if (c == '/') break;
                        unget_char(lexer);
                    }
                }
                lexer->pending_space = true;
            } else if (c == '=') add_pp_token(lexer, PP_SYMBOL, SYMBOL_DIV_ASSIGN, start);
            else {
                unget_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_DIV, start);
            }
        } else if (c == '-') {
            c = next_char(lexer);
            if (c == '-') add_pp_token(lexer, PP_SYMBOL, SYMBOL_DECREMENT, lexer->pos - 2);
            else if (c == '=') add_pp_token(lexer, PP_SYMBOL, SYMBOL_SUB_ASSIGN, lexer->pos - 2);
            else if (c == '>') add_pp_token(lexer, PP_SYMBOL, SYMBOL_ARROW, lexer->pos - 2);
            else {
                unget_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_SUB, lexer->pos - 1);
            }
        } else if (c == '!') {
            if (peek_char(lexer) == '=') {
                c = next_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_NE, lexer->pos - 2);
            } else add_pp_token(lexer, PP_SYMBOL, SYMBOL_LOGICAL_NOT, lexer->pos - 1);
        } else if (c == '*') {
            if (peek_char(lexer) == '=') {
                c = next_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_MUL_ASSIGN, lexer->pos - 2);
            } else add_pp_token(lexer, PP_SYMBOL, SYMBOL_MUL, lexer->pos - 1);
        } else if (c == '.') {
            c = next_char(lexer);
            if (c == '.' && peek_char(lexer) == '.') {
                next_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_ELLIPSIS, lexer->pos - 3);
            } else {
                unget_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_DOT, lexer->pos - 1);
            }
        } else if (c == '&') {
            c = next_char(lexer);
            if (c == '&') add_pp_token(lexer, PP_SYMBOL, SYMBOL_LOGICAL_AND, lexer->pos - 2);
            else if (c == '=') add_pp_token(lexer, PP_SYMBOL, SYMBOL_AND_ASSIGN, lexer->pos - 2);
            else {
                unget_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_BITWISE_AND, lexer->pos - 1);
            }
        } else if (c == '%') {
            if (peek_char(lexer) == '=') {
                next_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_MOD_ASSIGN, lexer->pos - 2);
            } else add_pp_token(lexer, PP_SYMBOL, SYMBOL_MOD, lexer->pos - 1);
        } else if (c == '^') {
            if (peek_char(lexer) == '=') {
                next_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_XOR_ASSIGN, lexer->pos - 2);
            } else add_pp_token(lexer, PP_SYMBOL, SYMBOL_XOR, lexer->pos - 1);
        } else if (c == '=') {
            if (peek_char(lexer) == '=') {
                next_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_EQ, lexer->pos - 2);
            } else add_pp_token(lexer, PP_SYMBOL, SYMBOL_ASSIGN, lexer->pos - 1);
        } else if (c == '+') {
            c = next_char(lexer);
            if (c == '+') add_pp_token(lexer, PP_SYMBOL, SYMBOL_INCREMENT, lexer->pos - 2);
            else if (c == '=') add_pp_token(lexer, PP_SYMBOL, SYMBOL_ADD_ASSIGN, lexer->pos - 2);
            else {
                unget_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_ADD, lexer->pos - 1);
            }
        } else if (c == '<') {
            if (lexer->include_state == 2) {
                size_t start = lexer->pos - 1;
                while (true) {
                    c = next_char(lexer);
                    if (c == '\0' || c == '\n') {
                        if (c == '\n') unget_char(lexer);
                        add_pp_token(lexer, PP_OTHER, content_string(start), start);
                        break;
                    } else if (c == '>') {
                        add_pp_token(lexer, PP_HEADER_NAME, content_string(start), start);
                        break;
                    }
                }
                continue;
            }
            c = next_char(lexer);
            if (c == '=') add_pp_token(lexer, PP_SYMBOL, SYMBOL_LE, lexer->pos - 2);
            else if (c == '<') {
                if (peek_char(lexer) == '=') {
                    c = next_char(lexer);
                    add_pp_token(lexer, PP_SYMBOL, SYMBOL_L_SHIFT_ASSIGN, lexer->pos - 3);
                } else add_pp_token(lexer, PP_SYMBOL, SYMBOL_L_SHIFT, lexer->pos - 2);
            } else {
                unget_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_LT, lexer->pos - 1);
            }
        } else if (c == '>') {
            c = next_char(lexer);
            if (c == '=') add_pp_token(lexer, PP_SYMBOL, SYMBOL_GE, lexer->pos - 2);
            else if (c == '>') {
                if (peek_char(lexer) == '=') {
                    c = next_char(lexer);
                    add_pp_token(lexer, PP_SYMBOL, SYMBOL_R_SHIFT_ASSIGN, lexer->pos - 3);
                } else add_pp_token(lexer, PP_SYMBOL, SYMBOL_R_SHIFT, lexer->pos - 2);
            } else {
                unget_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_GT, lexer->pos - 1);
            }
        } else if (c == '|') {
            c = next_char(lexer);
            if (c == '|') add_pp_token(lexer, PP_SYMBOL, SYMBOL_LOGICAL_OR, lexer->pos - 2);
            else if (c == '=') add_pp_token(lexer, PP_SYMBOL, SYMBOL_OR_ASSIGN, lexer->pos - 2);
            else {
                unget_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_BITWISE_OR, lexer->pos - 1);
            }
        } else if (c == ',') add_pp_token(lexer, PP_SYMBOL, SYMBOL_COMMA, lexer->pos - 1);
        else if (c == ';') add_pp_token(lexer, PP_SYMBOL, SYMBOL_SEMICOLON, lexer->pos - 1);
        else if (c == ':') add_pp_token(lexer, PP_SYMBOL, SYMBOL_COLON, lexer->pos - 1);
        else if (c == '?') add_pp_token(lexer, PP_SYMBOL, SYMBOL_QUESTION, lexer->pos - 1);
        else if (c == '(') add_pp_token(lexer, PP_SYMBOL, SYMBOL_L_PARENTHESIS, lexer->pos - 1);
        else if (c == ')') add_pp_token(lexer, PP_SYMBOL, SYMBOL_R_PARENTHESIS, lexer->pos - 1);
        else if (c == '[') add_pp_token(lexer, PP_SYMBOL, SYMBOL_L_BRACKET, lexer->pos - 1);
        else if (c == ']') add_pp_token(lexer, PP_SYMBOL, SYMBOL_R_BRACKET, lexer->pos - 1);
        else if (c == '{') add_pp_token(lexer, PP_SYMBOL, SYMBOL_L_BRACE, lexer->pos - 1);
        else if (c == '}') add_pp_token(lexer, PP_SYMBOL, SYMBOL_R_BRACE, lexer->pos - 1);
        else if (c == '~') add_pp_token(lexer, PP_SYMBOL, SYMBOL_BITWISE_NOT, lexer->pos - 1);
        else if (c == '#') {
            if (peek_char(lexer) == '#') {
                next_char(lexer);
                add_pp_token(lexer, PP_SYMBOL, SYMBOL_DOUBLE_HASH, lexer->pos - 2);
            } else add_pp_token(lexer, PP_SYMBOL, SYMBOL_HASH, lexer->pos - 1);
        } else add_pp_token(lexer, PP_OTHER, create_string(&lexer->source_code[lexer->pos - 1], 1), lexer->pos - 1);
    }
}

ppToken* pp_peek(ppContext* ctx) {
    if (ctx == NULL) return NULL;
    if (ctx->current == NULL || ctx->current->data == NULL)
        return create_pp_token(PP_EOF, NULL, ctx->lexer, ctx->lexer->length);
    return (ppToken*)ctx->current->data;
}

ppToken* pp_get(ppContext* ctx) {
    if (ctx == NULL) return NULL;
    if (ctx->current == NULL || ctx->current->data == NULL)
        return create_pp_token(PP_EOF, NULL, ctx->lexer, ctx->lexer->length);
    ppToken* t = (ppToken*)ctx->current->data;
    ctx->current = ctx->current->next;
    return t;
}

static bool has_error = false;

static bool expect_token(ppContext* ctx, char* message, size_t line, size_t column, ppTokenType type, string value) {
    ppToken* t = pp_peek(ctx);
    if (is_eof(t) || t->type != type || (value != NULL && t->value != value)) {
        preprocessor_error(message, line, column);
        return false;
    }
    pp_get(ctx);
    return true;
}

#define pp_sign(v) intmax_to_integer((v), TARGET_MAXINT_BITS, NULL)
#define is_true(v) (!integer_is_zero((v)))
#define pp_bool(v) pp_sign(is_true(v) ? 1 : 0)
#define pp_true pp_sign(1)
#define pp_false pp_sign(0)

#define usual_convert(a, b)                                    \
    do {                                                       \
        if ((a).is_unsigned != (b).is_unsigned) {              \
            (a) = integer_cast((a), TARGET_MAXINT_BITS, true); \
            (b) = integer_cast((b), TARGET_MAXINT_BITS, true); \
        }                                                      \
    } while (0)

#define warn_if_overflow(status, t, skip)                                                      \
    do {                                                                                       \
        if ((status) == TV_OVERFLOW && !(skip))                                                \
            preprocessor_warn("Integer constant expression overflow", (t)->line, (t)->column); \
    } while (0)

static Integer eval_number_literal(ppContext* ctx, ppToken* t) {
    assert(t != NULL && t->type == PP_NUMBER);
    TVStatus status;
    Integer literal = parse_literal_to_integer(t->value, &status);
    if (status == TV_OVERFLOW) {
        preprocessor_warn("Integer constant is too large", t->line, t->column);
        return integer_cast(literal, TARGET_MAXINT_BITS, strpbrk(t->value, "uU") != NULL);
    } else if (status == TV_LITERAL_FORCED_UNSIGNED)
        preprocessor_warn("Integer constant is forced to be unsigned", t->line, t->column);
    else if (status == TV_INVALID_LITERAL) {
        parse_literal_to_float(t->value, &status);
        if (status != TV_INVALID_LITERAL)
            preprocessor_error("Floating constant in preprocessor expression", t->line, t->column);
        else
            preprocessor_error("Invalid integer constant", t->line, t->column);
        return pp_sign(0);
    } else if (status != TV_OK) assert(false);

    bool is_unsigned = strpbrk(t->value, "uU") != NULL || literal.value > (uint64_t)TARGET_MAXINT_MAX;
    return integer_cast(literal, TARGET_MAXINT_BITS, is_unsigned);
}

typedef struct {
    ppContext* ctx;
    ppToken* t;
} ctx_for_report_escape;
static void report_escape(StringCharEscapeResult result, size_t pos, void* ctx_) {
    ctx_for_report_escape* c = ctx_;
    ppContext* ctx = c->ctx;
    ppToken* t = c->t;
    if (result == ESC_OK) return;
    if (is_error_escape(result))
        preprocessor_error(escape_message(result), t->line, t->column + pos);
    else
        preprocessor_warn(escape_message(result), t->line, t->column + pos);
}

static int eval_char_literal(ppContext* ctx, ppToken* t) {
    assert(t != NULL && t->type == PP_CHAR);
    bool error = false;
    int literal = decode_char_literal(t->value, &error, report_escape, (void*)&(ctx_for_report_escape){.ctx = ctx, .t = t});
    if (error) return 0;
    return literal;
}

static Integer eval_conditional_expr(ppContext* ctx, bool skip);

static Integer eval_unary_expr(ppContext* ctx, bool skip) {
    ppToken* t = pp_peek(ctx);
    if (is_eof(t) || t->type == PP_NEWLINE) {
        preprocessor_error("Expected primary expression", t == NULL ? 0 : t->line, t == NULL ? 0 : t->column);
        return pp_sign(0);
    } else if (t->type == PP_IDENTIFIER && t->value == P_DEFINED) {
        pp_get(ctx);  // consume 'defined'
        t = pp_peek(ctx);
        bool has_parens = false;
        if (!is_eof(t) && t->type == PP_SYMBOL && t->value == SYMBOL_L_PARENTHESIS) {
            has_parens = true;
            pp_get(ctx);  // consume '('
        }
        ppToken* name_token = pp_peek(ctx);
        if (!expect_token(ctx, "Expected identifier after defined", name_token->line, name_token->column, PP_IDENTIFIER, NULL))
            return pp_sign(0);
        if (has_parens) {
            if (!expect_token(ctx, "Expected ) after defined(identifier)", name_token->line, name_token->column, PP_SYMBOL, SYMBOL_R_PARENTHESIS))
                return pp_sign(0);
        }
        if (name_token->value == P_LINE_ || name_token->value == P_FILE_ || find_macro(ctx, name_token->value) != NULL)
            return pp_true;
        return pp_false;
    } else if (t->type == PP_SYMBOL && (t->value == SYMBOL_ADD || t->value == SYMBOL_SUB || t->value == SYMBOL_BITWISE_NOT || t->value == SYMBOL_LOGICAL_NOT)) {
        pp_get(ctx);  // consume '+', '-', '~', or '!'
        Integer operand = eval_unary_expr(ctx, skip);
        if (t->value == SYMBOL_ADD)
            return operand;
        else if (t->value == SYMBOL_SUB) {
            TVStatus status;
            operand = integer_neg(operand, &status);
            warn_if_overflow(status, t, skip);
            return operand;
        } else if (t->value == SYMBOL_BITWISE_NOT)
            return integer_not(operand);
        else
            return is_true(operand) ? pp_false : pp_true;
    } else if (t->type == PP_IDENTIFIER && t->value == P_PRAGMA_) {
        // TODO: handle _Pragma operator
        pp_get(ctx);  // consume '_Pragma'
        if (expect_token(ctx, "Expected ( after _Pragma", t->line, t->column, PP_SYMBOL, SYMBOL_L_PARENTHESIS))
            if (expect_token(ctx, "Expected string literal after _Pragma(", t->line, t->column, PP_STRING, NULL))
                expect_token(ctx, "Expected ) after _Pragma(string)", t->line, t->column, PP_SYMBOL, SYMBOL_R_PARENTHESIS);
        return pp_sign(0);
    } else if (t->type == PP_IDENTIFIER) {
        pp_get(ctx);  // consume identifier
        if (expand_macro(ctx, t))
            return eval_unary_expr(ctx, skip);
        return pp_sign(0);
    } else if (t->type == PP_NUMBER) {
        t = pp_get(ctx);  // consume number
        return eval_number_literal(ctx, t);
    } else if (t->type == PP_CHAR) {
        t = pp_get(ctx);  // consume char literal
        return pp_sign((intmax_t)eval_char_literal(ctx, t));
    } else if (t->type == PP_SYMBOL && t->value == SYMBOL_L_PARENTHESIS) {
        t = pp_get(ctx);  // consume '('
        Integer result = eval_conditional_expr(ctx, skip);
        t = pp_peek(ctx);
        if (!expect_token(ctx, "Expected ) after expression", t->line, t->column, PP_SYMBOL, SYMBOL_R_PARENTHESIS))
            return pp_sign(0);
        return result;
    } else {
        preprocessor_error("Expected primary expression", t->line, t->column);
        return pp_sign(0);
    }
}

// TODO: expand macros in operator position, e.g. `#define EQ ==` then `#if 1 EQ 1`
static Integer eval_multiplicative_expr(ppContext* ctx, bool skip) {
    Integer result = eval_unary_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    while (!is_eof(t) && t->type == PP_SYMBOL && (t->value == SYMBOL_MUL || t->value == SYMBOL_DIV || t->value == SYMBOL_MOD)) {
        t = pp_get(ctx);  // consume '*', '/', or '%'
        Integer right = eval_unary_expr(ctx, skip);
        usual_convert(result, right);
        if (t->value == SYMBOL_MUL) {
            TVStatus status;
            result = integer_mul(result, right, &status);
            warn_if_overflow(status, t, skip);
        } else {
            TVStatus status;
            if (t->value == SYMBOL_DIV)
                result = integer_div(result, right, &status);
            else
                result = integer_mod(result, right, &status);
            if (status == TV_DIV_BY_ZERO) {
                if (!skip)
                    preprocessor_error(t->value == SYMBOL_DIV ? "Division by zero" : "Modulo by zero", t->line, t->column);
            } else
                warn_if_overflow(status, t, skip);  // INTMAX_MIN / -1
        }
        t = pp_peek(ctx);
    }
    return result;
}

static Integer eval_additive_expr(ppContext* ctx, bool skip) {
    Integer result = eval_multiplicative_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    while (!is_eof(t) && t->type == PP_SYMBOL && (t->value == SYMBOL_ADD || t->value == SYMBOL_SUB)) {
        t = pp_get(ctx);  // consume '+' or '-'
        Integer right = eval_multiplicative_expr(ctx, skip);
        usual_convert(result, right);
        TVStatus status;
        if (t->value == SYMBOL_ADD)
            result = integer_add(result, right, &status);
        else
            result = integer_sub(result, right, &status);
        warn_if_overflow(status, t, skip);
        t = pp_peek(ctx);
    }
    return result;
}

static Integer eval_shift_expr(ppContext* ctx, bool skip) {
    Integer result = eval_additive_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    while (!is_eof(t) && t->type == PP_SYMBOL && (t->value == SYMBOL_L_SHIFT || t->value == SYMBOL_R_SHIFT)) {
        t = pp_get(ctx);  // consume '<<' or '>>'
        Integer right = eval_additive_expr(ctx, skip);
        TVStatus status;
        if (t->value == SYMBOL_L_SHIFT)
            result = integer_shl(result, right, &status);
        else
            result = integer_shr(result, right, &status);
        if (status == TV_SHIFT_NEGATIVE || status == TV_SHIFT_TOO_LARGE) {
            if (!skip)
                preprocessor_warn(status == TV_SHIFT_NEGATIVE ? "Negative shift count" : "Shift count too large", t->line, t->column);
        } else
            warn_if_overflow(status, t, skip);
        t = pp_peek(ctx);
    }
    return result;
}

static Integer eval_relational_expr(ppContext* ctx, bool skip) {
    Integer result = eval_shift_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    while (!is_eof(t) && t->type == PP_SYMBOL && (t->value == SYMBOL_LT || t->value == SYMBOL_GT || t->value == SYMBOL_LE || t->value == SYMBOL_GE)) {
        t = pp_get(ctx);  // consume '<', '>', '<=', '>='
        Integer right = eval_shift_expr(ctx, skip);
        usual_convert(result, right);
        TVCompare cmp = integer_cmp(result, right);
        bool b;
        if (t->value == SYMBOL_LT)
            b = cmp == TV_LESS;
        else if (t->value == SYMBOL_GT)
            b = cmp == TV_GREATER;
        else if (t->value == SYMBOL_LE)
            b = cmp != TV_GREATER;
        else
            b = cmp != TV_LESS;
        result = b ? pp_true : pp_false;
        t = pp_peek(ctx);
    }
    return result;
}

static Integer eval_equality_expr(ppContext* ctx, bool skip) {
    Integer result = eval_relational_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    while (!is_eof(t) && t->type == PP_SYMBOL && (t->value == SYMBOL_EQ || t->value == SYMBOL_NE)) {
        t = pp_get(ctx);  // consume '==' or '!='
        Integer right = eval_relational_expr(ctx, skip);
        usual_convert(result, right);
        bool eq = integer_cmp(result, right) == TV_EQUAL;
        result = ((t->value == SYMBOL_EQ) == eq) ? pp_true : pp_false;
        t = pp_peek(ctx);
    }
    return result;
}

static Integer eval_and_expr(ppContext* ctx, bool skip) {
    Integer result = eval_equality_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    while (!is_eof(t) && t->type == PP_SYMBOL && t->value == SYMBOL_BITWISE_AND) {
        pp_get(ctx);  // consume '&'
        Integer right = eval_equality_expr(ctx, skip);
        usual_convert(result, right);
        result = integer_and(result, right);
        t = pp_peek(ctx);
    }
    return result;
}

static Integer eval_exclusive_or_expr(ppContext* ctx, bool skip) {
    Integer result = eval_and_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    while (!is_eof(t) && t->type == PP_SYMBOL && t->value == SYMBOL_XOR) {
        pp_get(ctx);  // consume '^'
        Integer right = eval_and_expr(ctx, skip);
        usual_convert(result, right);
        result = integer_xor(result, right);
        t = pp_peek(ctx);
    }
    return result;
}

static Integer eval_inclusive_or_expr(ppContext* ctx, bool skip) {
    Integer result = eval_exclusive_or_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    while (!is_eof(t) && t->type == PP_SYMBOL && t->value == SYMBOL_BITWISE_OR) {
        pp_get(ctx);  // consume '|'
        Integer right = eval_exclusive_or_expr(ctx, skip);
        usual_convert(result, right);
        result = integer_or(result, right);
        t = pp_peek(ctx);
    }
    return result;
}

static Integer eval_logic_and_expr(ppContext* ctx, bool skip) {
    Integer result = eval_inclusive_or_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    while (!is_eof(t) && t->type == PP_SYMBOL && t->value == SYMBOL_LOGICAL_AND) {
        pp_get(ctx);  // consume '&&'
        if (is_true(result))
            result = pp_bool(eval_inclusive_or_expr(ctx, skip));
        else {
            eval_inclusive_or_expr(ctx, true);  // skip the right side
            result = pp_false;
        }
        t = pp_peek(ctx);
    }
    return result;
}

static Integer eval_logic_or_expr(ppContext* ctx, bool skip) {
    Integer result = eval_logic_and_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    while (!is_eof(t) && t->type == PP_SYMBOL && t->value == SYMBOL_LOGICAL_OR) {
        pp_get(ctx);  // consume '||'
        if (!is_true(result))
            result = pp_bool(eval_logic_and_expr(ctx, skip));
        else {
            eval_logic_and_expr(ctx, true);  // skip the right side
            result = pp_true;
        }
        t = pp_peek(ctx);
    }
    return result;
}

static Integer eval_conditional_expr(ppContext* ctx, bool skip) {
    Integer result = eval_logic_or_expr(ctx, skip);
    ppToken* t = pp_peek(ctx);
    if (!is_eof(t) && t->type == PP_SYMBOL && t->value == SYMBOL_QUESTION) {
        pp_get(ctx);  // consume '?'
        Integer skipped = integer_cast(pp_sign(0), TARGET_MAXINT_BITS, result.is_unsigned);
        if (is_true(result)) {
            result = eval_conditional_expr(ctx, skip);
            t = pp_peek(ctx);
            if (!expect_token(ctx, "Expected : in conditional expression", t->line, t->column, PP_SYMBOL, SYMBOL_COLON))
                result = pp_sign(0);
            else
                skipped = eval_conditional_expr(ctx, true);  // skip the false branch
        } else {
            skipped = eval_conditional_expr(ctx, true);  // skip the true branch
            t = pp_peek(ctx);
            if (!expect_token(ctx, "Expected : in conditional expression", t->line, t->column, PP_SYMBOL, SYMBOL_COLON))
                result = pp_sign(0);
            else
                result = eval_conditional_expr(ctx, skip);
        }
        if (skipped.is_unsigned && !result.is_unsigned)
            result = integer_cast(result, TARGET_MAXINT_BITS, true);
    }
    return result;
}

bool eval_conditional(ppContext* ctx, bool* eval_error) {
    has_error = false;
    bool result = is_true(eval_conditional_expr(ctx, false));
    ppToken* t = pp_peek(ctx);
    if (!is_eof(t) && t->type != PP_NEWLINE)
        preprocessor_error("Unexpected token after conditional expression", t->line, t->column);
    if (has_error) {
        *eval_error = true;
        return false;
    }
    return result;
}
