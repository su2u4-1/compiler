#include "lexer.h"

#include "preprocessor.h"
#include "target.h"

static string is_keyword(string str) {
    for (size_t i = 0; i < keyword_count; ++i)
        if (str == keywordList[i])
            return keywordList[i];
    return NULL;
}

static Token* create_token(TokenType type, ppToken* t) {
    Token* token = create_struct(Token);
    token->line = t->line;
    token->column = t->column;
    token->type = type;
    token->value = t->value;
    memset(&token->literal, 0, sizeof(token->literal));
    token->filename = t->filename;
    token->space_before = t->space_before;
    token->at_line_start = t->at_line_start;
    if (type == TOKEN_IDENTIFIER) {
        string keyword = is_keyword(t->value);
        if (keyword != NULL) {
            token->type = TOKEN_KEYWORD;
            token->value = keyword;
        }
    }
    return token;
}

#define lexer_error(message, t, line_, column_) fprintf(stderr, "[Syntax Error] at %s:%zu:%zu: %s\n", t->filename, t->line + line_, t->column + column_, message)
#define lexer_warn(message, t, line_, column_) fprintf(stderr, "[Syntax Warning] at %s:%zu:%zu: %s\n", t->filename, t->line + line_, t->column + column_, message)

static Token* int_token(ppToken* t) {
    TVStatus status;
    Integer literal = parse_literal_to_integer(t->value, &status);
    if (status == TV_OVERFLOW)
        lexer_warn("Integer constant is too large", t, 0, 0);
    else if (status == TV_LITERAL_FORCED_UNSIGNED)
        lexer_warn("Integer constant is forced to be unsigned", t, 0, 0);
    else if (status == TV_INVALID_LITERAL) {
        lexer_error("Invalid integer constant", t, 0, 0);
        return create_token(TOKEN_SYNTAX_ERROR_NUMBER, t);
    } else if (status != TV_OK)
        assert(false);

    Token* token = create_token(TOKEN_INT, t);
    token->literal.integer = literal;
    return token;
}

static Token* float_token(ppToken* t) {
    TVStatus status;
    Float literal = parse_literal_to_float(t->value, &status);
    if (status == TV_FLOAT_OUT_OF_RANGE)
        lexer_warn("Floating constant is out of range", t, 0, 0);
    else if (status == TV_FLOAT_UNDERFLOW)
        lexer_warn("Floating constant is too small and underflows to zero", t, 0, 0);
    else if (status == TV_INVALID_LITERAL) {
        lexer_error("Invalid floating constant", t, 0, 0);
        return create_token(TOKEN_SYNTAX_ERROR_NUMBER, t);
    } else if (status != TV_OK)
        assert(false);

    Token* token = create_token(TOKEN_FLOAT, t);
    token->literal.floating = literal;
    return token;
}

static Token* number_token(ppToken* t) {
    string C = t->value;
    if (strchr(C, '.') != NULL || strpbrk(C, (C[0] == '0' && (C[1] == 'x' || C[1] == 'X')) ? "pP" : "eE") != NULL)
        return float_token(t);
    return int_token(t);
}

static void report_escape(StringCharEscapeResult result, size_t pos, void* ctx) {
    ppToken* t = (ppToken*)ctx;
    if (result == ESC_OK) return;
    if (is_error_escape(result))
        lexer_error(escape_message(result), t, 0, pos);
    else
        lexer_warn(escape_message(result), t, 0, pos);
}

static Token* char_token(ppToken* t) {
    bool has_error = false;
    int literal = decode_char_literal(t->value, &has_error, report_escape, (void*)t);
    if (has_error)
        return create_token(TOKEN_SYNTAX_ERROR_CHAR, t);

    Token* token = create_token(TOKEN_CHAR, t);
    token->literal.integer = intmax_to_integer(literal, INT_SIZE * 8, NULL);
    return token;
}

static Token* string_token(ppToken* t) {
    StringLiteral literal = decode_string_literal(t->value, report_escape, (void*)t);
    if (literal.data == NULL && literal.length == 0)
        return create_token(TOKEN_SYNTAX_ERROR_STRING, t);

    Token* token = create_token(TOKEN_STRING, t);
    token->literal.str = literal;
    return token;
}

static list(Token*) splice_adjacent_string(list(Token*) tokens) {
    list(Token*) result = create_list(Token*);
    ListNode* n = tokens->head;
    while (n != NULL) {
        Token* first = (Token*)n->data;
        append(result, first);
        ListNode* end = n;
        size_t value_len = 0;
        size_t data_len = 0;
        for (; end != NULL && end->data != NULL && ((Token*)end->data)->type == TOKEN_STRING; end = end->next) {
            value_len += strlen(((Token*)end->data)->value);
            data_len += ((Token*)end->data)->literal.str.length;
        }
        if (end == n || end == n->next) {
            n = n->next;
            continue;
        }
        char* value = (char*)malloc(value_len);
        char* data = (char*)malloc(data_len + 1);
        if (value == NULL || data == NULL) {
            fprintf(stderr, "[lexer Fatal] at <splice_adjacent_string>: Cannot allocate memory\n");
            abort();
        }
        value_len = 0;
        data_len = 0;
        for (; n != end; n = n->next) {
            Token* t = (Token*)n->data;
            size_t len = strlen(t->value);
            memcpy(value + value_len, t->value, len);
            memcpy(data + data_len, t->literal.str.data, t->literal.str.length);
            value_len += len;
            data_len += t->literal.str.length;
        }
        first->value = create_string(value, value_len);
        first->literal.str.data = create_string(data, data_len);
        first->literal.str.length = data_len;
        free(value);
        free(data);
    }
    return result;
}

list(Token*) pp_to_tokens(list(ppToken*) pp_tokens) {
    list(Token*) tokens = create_list(Token*);
    foreach (ppToken*, t, pp_tokens) {
        switch (t->type) {
            case PP_IDENTIFIER:
                append(tokens, create_token(TOKEN_IDENTIFIER, t));
                break;
            case PP_NUMBER:
                append(tokens, number_token(t));
                break;
            case PP_CHAR:
                append(tokens, char_token(t));
                break;
            case PP_STRING:
                append(tokens, string_token(t));
                break;
            case PP_SYMBOL:
                append(tokens, create_token(TOKEN_SYMBOL, t));
                break;
            case PP_EOF:
                append(tokens, create_token(TOKEN_EOF, t));
                return splice_adjacent_string(tokens);
            case PP_OTHER:
            case PP_PLACE_MARKER:
            case PP_HEADER_NAME:
                assert(false);
            case PP_NEWLINE:
            default:
                break;
        }
    }
    return splice_adjacent_string(tokens);
}
