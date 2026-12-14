#include "semantic.h"

#include "lexer.h"
#include "lib.h"
#include "target.h"

#define semantic_error(token, msg) report_error(ctx, (token), (msg), false)
#define semantic_warn(token, msg) report_error(ctx, (token), (msg), true)
#define is_char_type(type_) ((type_)->type_kind == TYPE_CHAR || (type_)->type_kind == TYPE_S_CHAR || (type_)->type_kind == TYPE_U_CHAR)
#define type_size(type_) (((type_)->type_kind == TYPE_STRUCT || (type_)->type_kind == TYPE_UNION) ? (type_)->type.struct_union_type->size : (type_)->size)
#define align_up(v, a) (((v) + (a) - 1) / (a) * (a))
#define is_arithmetic_type(type) (is_integer_type(type) || is_floating_type(type))
#define is_scalar_type(type) (is_arithmetic_type(type) || (type)->type_kind == TYPE_POINTER)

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

static void print_string_literal(FILE* out, StringLiteral str) {
    fputc('"', out);
    for (size_t i = 0; i < str.length; i++) {
        unsigned char c = (unsigned char)str.data[i];
        if (c == '"' || c == '\\') fprintf(out, "\\%c", c);
        else if (c >= 0x20 && c < 0x7F) fputc(c, out);
        else fprintf(out, "\\%03o", c);
    }
    fputc('"', out);
}

static void report_error(Semantic* ctx, Token* token, char* msg, bool is_warning) {
    if (is_warning)
        fprintf(stderr, "[Semantic warning] at %s:%zu:%zu: %s\n", token->filename, token->line, token->column, msg);
    else {
        fprintf(stderr, "[Semantic error] at %s:%zu:%zu: %s\n", token->filename, token->line, token->column, msg);
        ctx->error_count++;
    }
}

static void static_assert_report(Semantic* ctx, Token* token, StringLiteral str) {
    ctx->error_count++;
    fprintf(stderr, "[Static assertion failed] at %s:%zu:%zu: ", token->filename, token->line, token->column);
    print_string_literal(stderr, str);
    fputc('\n', stderr);
}

static IR_Scope* create_scope(IR_Scope* parent, IR_ScopeKind kind) {
    IR_Scope* scope = create_struct(IR_Scope);
    *scope = (IR_Scope){.parent = parent, .kind = kind, .names = create_list(IR_Symbol*), .tags = create_list(IR_Symbol*)};
    return scope;
}

static IR_Symbol* create_symbol(Token* token, string name, IR_Type* type, IR_SymbolKind kind) {
    IR_Symbol* symbol = create_struct(IR_Symbol);
    *symbol = (IR_Symbol){.token = token, .name = name, .type = type, .kind = kind, .linkage = LINKAGE_NONE};
    return symbol;
}

static IR_Symbol* find_symbol(IR_Scope* scope, string name, bool search_names, bool current_only) {
    assert(scope != NULL);
    assert(name != NULL);
    IR_Scope* s = scope;
    while (s != NULL) {
        foreach (IR_Symbol*, symbol, (search_names ? s->names : s->tags)) {
            if (symbol->name == name)
                return symbol;
        }
        if (current_only)
            break;
        s = s->parent;
    }
    return NULL;
}

static IR_Symbol* declare_name(Semantic* ctx, Token* id, IR_Type* type, IR_SymbolKind kind, string storage) {
    return NULL;  // placeholder
}

static bool eval_const_int(IR_Expression* expr, intmax_t* out) {
    return false;  // placeholder
}

static bool is_complete_type(IR_Type* type) {
    if (type->type_kind == TYPE_VOID)
        return false;
    else if (type->type_kind == TYPE_STRUCT || type->type_kind == TYPE_UNION)
        return type->type.struct_union_type->members != NULL;
    else if (type->type_kind == TYPE_ENUM)
        return type->type.enum_type->items != NULL;
    else if (type->type_kind == TYPE_ARRAY)
        return type->type.array.length != 0;
    else
        return true;
}

static IR_Expression* value_convert(IR_Expression* expr) {
    return NULL;  // placeholder
}
static IR_Type* integer_promote(IR_Type* type) {
    return NULL;  // placeholder
}
static IR_Type* usual_arith_convert(IR_Type* a, IR_Type* b) {
    return NULL;  // placeholder
}
static IR_Type* compatible_type(IR_Type* a, IR_Type* b, bool exact) {
    return NULL;  // placeholder
}
static IR_Expression* cast_to(IR_Expression* expr, IR_Type* type) {
    return NULL;  // placeholder
}
static IR_Expression* convert_for_assignment(Semantic* ctx, IR_Expression* expr, IR_Type* target_type, Token* token) {
    return NULL;  // placeholder
}

static bool is_integer_type(IR_Type* type) {
    if (type->type_kind == TYPE_BOOL) return true;
    if (type->type_kind == TYPE_CHAR) return true;
    if (type->type_kind == TYPE_U_CHAR) return true;
    if (type->type_kind == TYPE_S_CHAR) return true;
    if (type->type_kind == TYPE_SHORT) return true;
    if (type->type_kind == TYPE_U_SHORT) return true;
    if (type->type_kind == TYPE_INT) return true;
    if (type->type_kind == TYPE_U_INT) return true;
    if (type->type_kind == TYPE_LONG) return true;
    if (type->type_kind == TYPE_U_LONG) return true;
    if (type->type_kind == TYPE_LONG_LONG) return true;
    if (type->type_kind == TYPE_U_LONG_LONG) return true;
    if (type->type_kind == TYPE_ENUM) return true;
    return false;
}

static bool is_floating_type(IR_Type* type) {
    if (type->type_kind == TYPE_FLOAT) return true;
    if (type->type_kind == TYPE_DOUBLE) return true;
    if (type->type_kind == TYPE_LONG_DOUBLE) return true;
    if (type->type_kind == TYPE_FLOAT_COMPLEX) return true;
    if (type->type_kind == TYPE_DOUBLE_COMPLEX) return true;
    if (type->type_kind == TYPE_LONG_DOUBLE_COMPLEX) return true;
    if (type->type_kind == TYPE_FLOAT_IMAGINARY) return true;
    if (type->type_kind == TYPE_DOUBLE_IMAGINARY) return true;
    if (type->type_kind == TYPE_LONG_DOUBLE_IMAGINARY) return true;
    return false;
}

static IR_Type* create_basic_type(Token* token, IR_TypeKind kind, uintmax_t size, uintmax_t align) {
    IR_Type* type = create_struct(IR_Type);
    *type = (IR_Type){.token = token, .type_kind = kind, .size = size, .align = align};
    return type;
}

static IR_Type* create_size_type(Token* token, bool is_signed) {
    if (is_signed) {
        if (PTRDIFF_SIZE == LONG_SIZE)
            return create_basic_type(token, TYPE_LONG, LONG_SIZE, LONG_ALIGN);
        assert(PTRDIFF_SIZE == LONG_LONG_SIZE);
        return create_basic_type(token, TYPE_LONG_LONG, LONG_LONG_SIZE, LONG_LONG_ALIGN);
    }
    if (SIZE_T_SIZE == UNSIGNED_LONG_SIZE)
        return create_basic_type(token, TYPE_U_LONG, UNSIGNED_LONG_SIZE, UNSIGNED_LONG_ALIGN);
    assert(SIZE_T_SIZE == UNSIGNED_LONG_LONG_SIZE);
    return create_basic_type(token, TYPE_U_LONG_LONG, UNSIGNED_LONG_LONG_SIZE, UNSIGNED_LONG_LONG_ALIGN);
}

static IR_Type* create_pointer_type(Token* token, IR_Type* base) {
    IR_Type* type = create_struct(IR_Type);
    *type = (IR_Type){.token = token, .type.pointer_type = base, .type_kind = TYPE_POINTER, .size = POINTER_SIZE, .align = POINTER_ALIGN};
    return type;
}

static IR_Type* remove_qualifier(IR_Type* type) {
    if (!type->is_const && !type->is_volatile && !type->is_restrict && !type->is_atomic)
        return type;
    IR_Type* result = create_struct(IR_Type);
    *result = *type;
    result->is_const = false;
    result->is_volatile = false;
    result->is_restrict = false;
    result->is_atomic = false;
    return result;
}

static bool is_null_pointer_constant(IR_Expression* expr) {
    intmax_t value;
    if (is_integer_type(expr->type))
        return eval_const_int(expr, &value) && value == 0;
    if (expr->expr_type == EXPR_CAST && expr->type->type_kind == TYPE_POINTER) {
        IR_Type* base = expr->type->type.pointer_type;
        if (base->type_kind == TYPE_VOID && !base->is_const && !base->is_volatile && !base->is_restrict && !base->is_atomic)
            return is_null_pointer_constant(expr->expr.cast);
    }
    return false;
}

static bool has_const_member(IR_Type* type) {
    while (type->type_kind == TYPE_ARRAY)
        type = type->type.array.element_type;
    if (type->type_kind != TYPE_STRUCT && type->type_kind != TYPE_UNION)
        return false;
    foreach (IR_StructUnionDecl*, member, type->type.struct_union_type->members) {
        type = member->type;
        while (type->type_kind == TYPE_ARRAY)
            type = type->type.array.element_type;
        if (type->is_const || has_const_member(type))
            return true;
    }
    return false;
}

static bool check_pointer_arith(Semantic* ctx, IR_Type* ptr_type, Token* token) {
    IR_Type* base = ptr_type->type.pointer_type;
    if (base->type_kind != TYPE_VOID && !is_complete_type(base)) {
        semantic_error(token, "Arithmetic on pointer to an incomplete type");
        return false;
    }
    return true;
}

static bool check_modifiable_lvalue(Semantic* ctx, IR_Expression* expr, Token* token) {
    if (!expr->is_lvalue) {
        semantic_error(token, "Expression is not assignable");
        return false;
    }
    if (expr->type->type_kind == TYPE_ARRAY) {
        semantic_error(token, "Array type is not assignable");
        return false;
    }
    if (!is_complete_type(expr->type)) {
        semantic_error(token, "Incomplete type is not assignable");
        return false;
    }
    if (expr->type->is_const || has_const_member(expr->type)) {
        semantic_error(token, "Cannot assign to const-qualified object");
        return false;
    }
    return true;
}

static void update_cursor(InitCursor* cursor) {
    assert(cursor != NULL);
    *cursor = (InitCursor){.node = cursor->node->next, .designator = NULL, .expr = NULL};
    if (cursor->node == NULL)
        return;
    assert(cursor->node->data != NULL);
    list(AST_Designator*) designation = ((AST_InitializerItem*)cursor->node->data)->designation;
    if (!list_empty(designation))
        cursor->designator = designation->head;
}

static ListNode* find_member(list(IR_StructUnionDecl*) members, string name) {
    assert(name != NULL);

    foreach (IR_StructUnionDecl*, decl, members) {
        if (decl->name == name)
            return decl__n;
        if (decl->name == NULL && (decl->type->type_kind == TYPE_STRUCT || decl->type->type_kind == TYPE_UNION)) {
            ListNode* node = find_member(decl->type->type.struct_union_type->members, name);
            if (node != NULL)
                return decl__n;
        }
    }
    return NULL;
}

static IR_StructUnionDecl* find_duplicate_member(list(IR_StructUnionDecl*) outer, list(IR_StructUnionDecl*) inner) {
    foreach (IR_StructUnionDecl*, decl, inner) {
        if (decl->name != NULL) {
            if (find_member(outer, decl->name) != NULL)
                return decl;
        } else if (decl->type->type_kind == TYPE_STRUCT || decl->type->type_kind == TYPE_UNION) {
            IR_StructUnionDecl* dup = find_duplicate_member(outer, decl->type->type.struct_union_type->members);
            if (dup != NULL)
                return dup;
        }
    }
    return NULL;
}

static InitNode* create_init_tree(IR_Type* type) {
    InitNode* node = create_struct(InitNode);
    *node = (InitNode){.token = NULL, .type = type, .offset = 0, .expr = NULL, .member = NULL, .index = 0, .is_set = false, .head = NULL, .tail = NULL, .next = NULL};
    return node;
}

static InitNode* get_child(InitNode* parent, uintmax_t index, IR_StructUnionDecl* member, IR_Type* type, uintmax_t offset, Token* token) {
    assert(parent != NULL);
    assert(type != NULL);
    assert((parent->type->type_kind == TYPE_ARRAY) == (member == NULL));

    if (parent->head == NULL || parent->tail == NULL) {
        InitNode* child = create_struct(InitNode);
        *child = (InitNode){.token = token, .type = type, .offset = offset, .expr = NULL, .member = member, .index = index, .is_set = false, .head = NULL, .tail = NULL, .next = NULL};
        parent->head = child;
        parent->tail = child;
        return child;
    }

    InitNode *l = NULL, *r = NULL;
    if (parent->type->type_kind == TYPE_ARRAY && parent->tail != NULL && index > parent->tail->index)
        l = parent->tail;
    else {
        for (InitNode* child = parent->head; child != NULL; child = child->next) {
            if (parent->type->type_kind == TYPE_ARRAY) {
                if (child->index > index && r == NULL) {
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
    InitNode* child = create_struct(InitNode);
    *child = (InitNode){.token = token, .type = type, .offset = offset, .expr = NULL, .member = NULL, .index = 0, .is_set = false, .head = NULL, .tail = NULL, .next = NULL};
    if (parent->type->type_kind == TYPE_ARRAY) {
        child->index = index;
        child->next = r;
        if (l != NULL)
            l->next = child;
        else
            parent->head = child;
        if (r == NULL)
            parent->tail = child;
    } else {
        child->member = member;
        if (parent->type->type_kind == TYPE_UNION)
            parent->tail = NULL;
        if (parent->tail == NULL) {
            parent->tail = child;
            parent->head = child;
        } else {
            parent->tail->next = child;
            parent->tail = child;
        }
    }
    return child;
}

static void convert_init_tree(InitNode* tree, bool has_base, list(IR_Initializer*) result) {
    assert(tree != NULL);
    assert(result != NULL);

    if (tree->expr != NULL || (tree->is_set && has_base)) {
        IR_Initializer* init = create_struct(IR_Initializer);
        *init = (IR_Initializer){.token = tree->token, .offset = tree->offset, .size = type_size(tree->type), .expr = tree->expr, .bitfield_size = 0, .bit_offset = 0};
        if (tree->member != NULL) {
            init->bitfield_size = tree->member->bitfield_size;
            init->bit_offset = tree->member->bit_offset;
        }
        append(result, init);
        has_base = tree->expr != NULL;
    }
    for (InitNode* child = tree->head; child != NULL; child = child->next)
        convert_init_tree(child, has_base, result);
}

static uintmax_t get_type_size(IR_Type* type) {
    switch (type->type_kind) {
        case TYPE_VOID: return VOID_SIZE;
        case TYPE_CHAR: return CHAR_SIZE;
        case TYPE_S_CHAR: return SIGNED_CHAR_SIZE;
        case TYPE_U_CHAR: return UNSIGNED_CHAR_SIZE;
        case TYPE_SHORT: return SHORT_SIZE;
        case TYPE_U_SHORT: return UNSIGNED_SHORT_SIZE;
        case TYPE_INT: return INT_SIZE;
        case TYPE_U_INT: return UNSIGNED_INT_SIZE;
        case TYPE_LONG: return LONG_SIZE;
        case TYPE_U_LONG: return UNSIGNED_LONG_SIZE;
        case TYPE_LONG_LONG: return LONG_LONG_SIZE;
        case TYPE_U_LONG_LONG: return UNSIGNED_LONG_LONG_SIZE;
        case TYPE_FLOAT: return FLOAT_SIZE;
        case TYPE_DOUBLE: return DOUBLE_SIZE;
        case TYPE_LONG_DOUBLE: return LONG_DOUBLE_SIZE;
        case TYPE_BOOL: return BOOL_SIZE;
        case TYPE_FLOAT_COMPLEX: return FLOAT_COMPLEX_SIZE;
        case TYPE_DOUBLE_COMPLEX: return DOUBLE_COMPLEX_SIZE;
        case TYPE_LONG_DOUBLE_COMPLEX: return LONG_DOUBLE_COMPLEX_SIZE;
        case TYPE_FLOAT_IMAGINARY: return FLOAT_IMAGINARY_SIZE;
        case TYPE_DOUBLE_IMAGINARY: return DOUBLE_IMAGINARY_SIZE;
        case TYPE_LONG_DOUBLE_IMAGINARY: return LONG_DOUBLE_IMAGINARY_SIZE;
        case TYPE_POINTER: return POINTER_SIZE;
        case TYPE_ARRAY: return get_type_size(type->type.array.element_type) * type->type.array.length;
        case TYPE_FUNCTION: return 0;  // functions do not have a size
        case TYPE_STRUCT: return type->type.struct_union_type->size;
        case TYPE_UNION: return type->type.struct_union_type->size;
        case TYPE_ENUM: return ENUM_SIZE;
        default: assert(false);
    }
}

static uintmax_t get_type_align(IR_Type* type) {
    switch (type->type_kind) {
        case TYPE_VOID: return VOID_ALIGN;
        case TYPE_CHAR: return CHAR_ALIGN;
        case TYPE_S_CHAR: return SIGNED_CHAR_ALIGN;
        case TYPE_U_CHAR: return UNSIGNED_CHAR_ALIGN;
        case TYPE_SHORT: return SHORT_ALIGN;
        case TYPE_U_SHORT: return UNSIGNED_SHORT_ALIGN;
        case TYPE_INT: return INT_ALIGN;
        case TYPE_U_INT: return UNSIGNED_INT_ALIGN;
        case TYPE_LONG: return LONG_ALIGN;
        case TYPE_U_LONG: return UNSIGNED_LONG_ALIGN;
        case TYPE_LONG_LONG: return LONG_LONG_ALIGN;
        case TYPE_U_LONG_LONG: return UNSIGNED_LONG_LONG_ALIGN;
        case TYPE_FLOAT: return FLOAT_ALIGN;
        case TYPE_DOUBLE: return DOUBLE_ALIGN;
        case TYPE_LONG_DOUBLE: return LONG_DOUBLE_ALIGN;
        case TYPE_BOOL: return BOOL_ALIGN;
        case TYPE_FLOAT_COMPLEX: return FLOAT_COMPLEX_ALIGN;
        case TYPE_DOUBLE_COMPLEX: return DOUBLE_COMPLEX_ALIGN;
        case TYPE_LONG_DOUBLE_COMPLEX: return LONG_DOUBLE_COMPLEX_ALIGN;
        case TYPE_FLOAT_IMAGINARY: return FLOAT_IMAGINARY_ALIGN;
        case TYPE_DOUBLE_IMAGINARY: return DOUBLE_IMAGINARY_ALIGN;
        case TYPE_LONG_DOUBLE_IMAGINARY: return LONG_DOUBLE_IMAGINARY_ALIGN;
        case TYPE_POINTER: return POINTER_ALIGN;
        case TYPE_ARRAY: return get_type_align(type->type.array.element_type);
        case TYPE_FUNCTION: return 0;  // functions do not have a size
        case TYPE_STRUCT: return type->type.struct_union_type->align;
        case TYPE_UNION: return type->type.struct_union_type->align;
        case TYPE_ENUM: return ENUM_ALIGN;
        default: assert(false);
    }
}

static bool get_size_align(Semantic* ctx, IR_Type* type, bool is_sizeof, Token* token, uintmax_t* out) {
    if (type->type_kind == TYPE_VOID || type->type_kind == TYPE_FUNCTION) {
        semantic_warn(token, "Invalid application of sizeof or _Alignof to a void or function type");
        *out = 1;
        return true;
    }
    if (!is_complete_type(type)) {
        semantic_error(token, "Invalid application of sizeof or _Alignof to an incomplete type");
        return false;
    }
    if (is_sizeof)
        *out = get_type_size(type);
    else
        *out = get_type_align(type);
    return true;
}

static void check_const_right(Semantic* ctx, bool is_shift, IR_Type* left_type, IR_Expression* right, Token* token) {
    intmax_t value;
    if (!is_integer_type(right->type) || !eval_const_int(right, &value))
        return;
    if (is_shift) {
        if (value < 0)
            semantic_warn(token, "Shift count is negative");
        else if ((uintmax_t)value >= get_type_size(left_type) * 8)
            semantic_warn(token, "Shift count >= width of type");
    } else if (value == 0)
        semantic_warn(token, "Division by zero");
}

static void analyze_generic_association(Semantic* ctx, AST_GenericAssociation* node) {}

static IR_Expression* analyze_primary_expression(Semantic* ctx, AST_PrimaryExpression* node) {
    return NULL;  // placeholder
}

static IR_Expression* analyze_postfix_expression(Semantic* ctx, AST_PostfixExpression* node) {
    return NULL;  // placeholder
}

static IR_Type* analyze_type_name(Semantic* ctx, AST_TypeName* node);
static IR_Expression* analyze_cast_expression(Semantic* ctx, AST_CastExpression* node);
static IR_Expression* analyze_unary_expression(Semantic* ctx, AST_UnaryExpression* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    if (node->expr_type == UNARY_POSTFIX)
        return analyze_postfix_expression(ctx, node->expr.postfix);

    IR_Expression* expr = create_struct(IR_Expression);
    expr->token = node->token;
    if (node->expr_type == UNARY_FUNCTION_LIKE) {
        IR_Type* type = analyze_type_name(ctx, node->expr.function_like.type_name);
        if (type == NULL) return NULL;
        uintmax_t value;
        if (!get_size_align(ctx, type, node->expr.function_like.is_sizeof, node->token, &value))
            return NULL;
        expr->expr_type = EXPR_CONSTANT_INT;
        expr->is_lvalue = false;
        expr->expr.int_value = value;
        expr->type = create_size_type(node->token, false);
    } else if (node->expr_type == UNARY_UNARY_OP) {
        string op = node->expr.unary_op.op;
        IR_Expression* operand = analyze_cast_expression(ctx, node->expr.unary_op.cast_expr);
        if (operand == NULL) return NULL;
        // * | & | + | - | ~ | !
        assert(op == SYMBOL_MUL || op == SYMBOL_BITWISE_AND || op == SYMBOL_ADD || op == SYMBOL_SUB || op == SYMBOL_BITWISE_NOT || op == SYMBOL_LOGICAL_NOT);
        expr->expr_type = EXPR_PREFIX;
        expr->is_lvalue = false;
        expr->expr.prefix.op = op;
        if (op == SYMBOL_BITWISE_AND) {
            if (operand->expr_type == EXPR_MEMBER && operand->expr.member.member->bitfield_size >= 0)
                semantic_error(node->token, "Cannot take address of bit-field");
            else if (operand->expr_type == EXPR_VAR && operand->expr.symbol->is_register)
                semantic_error(node->token, "Cannot take address of register variable");
            else if (!operand->is_lvalue && operand->type->type_kind != TYPE_FUNCTION)
                semantic_error(node->token, "Cannot take address of rvalue");
            else {
                expr->expr.prefix.expr = operand;
                expr->type = create_pointer_type(node->token, operand->type);
                return expr;
            }
            return NULL;
        }

        operand = value_convert(operand);
        IR_Type* type = operand->type;
        bool is_valid;
        if (op == SYMBOL_MUL)
            is_valid = type->type_kind == TYPE_POINTER;
        else if (op == SYMBOL_ADD || op == SYMBOL_SUB)
            is_valid = is_arithmetic_type(type);
        else if (op == SYMBOL_BITWISE_NOT)
            is_valid = is_integer_type(type);
        else
            is_valid = is_scalar_type(type);
        if (!is_valid) {
            semantic_error(node->token, "Invalid operand type for unary operator");
            return NULL;
        }

        if (op == SYMBOL_ADD) {
            operand = cast_to(operand, integer_promote(type));
            operand->token = node->token;
            return operand;
        }
        if (op == SYMBOL_MUL) {
            expr->expr.prefix.expr = operand;
            expr->type = type->type.pointer_type;
            expr->is_lvalue = expr->type->type_kind != TYPE_FUNCTION;
            if (expr->type->type_kind == TYPE_VOID)
                semantic_warn(node->token, "Dereferencing 'void *' pointer");
        } else if (op == SYMBOL_LOGICAL_NOT) {
            expr->expr.prefix.expr = operand;
            expr->type = create_basic_type(node->token, TYPE_INT, INT_SIZE, INT_ALIGN);
        } else {
            expr->type = integer_promote(type);
            expr->expr.prefix.expr = cast_to(operand, expr->type);
        }
    } else if (node->expr_type == UNARY_PREFIX) {
        IR_Expression* operand = analyze_unary_expression(ctx, node->expr.prefix.unary_expr);
        if (operand == NULL) return NULL;
        if (node->expr.prefix.op == KEYWORD_SIZEOF) {
            if (operand->expr_type == EXPR_MEMBER && operand->expr.member.member->bitfield_size >= 0) {
                semantic_error(node->token, "Invalid application of sizeof to a bit-field");
                return NULL;
            }
            uintmax_t value;
            if (!get_size_align(ctx, operand->type, true, node->token, &value))
                return NULL;
            expr->expr_type = EXPR_CONSTANT_INT;
            expr->is_lvalue = false;
            expr->expr.int_value = value;
            expr->type = create_size_type(node->token, false);
        } else if (node->expr.prefix.op == SYMBOL_INCREMENT || node->expr.prefix.op == SYMBOL_DECREMENT) {
            if (!is_scalar_type(operand->type)) {
                semantic_error(node->token, "Invalid operand type for increment or decrement");
                return NULL;
            }
            if (!check_modifiable_lvalue(ctx, operand, node->token))
                return NULL;
            if (operand->type->type_kind == TYPE_POINTER && !check_pointer_arith(ctx, operand->type, node->token))
                return NULL;
            expr->expr_type = EXPR_PREFIX;
            expr->is_lvalue = false;
            expr->expr.prefix.op = node->expr.prefix.op;
            expr->expr.prefix.expr = operand;
            expr->type = remove_qualifier(operand->type);
        } else {
            assert(false);
            return NULL;
        }
    } else {
        assert(false);
        return NULL;
    }

    return expr;
}

static IR_Expression* analyze_cast_expression(Semantic* ctx, AST_CastExpression* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    if (!node->is_cast)
        return analyze_unary_expression(ctx, node->expr.unary_expr);

    IR_Type* type = analyze_type_name(ctx, node->expr.cast.type_name);
    if (type == NULL) return NULL;
    IR_Expression* expr = analyze_cast_expression(ctx, node->expr.cast.cast_expr);
    if (expr == NULL) return NULL;
    expr = value_convert(expr);

    if ((type->type_kind == TYPE_STRUCT || type->type_kind == TYPE_UNION) && compatible_type(remove_qualifier(type), remove_qualifier(expr->type), false) != NULL) {
        semantic_warn(node->token, "Cast to the same struct or union type");
        return expr;
    }
    if (type->type_kind != TYPE_VOID && (!is_scalar_type(type) || !is_scalar_type(expr->type) || (type->type_kind == TYPE_POINTER && is_floating_type(expr->type)) || (is_floating_type(type) && expr->type->type_kind == TYPE_POINTER))) {
        semantic_error(node->token, "Invalid type conversion in cast expression");
        return NULL;
    }

    expr = cast_to(expr, type);
    expr->token = node->token;
    expr->is_lvalue = false;
    expr->type = type;

    return expr;
}

static IR_Expression* analyze_binary_expression(Semantic* ctx, AST_BinaryExpression* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    if (node->is_cast)
        return analyze_cast_expression(ctx, node->expr.cast);

    IR_Expression* expr = create_struct(IR_Expression);
    expr->token = node->token;
    expr->expr_type = EXPR_BINARY;
    expr->is_lvalue = false;
    string op = node->expr.binary.op;
    // || | && | | | ^ | & | == | != | < | > | <= | >= | << | >> | + | - | * | / | %
    assert(op == SYMBOL_LOGICAL_OR || op == SYMBOL_LOGICAL_AND || op == SYMBOL_BITWISE_OR || op == SYMBOL_XOR || op == SYMBOL_BITWISE_AND || op == SYMBOL_EQ || op == SYMBOL_NE || op == SYMBOL_LT || op == SYMBOL_GT || op == SYMBOL_LE || op == SYMBOL_GE || op == SYMBOL_L_SHIFT || op == SYMBOL_R_SHIFT || op == SYMBOL_ADD || op == SYMBOL_SUB || op == SYMBOL_MUL || op == SYMBOL_DIV || op == SYMBOL_MOD);
    expr->expr.binary.op = op;
    IR_Expression* left = analyze_binary_expression(ctx, node->expr.binary.left);
    IR_Expression* right = analyze_binary_expression(ctx, node->expr.binary.right);
    if (left == NULL || right == NULL) return NULL;
    left = value_convert(left);
    right = value_convert(right);

    bool left_is_ptr = left->type->type_kind == TYPE_POINTER;
    bool right_is_ptr = right->type->type_kind == TYPE_POINTER;
    bool use_same_type = false;
    if (op == SYMBOL_LOGICAL_OR || op == SYMBOL_LOGICAL_AND) {  // && | ||
        if (!is_scalar_type(left->type) || !is_scalar_type(right->type)) {
            semantic_error(node->token, "Invalid operands for `&&` or `||` operator");
            return NULL;
        }
        expr->type = create_basic_type(node->token, TYPE_INT, INT_SIZE, INT_ALIGN);
    } else if (op == SYMBOL_EQ || op == SYMBOL_NE || op == SYMBOL_LT || op == SYMBOL_GT || op == SYMBOL_LE || op == SYMBOL_GE) {
        // == | != | < | > | <= | >=
        // TODO: relational operators do not allow complex operands
        if (is_arithmetic_type(left->type) && is_arithmetic_type(right->type))
            use_same_type = true;
        else if (left_is_ptr && right_is_ptr) {
            IR_Type* left_base = left->type->type.pointer_type;
            IR_Type* right_base = right->type->type.pointer_type;
            if (((op != SYMBOL_EQ && op != SYMBOL_NE) || (left_base->type_kind != TYPE_VOID && right_base->type_kind != TYPE_VOID)) && compatible_type(remove_qualifier(left_base), remove_qualifier(right_base), false) == NULL)
                semantic_warn(node->token, "Comparison of distinct pointer types");
        } else if ((op == SYMBOL_EQ || op == SYMBOL_NE) && left_is_ptr && is_null_pointer_constant(right))
            right = cast_to(right, left->type);
        else if ((op == SYMBOL_EQ || op == SYMBOL_NE) && is_null_pointer_constant(left) && right_is_ptr)
            left = cast_to(left, right->type);
        else if ((left_is_ptr && is_integer_type(right->type)) || (is_integer_type(left->type) && right_is_ptr))
            semantic_warn(node->token, "Comparison between pointer and integer");
        else {
            semantic_error(node->token, "Invalid operands for relational operator");
            return NULL;
        }
        expr->type = create_basic_type(node->token, TYPE_INT, INT_SIZE, INT_ALIGN);
    } else if (op == SYMBOL_L_SHIFT || op == SYMBOL_R_SHIFT) {  // << | >>
        if (is_integer_type(left->type) && is_integer_type(right->type)) {
            expr->type = integer_promote(left->type);
            check_const_right(ctx, true, expr->type, right, node->token);
            left = cast_to(left, expr->type);
            right = cast_to(right, integer_promote(right->type));
        } else {
            semantic_error(node->token, "Invalid operands for shift operator");
            return NULL;
        }
    } else if (op == SYMBOL_ADD) {  // +
        if (left_is_ptr && is_integer_type(right->type)) {
            if (!check_pointer_arith(ctx, left->type, node->token)) return NULL;
            expr->type = left->type;
            right = cast_to(right, create_size_type(node->token, true));
        } else if (is_integer_type(left->type) && right_is_ptr) {
            if (!check_pointer_arith(ctx, right->type, node->token)) return NULL;
            expr->type = right->type;
            left = cast_to(left, create_size_type(node->token, true));
        } else if (is_arithmetic_type(left->type) && is_arithmetic_type(right->type))
            use_same_type = true;
        else {
            semantic_error(node->token, "Invalid operands to binary expression");
            return NULL;
        }
    } else if (op == SYMBOL_SUB) {  // -
        if (left_is_ptr && right_is_ptr) {
            if (compatible_type(remove_qualifier(left->type->type.pointer_type), remove_qualifier(right->type->type.pointer_type), false) == NULL) {
                semantic_error(node->token, "Pointer subtraction of distinct pointer types");
                return NULL;
            }
            if (!check_pointer_arith(ctx, left->type, node->token)) return NULL;
            expr->type = create_size_type(node->token, true);
        } else if (left_is_ptr && is_integer_type(right->type)) {
            if (!check_pointer_arith(ctx, left->type, node->token)) return NULL;
            expr->type = left->type;
            right = cast_to(right, create_size_type(node->token, true));
        } else if (is_arithmetic_type(left->type) && is_arithmetic_type(right->type))
            use_same_type = true;
        else {
            semantic_error(node->token, "Invalid operands to binary expression");
            return NULL;
        }
    } else if (op == SYMBOL_MUL || op == SYMBOL_DIV) {  // * | /
        if (is_arithmetic_type(left->type) && is_arithmetic_type(right->type)) {
            use_same_type = true;
            if (op == SYMBOL_DIV)
                check_const_right(ctx, false, left->type, right, node->token);
        } else {
            semantic_error(node->token, "Invalid operands to binary expression");
            return NULL;
        }
    } else {  // % | & | ^ | |
        if (is_integer_type(left->type) && is_integer_type(right->type)) {
            use_same_type = true;
            if (op == SYMBOL_MOD)
                check_const_right(ctx, false, left->type, right, node->token);
        } else {
            semantic_error(node->token, "Invalid operands to binary expression");
            return NULL;
        }
    }

    if (use_same_type) {
        IR_Type* same_type = usual_arith_convert(left->type, right->type);
        left = cast_to(left, same_type);
        right = cast_to(right, same_type);
        if (expr->type == NULL)
            expr->type = same_type;
    }
    expr->expr.binary.left = left;
    expr->expr.binary.right = right;

    return expr;
}

static IR_Expression* analyze_expression(Semantic* ctx, list(AST_AssignmentExpression*) exprs);
static IR_Expression* analyze_conditional_expression(Semantic* ctx, AST_ConditionalExpression* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    if (node->true_expr == NULL || node->false_expr == NULL) {
        assert(node->true_expr == NULL && node->false_expr == NULL);
        return analyze_binary_expression(ctx, node->binary_expr);
    }

    IR_Expression* expr = create_struct(IR_Expression);
    expr->token = node->token;
    expr->expr_type = EXPR_CONDITIONAL;
    expr->is_lvalue = false;
    IR_Expression* cond_expr = analyze_binary_expression(ctx, node->binary_expr);
    IR_Expression* true_expr = analyze_expression(ctx, node->true_expr);
    IR_Expression* false_expr = analyze_conditional_expression(ctx, node->false_expr);
    if (cond_expr == NULL || true_expr == NULL || false_expr == NULL)
        return NULL;
    cond_expr = value_convert(cond_expr);
    true_expr = value_convert(true_expr);
    false_expr = value_convert(false_expr);
    if (!is_scalar_type(cond_expr->type)) {
        semantic_error(node->token, "Condition of conditional expression must have scalar type");
        return NULL;
    }

    IR_Type* true_type = true_expr->type;
    IR_Type* false_type = false_expr->type;
    bool true_is_ptr = true_type->type_kind == TYPE_POINTER;
    bool false_is_ptr = false_type->type_kind == TYPE_POINTER;
    if (is_arithmetic_type(true_type) && is_arithmetic_type(false_type)) {
        expr->type = usual_arith_convert(true_type, false_type);
        true_expr = cast_to(true_expr, expr->type);
        false_expr = cast_to(false_expr, expr->type);
    } else if (true_is_ptr && false_is_ptr) {
        IR_Type* true_base = true_type->type.pointer_type;
        IR_Type* false_base = false_type->type.pointer_type;
        // TODO: merge qualifiers of both pointed-to types
        if (compatible_type(remove_qualifier(true_base), remove_qualifier(false_base), false) != NULL)
            expr->type = true_type;
        else if (true_base->type_kind == TYPE_VOID)
            expr->type = true_type;
        else if (false_base->type_kind == TYPE_VOID)
            expr->type = false_type;
        else {
            semantic_warn(node->token, "Pointer type mismatch in conditional expression");
            expr->type = create_pointer_type(node->token, create_basic_type(node->token, TYPE_VOID, VOID_SIZE, VOID_ALIGN));
        }
    } else if (true_is_ptr && is_integer_type(false_type)) {
        if (!is_null_pointer_constant(false_expr))
            semantic_warn(node->token, "Pointer/integer type mismatch in conditional expression");
        expr->type = true_type;
        false_expr = cast_to(false_expr, true_type);
    } else if (false_is_ptr && is_integer_type(true_type)) {
        if (!is_null_pointer_constant(true_expr))
            semantic_warn(node->token, "Pointer/integer type mismatch in conditional expression");
        expr->type = false_type;
        true_expr = cast_to(true_expr, false_type);
    } else if (true_type->type_kind == TYPE_VOID || false_type->type_kind == TYPE_VOID) {
        if (true_type->type_kind != false_type->type_kind)
            semantic_warn(node->token, "Only one operand of conditional expression is void");
        expr->type = create_basic_type(node->token, TYPE_VOID, VOID_SIZE, VOID_ALIGN);
    } else if ((true_type->type_kind == TYPE_STRUCT || true_type->type_kind == TYPE_UNION) && compatible_type(remove_qualifier(true_type), remove_qualifier(false_type), false) != NULL)
        expr->type = remove_qualifier(true_type);
    else {
        semantic_error(node->token, "Incompatible operand types in conditional expression");
        return NULL;
    }
    expr->expr.conditional.cond_expr = cond_expr;
    expr->expr.conditional.true_expr = true_expr;
    expr->expr.conditional.false_expr = false_expr;

    return expr;
}

static IR_Expression* analyze_assignment_expression(Semantic* ctx, AST_AssignmentExpression* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    if (node->is_conditional)
        return analyze_conditional_expression(ctx, node->expr.cond_expr);

    IR_Expression* expr = create_struct(IR_Expression);
    expr->token = node->token;
    expr->expr_type = EXPR_ASSIGN;
    expr->is_lvalue = false;
    string op = node->expr.binary.op;
    // = | *= | /= | %= | += | -= | <<= | >>= | &= | ^= | |=
    assert(op == SYMBOL_ASSIGN || op == SYMBOL_MUL_ASSIGN || op == SYMBOL_DIV_ASSIGN || op == SYMBOL_MOD_ASSIGN || op == SYMBOL_ADD_ASSIGN || op == SYMBOL_SUB_ASSIGN || op == SYMBOL_L_SHIFT_ASSIGN || op == SYMBOL_R_SHIFT_ASSIGN || op == SYMBOL_AND_ASSIGN || op == SYMBOL_XOR_ASSIGN || op == SYMBOL_OR_ASSIGN);
    expr->expr.assign.op = op;
    IR_Expression* left = analyze_unary_expression(ctx, node->expr.binary.left);
    IR_Expression* right = analyze_assignment_expression(ctx, node->expr.binary.right);
    if (left == NULL || right == NULL) return NULL;
    if (!check_modifiable_lvalue(ctx, left, node->token))
        return NULL;
    IR_Type* type = remove_qualifier(left->type);
    right = value_convert(right);

    if (op == SYMBOL_ASSIGN) {
        right = convert_for_assignment(ctx, right, type, node->token);
        if (right == NULL) return NULL;
    } else {
        bool is_ptr = (op == SYMBOL_ADD_ASSIGN || op == SYMBOL_SUB_ASSIGN) && type->type_kind == TYPE_POINTER && is_integer_type(right->type);
        bool is_valid = false;
        if (op == SYMBOL_L_SHIFT_ASSIGN || op == SYMBOL_R_SHIFT_ASSIGN || op == SYMBOL_MOD_ASSIGN || op == SYMBOL_AND_ASSIGN || op == SYMBOL_XOR_ASSIGN || op == SYMBOL_OR_ASSIGN)
            is_valid = is_integer_type(type) && is_integer_type(right->type);
        else
            is_valid = is_ptr || (is_arithmetic_type(type) && is_arithmetic_type(right->type));
        if (!is_valid) {
            semantic_error(node->token, "Invalid operands to compound assignment");
            return NULL;
        }
        if (is_ptr && !check_pointer_arith(ctx, type, node->token))
            return NULL;
        if (op == SYMBOL_L_SHIFT_ASSIGN || op == SYMBOL_R_SHIFT_ASSIGN)
            check_const_right(ctx, true, integer_promote(type), right, node->token);
        else if (op == SYMBOL_DIV_ASSIGN || op == SYMBOL_MOD_ASSIGN)
            check_const_right(ctx, false, type, right, node->token);

        if (is_ptr)
            right = cast_to(right, create_size_type(node->token, true));
        else if (op == SYMBOL_L_SHIFT_ASSIGN || op == SYMBOL_R_SHIFT_ASSIGN)
            right = cast_to(right, integer_promote(right->type));
        else
            right = cast_to(right, usual_arith_convert(type, right->type));
    }
    expr->expr.assign.left = left;
    expr->expr.assign.right = right;
    expr->type = type;

    return expr;
}

static IR_Expression* analyze_expression(Semantic* ctx, list(AST_AssignmentExpression*) exprs) {
    if (list_empty(exprs))
        return NULL;
    if (exprs->head == exprs->tail)
        return analyze_assignment_expression(ctx, peek_front(exprs, AST_AssignmentExpression*));

    list(IR_Expression*) ir_exprs = create_list(IR_Expression*);
    bool has_error = false;
    IR_Expression* last_expr = NULL;
    foreach (AST_AssignmentExpression*, expr, exprs) {
        IR_Expression* ir_expr = analyze_assignment_expression(ctx, expr);
        if (ir_expr != NULL) {
            last_expr = ir_expr;
            append(ir_exprs, ir_expr);
        } else
            has_error = true;
    }
    if (has_error || last_expr == NULL)
        return NULL;

    last_expr = value_convert(last_expr);
    ir_exprs->tail->data = last_expr;
    IR_Expression* result = create_struct(IR_Expression);
    *result = (IR_Expression){.token = last_expr->token, .type = last_expr->type, .expr_type = EXPR_COMMA, .is_lvalue = false, .expr.comma_exprs = ir_exprs};
    return result;
}

static IR_Statement* analyze_statement(Semantic* ctx, AST_Statement* node);
static IR_Statement* analyze_label_stmt(Semantic* ctx, AST_LabeledStatement* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    IR_Statement* stmt = create_struct(IR_Statement);
    stmt->token = node->token;
    IR_Statement** child = NULL;
    switch (node->label_type) {
        case LABEL_IDENTIFIER:
            stmt->stmt_type = IR_STMT_ID_LABEL;
            stmt->stmt.id_label.symbol = declare_name(ctx, node->label.identifier, NULL, SYMBOL_LABEL, NULL);
            child = &stmt->stmt.id_label.stmt;
            break;
        case LABEL_CASE:
            stmt->stmt_type = IR_STMT_CASE_LABEL;
            if (ctx->switch_stmt == NULL) {
                semantic_error(node->token, "Case label not within a switch statement");
                break;
            }
            IR_Expression* expr = analyze_conditional_expression(ctx, node->label.case_stmt);
            if (expr == NULL)
                break;
            if (ctx->switch_stmt->stmt.switch_stmt.cond_expr != NULL)
                expr = cast_to(value_convert(expr), ctx->switch_stmt->stmt.switch_stmt.cond_expr->type);
            if (!eval_const_int(expr, &stmt->stmt.case_label.value)) {
                semantic_error(node->label.case_stmt->token, "Case label expression is not a constant integer");
                break;
            }
            foreach (IR_Statement*, st, ctx->switch_stmt->stmt.switch_stmt.cases) {
                if (st->stmt.case_label.value == stmt->stmt.case_label.value) {
                    semantic_error(node->label.case_stmt->token, "Duplicate case label value");
                    goto break_foreach_in_analyze_label_stmt;
                }
            }
        break_foreach_in_analyze_label_stmt:
            append(ctx->switch_stmt->stmt.switch_stmt.cases, stmt);
            child = &stmt->stmt.case_label.stmt;
            break;
        case LABEL_DEFAULT:
            stmt->stmt_type = IR_STMT_DEFAULT_LABEL;
            if (ctx->switch_stmt == NULL) {
                semantic_error(node->token, "Default label not within a switch statement");
                break;
            }
            if (ctx->switch_stmt->stmt.switch_stmt.default_stmt != NULL) {
                semantic_error(node->token, "Multiple default labels in one switch statement");
                break;
            }
            ctx->switch_stmt->stmt.switch_stmt.default_stmt = stmt;
            child = &stmt->stmt.default_label;
            break;
        default: assert(false); return NULL;
    }
    IR_Statement* s = analyze_statement(ctx, node->stmt);
    if (child == NULL)
        return s;
    *child = s;
    return stmt;
}

static list(IR_Decl*) analyze_var_decl(Semantic* ctx, AST_VarDecl* node);
static IR_CompoundStatement* analyze_compound_stmt(Semantic* ctx, list(AST_DeclStmt*) stmts, Token* token, IR_Scope* scope) {
    IR_CompoundStatement* result = create_struct(IR_CompoundStatement);
    result->token = token;
    result->statements = create_list(IR_Statement*);
    result->scope = scope;

    IR_Scope* prev_scope = ctx->scope;
    ctx->scope = scope;
    foreach (AST_DeclStmt*, item, stmts) {
        if (item->is_var_decl) {
            foreach (IR_Decl*, decl, analyze_var_decl(ctx, item->item.var_decl)) {
                IR_Statement* stmt = create_struct(IR_Statement);
                *stmt = (IR_Statement){.token = decl->token, .stmt.decl = decl, .stmt_type = IR_STMT_DECL};
                append(result->statements, stmt);
            }
        } else {
            IR_Statement* stmt = analyze_statement(ctx, item->item.statement);
            if (stmt != NULL)
                append(result->statements, stmt);
        }
    }
    ctx->scope = prev_scope;

    return result;
}

static IR_Statement* analyze_expression_stmt(Semantic* ctx, list(AST_AssignmentExpression*) exprs, Token* token) {
    if (list_empty(exprs)) {
        IR_Statement* stmt = create_struct(IR_Statement);
        stmt->token = token;
        stmt->stmt_type = IR_STMT_EXPRESSION;
        stmt->stmt.expr = NULL;
        return stmt;
    }
    IR_Expression* expr = analyze_expression(ctx, exprs);
    IR_Statement* stmt = create_struct(IR_Statement);
    if (expr == NULL)
        stmt->token = token;
    else
        stmt->token = expr->token;
    stmt->stmt_type = IR_STMT_EXPRESSION;
    stmt->stmt.expr = expr;
    return stmt;
}

static IR_Statement* analyze_selection_stmt(Semantic* ctx, AST_SelectionStatement* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    IR_Statement* stmt = create_struct(IR_Statement);
    stmt->token = node->token;
    if (node->is_switch) {
        stmt->stmt_type = IR_STMT_SWITCH;
        stmt->stmt.switch_stmt.cases = create_list(IR_Statement*);
        stmt->stmt.switch_stmt.default_stmt = NULL;
        IR_Expression* cond = analyze_expression(ctx, node->selection.switch_stmt.cond_expr);
        if (cond != NULL) {
            cond = value_convert(cond);
            if (!is_integer_type(cond->type))
                semantic_error(cond->token, "Switch condition must have integer type");
            else
                cond = cast_to(cond, integer_promote(cond->type));
        }
        stmt->stmt.switch_stmt.cond_expr = cond;
        IR_Statement* prev_switch = ctx->switch_stmt;
        IR_Statement* prev_break = ctx->break_stmt;
        ctx->switch_stmt = stmt;
        ctx->break_stmt = stmt;
        IR_Statement* body = analyze_statement(ctx, node->selection.switch_stmt.stmt);
        ctx->switch_stmt = prev_switch;
        ctx->break_stmt = prev_break;
        if (body == NULL) return NULL;
        stmt->stmt.switch_stmt.body = body;
    } else {
        assert(node->selection.if_stmt.cond_expr != NULL);
        assert(node->selection.if_stmt.then_stmt != NULL);
        stmt->stmt_type = IR_STMT_IF;
        IR_Expression* cond = analyze_expression(ctx, node->selection.if_stmt.cond_expr);
        if (cond != NULL) {
            cond = value_convert(cond);
            if (!is_scalar_type(cond->type))
                semantic_error(cond->token, "If condition must have scalar type");
        }
        stmt->stmt.if_stmt.cond_expr = cond;
        stmt->stmt.if_stmt.then_stmt = analyze_statement(ctx, node->selection.if_stmt.then_stmt);
        stmt->stmt.if_stmt.else_stmt = NULL;
        if (node->selection.if_stmt.else_stmt != NULL)
            stmt->stmt.if_stmt.else_stmt = analyze_statement(ctx, node->selection.if_stmt.else_stmt);
    }
    return stmt;
}

static IR_Statement* analyze_iteration_stmt(Semantic* ctx, AST_IterationStatement* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    IR_Statement* stmt = create_struct(IR_Statement);
    stmt->token = node->token;
    stmt->stmt_type = IR_STMT_DO_WHILE;
    switch (node->loop_type) {
        case LOOP_WHILE:
            stmt->stmt_type = IR_STMT_WHILE;
            __attribute__((fallthrough));
        case LOOP_DO_WHILE:
            stmt->stmt.while_stmt.cond_expr = analyze_expression(ctx, node->loop.while_stmt.expr);
            if (stmt->stmt.while_stmt.cond_expr != NULL) {
                stmt->stmt.while_stmt.cond_expr = value_convert(stmt->stmt.while_stmt.cond_expr);
                if (!is_scalar_type(stmt->stmt.while_stmt.cond_expr->type))
                    semantic_error(stmt->stmt.while_stmt.cond_expr->token, "Loop condition must have scalar type");
            }
            IR_Statement* prev_loop1 = ctx->loop_stmt;
            IR_Statement* prev_break1 = ctx->break_stmt;
            ctx->loop_stmt = stmt;
            ctx->break_stmt = stmt;
            stmt->stmt.while_stmt.body = analyze_statement(ctx, node->loop.while_stmt.stmt);
            ctx->loop_stmt = prev_loop1;
            ctx->break_stmt = prev_break1;
            if (stmt->stmt.while_stmt.cond_expr == NULL) return NULL;
            break;
        case LOOP_FOR:
            ctx->scope = create_scope(ctx->scope, SCOPE_BLOCK);
            stmt->stmt_type = IR_STMT_FOR;
            stmt->stmt.for_stmt.init_decls = NULL;
            stmt->stmt.for_stmt.init_expr = NULL;
            bool has_error = false;
            if (node->loop.for_stmt.is_init_decl) {
                AST_VarDecl* init_decl = node->loop.for_stmt.init.init_decl;
                if (!init_decl->is_static_assert_decl) {
                    foreach (AST_DeclSpec*, spec, init_decl->decl.general_decl.decl_specs) {
                        if (spec->specifier_type != SPEC_KEYWORD) continue;
                        string keyword = spec->specifier.keyword;
                        if (keyword == KEYWORD_TYPEDEF || keyword == KEYWORD_EXTERN || keyword == KEYWORD_STATIC || keyword == KEYWORD_THREAD_LOCAL) {
                            semantic_error(spec->token, "Invalid storage class in for loop initialization");
                            has_error = true;
                        }
                    }
                }
                list(IR_Decl*) decls = analyze_var_decl(ctx, init_decl);
                foreach (IR_Decl*, decl, decls) {
                    if (decl->is_func_proto) {
                        semantic_error(decl->token, "Function prototype is not allowed in for loop initialization");
                        has_error = true;
                    }
                }
                stmt->stmt.for_stmt.init_decls = decls;
            } else {
                stmt->stmt.for_stmt.init_expr = analyze_expression(ctx, node->loop.for_stmt.init.init_expr);
                if (stmt->stmt.for_stmt.init_expr == NULL && !list_empty(node->loop.for_stmt.init.init_expr)) has_error = true;
            }
            stmt->stmt.for_stmt.cond_expr = analyze_expression(ctx, node->loop.for_stmt.cond_expr);
            if (stmt->stmt.for_stmt.cond_expr == NULL && !list_empty(node->loop.for_stmt.cond_expr)) has_error = true;
            if (stmt->stmt.for_stmt.cond_expr != NULL) {
                stmt->stmt.for_stmt.cond_expr = value_convert(stmt->stmt.for_stmt.cond_expr);
                if (!is_scalar_type(stmt->stmt.for_stmt.cond_expr->type))
                    semantic_error(stmt->stmt.for_stmt.cond_expr->token, "Loop condition must have scalar type");
            }
            stmt->stmt.for_stmt.incr_expr = analyze_expression(ctx, node->loop.for_stmt.loop_expr);
            if (stmt->stmt.for_stmt.incr_expr == NULL && !list_empty(node->loop.for_stmt.loop_expr)) has_error = true;
            IR_Statement* prev_loop2 = ctx->loop_stmt;
            IR_Statement* prev_break2 = ctx->break_stmt;
            ctx->loop_stmt = stmt;
            ctx->break_stmt = stmt;
            stmt->stmt.for_stmt.body = analyze_statement(ctx, node->loop.for_stmt.stmt);
            ctx->loop_stmt = prev_loop2;
            ctx->break_stmt = prev_break2;
            ctx->scope = ctx->scope->parent;
            if (has_error) return NULL;
            break;
        default: assert(false); return NULL;
    }
    return stmt;
}

static IR_Statement* analyze_jump_stmt(Semantic* ctx, AST_JumpStatement* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    IR_Statement* stmt = create_struct(IR_Statement);
    stmt->token = node->token;
    switch (node->jump_type) {
        case JUMP_GOTO:
            stmt->stmt_type = IR_STMT_GOTO;
            stmt->stmt.goto_label = NULL;
            assert(ctx->func != NULL);
            break;
        case JUMP_CONTINUE:
            stmt->stmt_type = IR_STMT_CONTINUE;
            stmt->stmt.continue_ = ctx->loop_stmt;
            if (ctx->loop_stmt == NULL) {
                semantic_error(node->token, "Continue statement not within a loop");
                return NULL;
            }
            break;
        case JUMP_BREAK:
            stmt->stmt_type = IR_STMT_BREAK;
            stmt->stmt.break_ = ctx->break_stmt;
            if (ctx->break_stmt == NULL) {
                semantic_error(node->token, "Break statement not within a loop or switch");
                return NULL;
            }
            break;
        case JUMP_RETURN:
            assert(ctx->func != NULL);
            stmt->stmt_type = IR_STMT_RETURN;
            stmt->stmt.return_expr = NULL;
            if (!list_empty(node->jump.expr)) {
                stmt->stmt.return_expr = analyze_expression(ctx, node->jump.expr);
                if (stmt->stmt.return_expr == NULL)
                    return NULL;
            }
            IR_Type* return_type = ctx->func->proto->return_type;
            IR_Expression* expr = stmt->stmt.return_expr;
            if (expr == NULL) {
                if (return_type->type_kind != TYPE_VOID)
                    semantic_warn(node->token, "Return statement has no expression in a non-void function");
            } else if (expr->type->type_kind == TYPE_VOID) {
                if (return_type->type_kind != TYPE_VOID) {
                    semantic_error(expr->token, "Void value returned in a non-void function");
                    return NULL;
                }
            } else if (return_type->type_kind == TYPE_VOID)
                semantic_warn(node->token, "Return statement has an expression in a void function");
            else {
                stmt->stmt.return_expr = convert_for_assignment(ctx, expr, return_type, node->token);
                if (stmt->stmt.return_expr == NULL)
                    return NULL;
            }
            break;
        default: assert(false); return NULL;
    }
    return stmt;
}

static IR_Statement* analyze_statement(Semantic* ctx, AST_Statement* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    switch (node->stmt_type) {
        case STMT_LABELED: return analyze_label_stmt(ctx, node->stmt.label);
        case STMT_COMPOUND: {
            IR_Statement* stmt = create_struct(IR_Statement);
            stmt->token = node->token;
            stmt->stmt_type = IR_STMT_COMPOUND;
            stmt->stmt.compound_stmt = analyze_compound_stmt(ctx, node->stmt.compound, node->token, create_scope(ctx->scope, SCOPE_BLOCK));
            return stmt;
        }
        case STMT_EXPRESSION: return analyze_expression_stmt(ctx, node->stmt.expression, node->token);
        case STMT_SELECTION: return analyze_selection_stmt(ctx, node->stmt.selection);
        case STMT_ITERATION: return analyze_iteration_stmt(ctx, node->stmt.iteration);
        case STMT_JUMP: return analyze_jump_stmt(ctx, node->stmt.jump);
        default: assert(false); return NULL;
    }
}

static void analyze_static_assert_decl(Semantic* ctx, AST_StaticAssertDecl* node);
static DeclSpecInfo* analyze_decl_specs(Semantic* ctx, list(AST_DeclSpec*) decl_specs, bool no_declarator);
static Token* analyze_declarator(Semantic* ctx, AST_Declarator* node, IR_Type* base, IR_Type** out_type);
static void analyze_struct_union(Semantic* ctx, IR_StructUnion* struct_union, list(AST_StructDecl*) struct_decls, bool is_struct) {
    assert(struct_union != NULL);
    assert(struct_union->members == NULL);
    assert(struct_decls != NULL);

    list(IR_StructUnionDecl*) members = create_list(IR_StructUnionDecl*);
    IR_StructUnionDecl* flexible = NULL;  // first flexible array member
    foreach (AST_StructDecl*, decl, struct_decls) {
        if (struct_union->token == NULL)
            struct_union->token = decl->token;
        if (decl->is_static_assert_decl) {
            analyze_static_assert_decl(ctx, decl->decl.static_assert_decl);
            continue;
        }
        DeclSpecInfo* info = analyze_decl_specs(ctx, decl->decl.general_struct_decl.spec_qual_list, false);
        if (info == NULL) continue;
        assert(info->storage == NULL);
        assert(info->align == 0);
        assert(info->align_keyword == NULL);
        assert(info->is_inline == false);
        assert(info->is_noreturn == false);
        assert(info->is_thread_local == false);

        if (list_empty(decl->decl.general_struct_decl.struct_declarators)) {
            bool is_anonymous = false;
            foreach (AST_DeclSpec*, spec, decl->decl.general_struct_decl.spec_qual_list) {
                if (spec->specifier_type == SPEC_TYPE_SPEC && spec->specifier.type->spec_type == TYPE_SPEC_STRUCT_UNION && spec->specifier.type->spec.struct_union_spec.identifier == NULL)
                    is_anonymous = true;
            }
            if (!is_anonymous) {
                if (info->type->type_kind == TYPE_STRUCT || info->type->type_kind == TYPE_UNION)
                    semantic_warn(decl->token, "Declaration does not declare anything");
                continue;
            }
            IR_StructUnionDecl* dup = find_duplicate_member(members, info->type->type.struct_union_type->members);
            if (dup != NULL) {
                semantic_error(dup->token, "Duplicate struct/union member name");
                continue;
            }
            IR_StructUnionDecl* member = create_struct(IR_StructUnionDecl);
            *member = (IR_StructUnionDecl){.token = decl->token, .type = info->type, .name = NULL, .offset = 0, .bitfield_size = -1, .bit_offset = 0};
            append(members, member);
            continue;
        }

        foreach (AST_StructDeclarator*, struct_decl, decl->decl.general_struct_decl.struct_declarators) {
            IR_Type* out_type = NULL;
            Token* t = NULL;
            if (struct_decl->declarator != NULL) {
                t = analyze_declarator(ctx, struct_decl->declarator, info->type, &out_type);
                if (out_type == NULL) continue;
                assert(t != NULL);
                if (find_member(members, t->value) != NULL) {
                    semantic_error(t, "Duplicate struct/union member name");
                    continue;
                }
            } else
                out_type = info->type;

            bool is_flexible = out_type->type_kind == TYPE_ARRAY && out_type->type.array.length == 0 && struct_decl->constant_expr == NULL;
            if (out_type->type_kind == TYPE_FUNCTION) {
                semantic_error(struct_decl->token, "Struct/union member cannot have function type");
                continue;
            }
            if (is_flexible) {
                if (!is_struct)
                    semantic_warn(struct_decl->token, "Flexible array member in union");
            } else if (!is_complete_type(out_type)) {
                semantic_error(struct_decl->token, "Struct/union member has incomplete type");
                continue;
            }

            intmax_t bitfield_size = -1;
            if (struct_decl->constant_expr != NULL) {
                IR_Expression* expr = analyze_conditional_expression(ctx, struct_decl->constant_expr);
                intmax_t v = 0;
                if (expr == NULL)
                    ;
                else if (expr != NULL && !eval_const_int(expr, &v))
                    semantic_error(struct_decl->constant_expr->token, "Bitfield size must be a constant integer expression");
                else if (v < 0)
                    semantic_error(struct_decl->constant_expr->token, "Bitfield size must be non-negative");
                else if (v > (intmax_t)type_size(out_type) * 8)
                    semantic_error(struct_decl->constant_expr->token, "Bitfield size exceeds the size of the member type");
                else if (v == 0 && t != NULL)
                    semantic_error(struct_decl->constant_expr->token, "Zero-width bitfield cannot have a name");
                else if (v == 0 && out_type->type_kind != TYPE_INT && out_type->type_kind != TYPE_U_INT)
                    semantic_error(struct_decl->constant_expr->token, "Zero-width bitfield is only allowed for int or unsigned int");
                else if (v > 0 && !is_integer_type(out_type))
                    semantic_error(struct_decl->constant_expr->token, "Bitfield is only allowed for integer types");
                else bitfield_size = v;
            }

            IR_StructUnionDecl* member = create_struct(IR_StructUnionDecl);
            *member = (IR_StructUnionDecl){.token = struct_decl->token, .type = out_type, .name = t != NULL ? t->value : NULL, .offset = 0, .bitfield_size = bitfield_size, .bit_offset = 0};
            append(members, member);
            if (is_flexible && flexible == NULL)
                flexible = member;
        }
    }

    if (flexible != NULL && is_struct) {
        if (peek_back(members, IR_StructUnionDecl*) != flexible)
            semantic_error(flexible->token, "Flexible array member must be the last member");
        else if (peek_front(members, IR_StructUnionDecl*) == flexible)
            semantic_warn(flexible->token, "Flexible array member in a struct with no other members");
    }

    uintmax_t bit_pos = 0;
    uintmax_t max_size = 0;
    uintmax_t max_align = 0;
    foreach (IR_StructUnionDecl*, member, members) {
        uintmax_t size = get_type_size(member->type);
        uintmax_t align = get_type_align(member->type);
        uintmax_t unit = size * 8;
        intmax_t bitfield_size = member->bitfield_size;
        if (!is_struct) {
            uintmax_t member_size = size;
            if (bitfield_size >= 0)
                member_size = align_up((uintmax_t)bitfield_size, 8) / 8;
            if (member_size > max_size)
                max_size = member_size;
        } else if (bitfield_size < 0) {
            if (align > 0)
                bit_pos = align_up(bit_pos, align * 8);
            member->offset = bit_pos / 8;
            bit_pos += size * 8;
        } else if (bitfield_size == 0) {
            bit_pos = align_up(bit_pos, unit);
            member->offset = bit_pos / 8;
        } else {
            if (bit_pos / unit != (bit_pos + (uintmax_t)bitfield_size - 1) / unit)
                bit_pos = align_up(bit_pos, unit);
            member->offset = bit_pos / unit * size;
            member->bit_offset = (int)(bit_pos % unit);
            bit_pos += (uintmax_t)bitfield_size;
        }
        bool is_unnamed_bitfield = member->name == NULL && bitfield_size >= 0;
        if (!is_unnamed_bitfield && align > max_align)
            max_align = align;
    }

    if (max_align == 0)
        max_align = 1;
    if (is_struct)
        max_size = align_up(bit_pos, 8) / 8;
    struct_union->size = align_up(max_size, max_align);
    struct_union->align = max_align;
    struct_union->members = members;
}

static void analyze_enum(Semantic* ctx, IR_Enum* enum_type, list(AST_Enumerator*) enumerators) {
    assert(enum_type != NULL);
    assert(enum_type->items == NULL);
    assert(enumerators != NULL);

    // TODO: handle the relaxation of enum type
    list(IR_EnumItem*) items = create_list(IR_EnumItem*);
    IR_Type* int_type = create_struct(IR_Type);
    *int_type = (IR_Type){.token = NULL, .type_kind = TYPE_INT, .size = INT_SIZE, .align = INT_ALIGN};

    intmax_t v = 0;
    bool reported_overflow = false;
    foreach (AST_Enumerator*, enumerator, enumerators) {
        if (int_type->token == NULL)
            int_type->token = enumerator->token;
        if (enum_type->token == NULL)
            enum_type->token = enumerator->token;
        if (enumerator->constant_expr != NULL) {
            intmax_t value = 0;
            IR_Expression* expr = analyze_conditional_expression(ctx, enumerator->constant_expr);
            if (expr == NULL)
                ;
            else if (!eval_const_int(expr, &value))
                semantic_error(enumerator->token, "Enumerator value must be a constant integer expression");
            else if (value < TARGET_INT_MIN || value > (intmax_t)TARGET_INT_MAX)
                semantic_error(enumerator->token, "Enumerator value is out of range for int");
            else v = value;
        }
        if (v > (intmax_t)TARGET_INT_MAX) {
            if (!reported_overflow)
                semantic_error(enumerator->token, "Enumerator value is out of range for int");
            reported_overflow = true;
            v = (intmax_t)TARGET_INT_MAX;
        }
        intmax_t current = v++;
        IR_Symbol* symbol = declare_name(ctx, enumerator->identifier, int_type, SYMBOL_ENUM_CONST, NULL);
        if (symbol == NULL)
            continue;
        symbol->enum_value = current;
        IR_EnumItem* item = create_struct(IR_EnumItem);
        *item = (IR_EnumItem){.token = symbol->token, .name = symbol->name, .value = current};
        append(items, item);
    }
    enum_type->items = items;
}

static IR_Type* analyze_type_name(Semantic* ctx, AST_TypeName* node) {
    DeclSpecInfo* info = analyze_decl_specs(ctx, node->spec_qual_list, false);
    if (info == NULL) return NULL;
    assert(info->storage == NULL);
    assert(info->align == 0);
    assert(info->align_keyword == NULL);
    assert(info->is_inline == false);
    assert(info->is_noreturn == false);
    assert(info->is_thread_local == false);
    if (node->abs_declarator == NULL) return info->type;
    IR_Type* out_type = NULL;
    Token* t = analyze_declarator(ctx, node->abs_declarator, info->type, &out_type);
    assert(t == NULL);
    return out_type;
}

static DeclSpecInfo* analyze_decl_specs(Semantic* ctx, list(AST_DeclSpec*) decl_specs, bool no_declarator) {
    DeclSpecInfo* decl_spec_info = create_struct(DeclSpecInfo);
    decl_spec_info->type = NULL;
    decl_spec_info->storage = NULL;
    decl_spec_info->align = 0;
    decl_spec_info->align_keyword = NULL;
    decl_spec_info->is_inline = false;
    decl_spec_info->is_noreturn = false;
    decl_spec_info->is_thread_local = false;
    bool is_const = false;
    bool is_restrict = false;
    bool is_volatile = false;
    bool is_atomic = false;
    /*
    complex imaginary bool unsigned signed double float long long int short char void
    4096    2048      1024 512      256    128    64    32   16   8   4     2    1
    */
    int type_bits = 0;

    IR_Type* other = NULL;
    bool has_type_specifier = false;
    bool has_error = false;
    foreach (AST_DeclSpec*, decl, decl_specs) {
        if (decl->specifier_type == SPEC_TYPE_SPEC) {
            has_type_specifier = true;
            AST_TypeSpec* type = decl->specifier.type;
            if (type->spec_type == TYPE_SPEC_KEYWORD) {
                if (type->spec.keyword_spec == KEYWORD_VOID) {
                    if (type_bits & 1) semantic_error(type->token, "Duplicate 'void' type specifier");
                    else type_bits |= 1;
                } else if (type->spec.keyword_spec == KEYWORD_CHAR) {
                    if (type_bits & 2) semantic_error(type->token, "Duplicate 'char' type specifier");
                    else type_bits |= 2;
                } else if (type->spec.keyword_spec == KEYWORD_SHORT) {
                    if (type_bits & 4) semantic_error(type->token, "Duplicate 'short' type specifier");
                    else type_bits |= 4;
                } else if (type->spec.keyword_spec == KEYWORD_INT) {
                    if (type_bits & 8) semantic_error(type->token, "Duplicate 'int' type specifier");
                    else type_bits |= 8;
                } else if (type->spec.keyword_spec == KEYWORD_LONG) {
                    if (type_bits & 32) semantic_error(type->token, "Too many 'long' type specifiers");
                    else if (type_bits & 16) type_bits |= 32;
                    else type_bits |= 16;
                } else if (type->spec.keyword_spec == KEYWORD_FLOAT) {
                    if (type_bits & 64) semantic_error(type->token, "Duplicate 'float' type specifier");
                    else type_bits |= 64;
                } else if (type->spec.keyword_spec == KEYWORD_DOUBLE) {
                    if (type_bits & 128) semantic_error(type->token, "Duplicate 'double' type specifier");
                    else type_bits |= 128;
                } else if (type->spec.keyword_spec == KEYWORD_SIGNED) {
                    if (type_bits & 256) semantic_error(type->token, "Duplicate 'signed' type specifier");
                    else type_bits |= 256;
                } else if (type->spec.keyword_spec == KEYWORD_UNSIGNED) {
                    if (type_bits & 512) semantic_error(type->token, "Duplicate 'unsigned' type specifier");
                    else type_bits |= 512;
                } else if (type->spec.keyword_spec == KEYWORD_BOOL) {
                    if (type_bits & 1024) semantic_error(type->token, "Duplicate '_Bool' type specifier");
                    else type_bits |= 1024;
                } else if (type->spec.keyword_spec == KEYWORD_IMAGINARY) {
                    if (type_bits & 2048) semantic_error(type->token, "Duplicate '_Imaginary' type specifier");
                    else type_bits |= 2048;
                } else if (type->spec.keyword_spec == KEYWORD_COMPLEX) {
                    if (type_bits & 4096) semantic_error(type->token, "Duplicate '_Complex' type specifier");
                    else type_bits |= 4096;
                } else assert(false);
            } else if (type->spec_type == TYPE_SPEC_ATOMIC) {
                IR_Type* t = analyze_type_name(ctx, type->spec.atomic_spec);
                if (t == NULL) {
                    has_error = true;
                    continue;
                }
                if (t->type_kind == TYPE_FUNCTION || t->type_kind == TYPE_ARRAY) {
                    semantic_error(type->token, "Atomic specifier cannot be applied to function or array types");
                    has_error = true;
                    continue;
                }
                if (t->is_atomic || t->is_const || t->is_volatile || t->is_restrict) {
                    semantic_error(type->token, "Atomic specifier cannot be combined with atomic, const, volatile, or restrict qualifiers");
                    has_error = true;
                    continue;
                }
                if (other != NULL) {
                    semantic_error(type->token, "Cannot combine atomic specifier with other type specifiers");
                    continue;
                }
                other = create_struct(IR_Type);
                memcpy(other, t, sizeof(IR_Type));
                other->token = type->token;
                other->is_atomic = true;
                // TODO: in Atomic, size and align depend on the target
            } else if (type->spec_type == TYPE_SPEC_STRUCT_UNION || type->spec_type == TYPE_SPEC_ENUM) {
                bool is_enum = type->spec_type == TYPE_SPEC_ENUM;
                Token* tag = NULL;
                bool has_body = false;
                IR_TypeKind kind = TYPE_ENUM;
                if (is_enum) {
                    tag = type->spec.enum_spec.identifier;
                    has_body = type->spec.enum_spec.enumerators != NULL;
                } else {
                    tag = type->spec.struct_union_spec.identifier;
                    has_body = type->spec.struct_union_spec.members != NULL;
                    kind = TYPE_UNION;
                    if (type->spec.struct_union_spec.is_struct)
                        kind = TYPE_STRUCT;
                }

                IR_Type* tag_type = NULL;
                if (tag != NULL) {
                    IR_Symbol* symbol = find_symbol(ctx->scope, tag->value, false, has_body || (no_declarator && !is_enum && decl_specs->head == decl_specs->tail));
                    if (symbol != NULL)
                        tag_type = symbol->type;
                }
                if (tag_type != NULL && tag_type->type_kind != kind) {
                    semantic_error(tag, "Tag was previously declared as a different kind of struct/union/enum");
                    has_error = true;
                    continue;
                }
                if (tag_type == NULL) {
                    if (is_enum && !has_body)
                        semantic_warn(tag, "Forward reference to enum type");
                    tag_type = create_struct(IR_Type);
                    *tag_type = (IR_Type){.token = type->token, .type_kind = kind};
                    if (is_enum) {
                        tag_type->type.enum_type = create_struct(IR_Enum);
                        *tag_type->type.enum_type = (IR_Enum){.token = tag, .name = NULL, .items = NULL};
                    } else {
                        tag_type->type.struct_union_type = create_struct(IR_StructUnion);
                        *tag_type->type.struct_union_type = (IR_StructUnion){.token = tag, .name = NULL, .members = NULL, .size = 0, .align = 0, .is_defining = false};
                    }
                    if (tag != NULL) {
                        if (is_enum)
                            tag_type->type.enum_type->name = tag->value;
                        else
                            tag_type->type.struct_union_type->name = tag->value;
                        append(ctx->scope->tags, create_symbol(tag, tag->value, tag_type, SYMBOL_TAG));
                    }
                }
                if (has_body) {
                    if (is_complete_type(tag_type) || (!is_enum && tag_type->type.struct_union_type->is_defining))
                        semantic_error(tag, "Redefinition of struct/union/enum tag");
                    else if (is_enum)
                        analyze_enum(ctx, tag_type->type.enum_type, type->spec.enum_spec.enumerators);
                    else {
                        tag_type->type.struct_union_type->is_defining = true;
                        analyze_struct_union(ctx, tag_type->type.struct_union_type, type->spec.struct_union_spec.members, kind == TYPE_STRUCT);
                        tag_type->type.struct_union_type->is_defining = false;
                    }
                }
                if (other != NULL) {
                    semantic_error(type->token, "Cannot combine struct/union/enum specifier with other type specifiers");
                    continue;
                }
                other = create_struct(IR_Type);
                memcpy(other, tag_type, sizeof(IR_Type));
                other->token = type->token;
            } else if (type->spec_type == TYPE_SPEC_TYPEDEF_NAME) {
                IR_Symbol* symbol = find_symbol(ctx->scope, type->spec.typedef_name->value, true, false);
                if (symbol == NULL || symbol->kind != SYMBOL_TYPEDEF) {
                    semantic_error(type->spec.typedef_name, "Unknown typedef name");
                    has_error = true;
                    continue;
                }
                if (other != NULL) {
                    semantic_error(type->spec.typedef_name, "Cannot combine typedef name with other type specifiers");
                    continue;
                }
                other = create_struct(IR_Type);
                memcpy(other, symbol->type, sizeof(IR_Type));
                other->token = type->spec.typedef_name;
            } else assert(false);
        } else if (decl->specifier_type == SPEC_ALIGNMENT) {
            intmax_t value = 0;
            if (decl->specifier.alignment.is_type_name) {
                IR_Type* type = analyze_type_name(ctx, decl->specifier.alignment.spec.type_name);
                if (type == NULL) continue;
                value = (intmax_t)type->align;
            } else {
                IR_Expression* expr = analyze_conditional_expression(ctx, decl->specifier.alignment.spec.constant_expression);
                if (expr == NULL)
                    continue;
                if (!eval_const_int(expr, &value)) {
                    semantic_error(decl->token, "Alignment specifier is not a constant expression");
                    continue;
                }
            }
            if (value == 0) continue;
            if (value < 0 || (value & (value - 1)) != 0) {
                semantic_error(decl->token, "Alignment specifier must be a positive power of two");
                continue;
            }
            if (decl_spec_info->align <= (uintmax_t)value) {
                decl_spec_info->align = (uintmax_t)value;
                decl_spec_info->align_keyword = decl->token;
            }
        } else if (decl->specifier_type == SPEC_KEYWORD) {
            if (decl->specifier.keyword == KEYWORD_TYPEDEF || decl->specifier.keyword == KEYWORD_EXTERN || decl->specifier.keyword == KEYWORD_STATIC || decl->specifier.keyword == KEYWORD_AUTO || decl->specifier.keyword == KEYWORD_REGISTER) {
                if (decl_spec_info->storage != NULL)
                    semantic_error(decl->token, "Multiple storage class specifiers");
                else
                    decl_spec_info->storage = decl->specifier.keyword;
            } else if (decl->specifier.keyword == KEYWORD_THREAD_LOCAL) decl_spec_info->is_thread_local = true;
            else if (decl->specifier.keyword == KEYWORD_CONST) is_const = true;
            else if (decl->specifier.keyword == KEYWORD_RESTRICT) is_restrict = true;
            else if (decl->specifier.keyword == KEYWORD_VOLATILE) is_volatile = true;
            else if (decl->specifier.keyword == KEYWORD_ATOMIC) is_atomic = true;
            else if (decl->specifier.keyword == KEYWORD_INLINE) decl_spec_info->is_inline = true;
            else if (decl->specifier.keyword == KEYWORD_NORETURN) decl_spec_info->is_noreturn = true;
            else assert(false);
        } else assert(false);
    }
    if (other == NULL) {
        if (has_error) return NULL;
        other = create_struct(IR_Type);
        other->type.basic_type = NULL;
        other->token = peek_front(decl_specs, AST_DeclSpec*)->token;
        // clang-format off
        switch (type_bits) {
            case 0: other->type_kind = TYPE_INT;  // default to int
                if (!has_type_specifier)
                    semantic_warn(other->token, "No type specifier, defaulting to 'int'");
                break;
            case 1: other->type_kind = TYPE_VOID; break;
            case 2: other->type_kind = TYPE_CHAR; break;
            case 258: other->type_kind = TYPE_S_CHAR; break;
            case 514: other->type_kind = TYPE_U_CHAR; break;
            case 4: case 12: case 260: case 268: other->type_kind = TYPE_SHORT; break;
            case 516: case 524: other->type_kind = TYPE_U_SHORT; break;
            case 8: case 256: case 264: other->type_kind = TYPE_INT; break;
            case 512: case 520: other->type_kind = TYPE_U_INT; break;
            case 16: case 24: case 272: case 280: other->type_kind = TYPE_LONG; break;
            case 528: case 536: other->type_kind = TYPE_U_LONG; break;
            case 48: case 56: case 304: case 312: other->type_kind = TYPE_LONG_LONG; break;
            case 560: case 568: other->type_kind = TYPE_U_LONG_LONG; break;
            case 64: other->type_kind = TYPE_FLOAT; break;
            case 128: other->type_kind = TYPE_DOUBLE; break;
            case 144: other->type_kind = TYPE_LONG_DOUBLE; break;
            case 1024: other->type_kind = TYPE_BOOL; break;
            case 4160: other->type_kind = TYPE_FLOAT_COMPLEX; break;
            case 4096: case 4224: other->type_kind = TYPE_DOUBLE_COMPLEX; break;
            case 4240: other->type_kind = TYPE_LONG_DOUBLE_COMPLEX; break;
            case 2112: other->type_kind = TYPE_FLOAT_IMAGINARY; break;
            case 2048: case 2176: other->type_kind = TYPE_DOUBLE_IMAGINARY; break;
            case 2192: other->type_kind = TYPE_LONG_DOUBLE_IMAGINARY; break;
            default:
                semantic_error(other->token, "Invalid combination of type specifiers");
                return NULL;
        }
        // clang-format on
    } else if (type_bits > 0) {
        semantic_error(other->token, "Cannot combine type specifiers with struct/union/enum/typedef");
        return NULL;
    }
    IR_Type* qualified = other;
    if (other->type_kind == TYPE_ARRAY && (is_const || is_volatile || is_restrict)) {
        while (qualified->type_kind == TYPE_ARRAY) {
            IR_Type* element_type = create_struct(IR_Type);
            memcpy(element_type, qualified->type.array.element_type, sizeof(IR_Type));
            qualified->type.array.element_type = element_type;
            qualified = element_type;
        }
    }
    qualified->is_const |= is_const;
    qualified->is_volatile |= is_volatile;
    other->size = get_type_size(other);
    other->align = get_type_align(other);
    decl_spec_info->type = other;
    if (decl_spec_info->is_thread_local && decl_spec_info->storage != NULL && decl_spec_info->storage != KEYWORD_EXTERN && decl_spec_info->storage != KEYWORD_STATIC)
        semantic_error(other->token, "Thread-local storage class is only allowed with 'extern' or 'static'");
    if (is_restrict && (qualified->type_kind != TYPE_POINTER || qualified->type.pointer_type->type_kind == TYPE_FUNCTION))
        semantic_error(other->token, "'restrict' requires a pointer to an object type");
    else
        qualified->is_restrict |= is_restrict;
    if (is_atomic && (other->type_kind == TYPE_FUNCTION || other->type_kind == TYPE_ARRAY))
        semantic_error(other->token, "'atomic' qualifier is not allowed for function or array types");
    else
        other->is_atomic |= is_atomic;
    return decl_spec_info;
}

static IR_Type* analyze_pointer(Semantic* ctx, AST_Pointer* node, IR_Type* base) {
    if (node == NULL) return base;
    assert(node->token != NULL);
    if (base == NULL) return NULL;

    IR_Type* type = create_struct(IR_Type);
    type->token = node->token;
    type->type_kind = TYPE_POINTER;
    type->type.pointer_type = base;
    type->size = POINTER_SIZE;
    type->align = POINTER_ALIGN;
    foreach (string, qual, node->type_qualifiers) {
        if (qual == KEYWORD_CONST) {
            if (type->is_const) semantic_warn(node->token, "Duplicate 'const' qualifier");
            type->is_const = true;
        } else if (qual == KEYWORD_VOLATILE) {
            if (type->is_volatile) semantic_warn(node->token, "Duplicate 'volatile' qualifier");
            type->is_volatile = true;
        } else if (qual == KEYWORD_RESTRICT) {
            if (base != NULL && base->type_kind == TYPE_FUNCTION)
                semantic_error(node->token, "'restrict' qualifier is not allowed for function pointer");
            else if (type->is_restrict)
                semantic_warn(node->token, "Duplicate 'restrict' qualifier");
            type->is_restrict = true;
        } else if (qual == KEYWORD_ATOMIC) {
            if (type->is_atomic) semantic_warn(node->token, "Duplicate 'atomic' qualifier");
            type->is_atomic = true;
        } else assert(false);
    }

    return analyze_pointer(ctx, node->pointer, type);
}

static IR_Type* analyze_array_suffix(Semantic* ctx, AST_DirectDeclarator* node, IR_Type* base) {
    assert(node != NULL);
    assert(node->token != NULL);
    assert(node->decl_type == DECLARATOR_ARRAY || node->decl_type == DECLARATOR_INCOMPLETE_ARRAY);
    if (node->decl_type == DECLARATOR_ARRAY) {
        assert(node->decl.array.assignment_expression != NULL);
        assert(node->decl.array.assignment_expression->token != NULL);
    }

    if (base == NULL) return NULL;
    if (base->type_kind == TYPE_FUNCTION) {
        semantic_error(node->token, "Array of functions is not allowed");
        return NULL;
    }
    if (!is_complete_type(base)) {
        semantic_error(node->token, "Array has incomplete element type");
        return NULL;
    }

    IR_Type* type = create_struct(IR_Type);
    type->token = node->token;
    type->type_kind = TYPE_ARRAY;
    type->type.array.element_type = base;
    if (base->type_kind == TYPE_STRUCT || base->type_kind == TYPE_UNION)
        type->align = base->type.struct_union_type->align;
    else
        type->align = base->align;

    list(string) type_qualifiers = NULL;
    if (node->decl_type == DECLARATOR_ARRAY) {
        type_qualifiers = node->decl.array.type_qualifiers;
        AST_AssignmentExpression* length_expr = node->decl.array.assignment_expression;
        IR_Expression* expr = analyze_assignment_expression(ctx, length_expr);
        if (expr == NULL) return NULL;
        intmax_t length = 0;
        if (!eval_const_int(expr, &length)) {
            semantic_error(length_expr->token, "Array size is not an integer constant expression");
            return NULL;
        }
        if (length <= 0) {
            semantic_error(length_expr->token, "Array size must be greater than 0");
            return NULL;
        }
        uintmax_t element_size = type_size(base);
        if (element_size > 0 && (uintmax_t)length > TARGET_PTRDIFF_MAX / element_size) {
            semantic_error(length_expr->token, "Array is too large");
            return NULL;
        }
        type->type.array.length = (uintmax_t)length;
        type->size = (uintmax_t)length * element_size;
    } else
        type_qualifiers = node->decl.incomplete_array.type_qualifiers;

    foreach (string, qual, type_qualifiers) {
        if (qual == KEYWORD_CONST) {
            if (type->is_const) semantic_warn(node->token, "Duplicate 'const' qualifier");
            type->is_const = true;
        } else if (qual == KEYWORD_VOLATILE) {
            if (type->is_volatile) semantic_warn(node->token, "Duplicate 'volatile' qualifier");
            type->is_volatile = true;
        } else if (qual == KEYWORD_RESTRICT) {
            if (type->is_restrict) semantic_warn(node->token, "Duplicate 'restrict' qualifier");
            type->is_restrict = true;
        } else if (qual == KEYWORD_ATOMIC) {
            if (type->is_atomic) semantic_warn(node->token, "Duplicate 'atomic' qualifier");
            type->is_atomic = true;
        } else assert(false);
    }
    return type;
}

static IR_Type* analyze_func_suffix(Semantic* ctx, AST_DirectDeclarator* node, IR_Type* base) {
    assert(node != NULL);
    assert(node->token != NULL);
    assert(node->decl_type == DECLARATOR_FUNC);
    assert(node->decl.func.param_decls != NULL);

    if (base == NULL) return NULL;

    bool has_error = false;
    if (base->type_kind == TYPE_ARRAY) {
        semantic_error(node->token, "Function cannot return an array");
        has_error = true;
    } else if (base->type_kind == TYPE_FUNCTION) {
        semantic_error(node->token, "Function cannot return a function");
        has_error = true;
    }

    IR_FuncProto* proto = create_struct(IR_FuncProto);
    *proto = (IR_FuncProto){.token = node->token, .params = create_list(IR_Param*), .return_type = base, .is_variadic = node->decl.func.is_variadic, .scope = create_scope(ctx->scope, SCOPE_PROTO)};
    bool is_only_param = node->decl.func.param_decls->head != NULL && node->decl.func.param_decls->head->next == NULL && !proto->is_variadic;

    ctx->scope = proto->scope;
    foreach (AST_ParamDecl*, param, node->decl.func.param_decls) {
        assert(param->token != NULL);
        assert(param->decl_specs != NULL);
        assert(param->decl != NULL || param->is_abs);
        DeclSpecInfo* info = analyze_decl_specs(ctx, param->decl_specs, false);
        if (info == NULL) {
            has_error = true;
            continue;
        }
        IR_Type* type = info->type;
        Token* id = NULL;
        if (param->decl != NULL) {
            id = analyze_declarator(ctx, param->decl, info->type, &type);
            if (type == NULL) {
                has_error = true;
                continue;
            }
        }
        assert(param->is_abs == (id == NULL));

        if ((info->storage != NULL && info->storage != KEYWORD_REGISTER) || info->is_thread_local) {
            semantic_error(param->token, "Invalid storage class for parameter");
            has_error = true;
            continue;
        }
        if (info->align != 0) {
            semantic_error(info->align_keyword, "Alignment specifier is not allowed for parameter");
            has_error = true;
            continue;
        }
        if (info->is_inline || info->is_noreturn) {
            semantic_error(param->token, "Function specifier is not allowed for parameter");
            has_error = true;
            continue;
        }
        if (type->type_kind == TYPE_VOID) {
            bool is_unqualified = !type->is_const && !type->is_volatile && !type->is_restrict && !type->is_atomic;
            if (!is_only_param || id != NULL || !is_unqualified) {
                semantic_error(param->token, "'void' must be the only parameter, unnamed and unqualified");
                has_error = true;
            }
            continue;
        }

        if (type->type_kind == TYPE_ARRAY) {
            IR_Type* ptr = create_struct(IR_Type);
            *ptr = (IR_Type){.token = type->token, .type.pointer_type = type->type.array.element_type, .type_kind = TYPE_POINTER, .size = POINTER_SIZE, .align = POINTER_ALIGN, .is_const = type->is_const, .is_volatile = type->is_volatile, .is_restrict = type->is_restrict, .is_atomic = type->is_atomic};
            type = ptr;
        } else if (type->type_kind == TYPE_FUNCTION) {
            IR_Type* ptr = create_struct(IR_Type);
            *ptr = (IR_Type){.token = type->token, .type.pointer_type = type, .type_kind = TYPE_POINTER, .size = POINTER_SIZE, .align = POINTER_ALIGN};
            type = ptr;
        }

        IR_Param* ir_param = create_struct(IR_Param);
        *ir_param = (IR_Param){.token = param->token, .type = type};
        if (id != NULL) {
            ir_param->symbol = declare_name(ctx, id, type, SYMBOL_VAR, info->storage);
            if (ir_param->symbol == NULL) has_error = true;
        }
        append(proto->params, ir_param);
    }
    ctx->scope = proto->scope->parent;

    if (has_error) return NULL;
    IR_Type* type = create_struct(IR_Type);
    type->token = node->token;
    type->type_kind = TYPE_FUNCTION;
    type->type.func_type = proto;
    return type;
}

static Token* analyze_direct_declarator(Semantic* ctx, AST_DirectDeclarator* node, IR_Type* base, IR_Type** out_type) {
    if (node == NULL) {
        *out_type = base;
        return NULL;
    }
    assert(node->token != NULL);

    if (node->decl_type == DECLARATOR_ID) {
        assert(node->decl.identifier != NULL);
        *out_type = base;
        return node->decl.identifier;
    } else if (node->decl_type == DECLARATOR_DECL) {
        assert(node->decl.declarator != NULL);
        return analyze_declarator(ctx, node->decl.declarator, base, out_type);
    } else {
        IR_Type* type = NULL;
        AST_DirectDeclarator* direct_decl = NULL;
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
            assert(false);
        return analyze_direct_declarator(ctx, direct_decl, type, out_type);
    }
}

static Token* analyze_declarator(Semantic* ctx, AST_Declarator* node, IR_Type* base, IR_Type** out_type) {
    assert(node != NULL);
    assert(node->token != NULL);
    assert(node->pointer != NULL || node->direct_declarator != NULL);

    IR_Type* type = analyze_pointer(ctx, node->pointer, base);
    return analyze_direct_declarator(ctx, node->direct_declarator, type, out_type);
}

static IR_Expression* analyze_initializer_scalar(Semantic* ctx, Token* token, IR_Expression* expr, IR_Type* type) {
    assert(token != NULL);
    assert(type != NULL);
    assert(expr != NULL);

    if (type->type_kind == TYPE_ARRAY) {
        if (expr->expr_type != EXPR_STRING || !is_char_type(type->type.array.element_type)) {
            semantic_error(token, "Array must be initialized with a brace-enclosed initializer or string literal");
            return NULL;
        }
        size_t length = expr->expr.string_literal.length;
        if (type->type.array.length == 0) {
            type->type.array.length = length + 1;
            type->size = (length + 1) * type->type.array.element_type->size;
        } else if (length > type->type.array.length)
            semantic_warn(token, "Initializer string for char array is too long");
    } else
        expr = convert_for_assignment(ctx, expr, type, token);
    return expr;
}

static void analyze_error_initializer(Semantic* ctx, AST_Initializer* node) {
    assert(node != NULL);
    if (!node->is_assignment_expr) {
        foreach (AST_InitializerItem*, item, node->init.inits) {
            foreach (AST_Designator*, designator, item->designation) {
                if (designator->is_index)
                    analyze_conditional_expression(ctx, designator->designator.index_expr);
            }
            analyze_error_initializer(ctx, item->initializer);
        }
    } else
        analyze_assignment_expression(ctx, node->init.assignment_expr);
}

static void analyze_initializer(Semantic* ctx, AST_Initializer* node, IR_Type** type, InitNode* tree);
static void analyze_initializer_items(Semantic* ctx, IR_Type* type, InitCursor* cursor, bool is_braced, InitNode* tree) {
    assert(cursor != NULL);
    assert(cursor->node != NULL);
    assert(cursor->node->data != NULL);
    assert(type != NULL);
    assert(type->type_kind == TYPE_ARRAY || type->type_kind == TYPE_STRUCT || type->type_kind == TYPE_UNION);
    assert(tree != NULL);

    uintmax_t index = 0;
    uintmax_t max_index = 0;
    ListNode* member_node = NULL;
    if (type->type_kind != TYPE_ARRAY && !list_empty(type->type.struct_union_type->members))
        member_node = type->type.struct_union_type->members->head;
    ListNode* start = cursor->node;
    while (cursor->node != NULL) {
        assert(cursor->node->data != NULL);

        bool is_first = cursor->node == start;
        if (cursor->designator != NULL && !is_braced && !is_first)
            return;
        AST_InitializerItem* item = cursor->node->data;
        IR_Type* placement_type = NULL;
        uintmax_t placement_offset = 0;
        IR_StructUnionDecl* decl = NULL;

        if (type->type_kind == TYPE_ARRAY) {
            if (cursor->designator != NULL) {
                AST_Designator* designator = cursor->designator->data;
                if (!designator->is_index) {
                    semantic_error(designator->token, "Member designator is not allowed for array type");
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                IR_Expression* expr = analyze_conditional_expression(ctx, designator->designator.index_expr);
                if (expr == NULL) {
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                intmax_t v = 0;
                char* msg = NULL;
                uintmax_t element_size = type_size(type->type.array.element_type);
                if (!eval_const_int(expr, &v))
                    msg = "Array index is not a constant expression";
                else if (v < 0)
                    msg = "Array index is negative";
                else if (type->type.array.length > 0 && (uintmax_t)v >= type->type.array.length)
                    msg = "Array index is out of bounds";
                else if (type->type.array.length == 0 && element_size > 0 && (uintmax_t)v >= TARGET_PTRDIFF_MAX / element_size)
                    msg = "Array is too large";
                if (msg != NULL) {
                    semantic_error(designator->token, msg);
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                index = (uintmax_t)v;
                cursor->designator = cursor->designator->next;
            }
            if (type->type.array.length > 0 && index >= type->type.array.length) {
                if (!is_braced) return;
                semantic_warn(item->token, "Excess elements in array initializer");
                analyze_error_initializer(ctx, item->initializer);
                update_cursor(cursor);
                continue;
            }
            placement_type = type->type.array.element_type;
            placement_offset = tree->offset + index * type_size(placement_type);
        } else {
            if (cursor->designator != NULL) {
                AST_Designator* designator = cursor->designator->data;
                if (designator->is_index) {
                    semantic_error(designator->token, "Array index designator is not allowed for struct/union type");
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                assert(designator->designator.member->type == TOKEN_IDENTIFIER);
                ListNode* member = find_member(type->type.struct_union_type->members, designator->designator.member->value);
                if (member == NULL) {
                    semantic_error(designator->token, "Member designator does not match any member of struct/union");
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                decl = member->data;
                if (decl->type->type_kind == TYPE_ARRAY && decl->type->type.array.length == 0) {
                    semantic_error(designator->token, "Initialization of flexible array member is not supported");
                    analyze_error_initializer(ctx, item->initializer);
                    update_cursor(cursor);
                    continue;
                }
                if (decl->name != NULL)
                    cursor->designator = cursor->designator->next;
                member_node = member;
            }
            for (; member_node != NULL; member_node = member_node->next) {
                decl = member_node->data;
                if (decl->type->type_kind == TYPE_ARRAY && decl->type->type.array.length == 0)
                    continue;
                if (decl->name != NULL || decl->type->type_kind == TYPE_STRUCT || decl->type->type_kind == TYPE_UNION)
                    break;
            }
            if (member_node == NULL) {
                if (!is_braced && !is_first) return;
                semantic_warn(item->token, "Excess elements in struct/union initializer");
                if (cursor->expr == NULL)
                    analyze_error_initializer(ctx, item->initializer);
                update_cursor(cursor);
                continue;
            }
            assert(decl != NULL);
            placement_type = decl->type;
            placement_offset = tree->offset + decl->offset;
        }

        InitNode* child = get_child(tree, index, decl, placement_type, placement_offset, item->token);
        if (cursor->designator != NULL) {
            AST_Designator* designator = cursor->designator->data;
            if (placement_type->type_kind == TYPE_ARRAY || placement_type->type_kind == TYPE_STRUCT || placement_type->type_kind == TYPE_UNION) {
                analyze_initializer_items(ctx, placement_type, cursor, false, child);
            } else {
                semantic_error(designator->token, "Designator is not allowed for scalar type");
                analyze_error_initializer(ctx, item->initializer);
                update_cursor(cursor);
            }
        } else if (!item->initializer->is_assignment_expr) {
            analyze_initializer(ctx, item->initializer, &placement_type, child);
            update_cursor(cursor);
        } else {
            if (cursor->expr == NULL)
                cursor->expr = analyze_assignment_expression(ctx, item->initializer->init.assignment_expr);
            bool is_recursive = false;
            if (cursor->expr != NULL) {
                IR_Expression* init = NULL;
                bool is_direct = (placement_type->type_kind != TYPE_ARRAY && placement_type->type_kind != TYPE_STRUCT && placement_type->type_kind != TYPE_UNION) ||
                                 (placement_type->type_kind == TYPE_ARRAY && is_char_type(placement_type->type.array.element_type) && cursor->expr->expr_type == EXPR_STRING) ||
                                 (placement_type->type_kind != TYPE_ARRAY && cursor->expr->type->type_kind == placement_type->type_kind && cursor->expr->type->type.struct_union_type == placement_type->type.struct_union_type);
                if (!is_direct) {
                    is_recursive = true;
                    analyze_initializer_items(ctx, placement_type, cursor, false, child);
                } else
                    init = analyze_initializer_scalar(ctx, item->token, cursor->expr, placement_type);
                if (init != NULL) {
                    child->expr = init;
                    child->token = init->token;
                    child->is_set = true;
                    child->head = NULL;
                    child->tail = NULL;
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
            member_node = type->type_kind == TYPE_STRUCT ? member_node->next : NULL;
    }
    if (type->type_kind == TYPE_ARRAY && type->type.array.length == 0) {
        type->type.array.length = max_index;
        type->size = max_index * type_size(type->type.array.element_type);
    }
}

static void analyze_initializer(Semantic* ctx, AST_Initializer* node, IR_Type** target_type, InitNode* tree) {
    assert(node != NULL);
    assert(node->token != NULL);
    assert(target_type != NULL);
    assert(*target_type != NULL);
    assert(tree != NULL);

    tree->token = node->token;
    tree->expr = NULL;
    tree->head = NULL;
    tree->tail = NULL;
    tree->is_set = true;
    IR_Type* type = *target_type;
    if (type->type_kind == TYPE_ARRAY && type->type.array.length == 0) {
        type = create_struct(IR_Type);
        *type = **target_type;
        *target_type = type;
        tree->type = type;
    }

    if (node->is_assignment_expr) {
        assert(node->init.assignment_expr != NULL);
        IR_Expression* expr = analyze_assignment_expression(ctx, node->init.assignment_expr);
        if (expr == NULL) return;
        expr = analyze_initializer_scalar(ctx, node->token, expr, type);
        if (expr != NULL) {
            tree->expr = expr;
            tree->token = expr->token;
        }
        return;
    }

    assert(node->init.inits != NULL);
    if (type->type_kind != TYPE_ARRAY && type->type_kind != TYPE_STRUCT && type->type_kind != TYPE_UNION) {
        bool is_first = true;
        foreach (AST_InitializerItem*, item, node->init.inits) {
            assert(item->token != NULL);
            assert(item->initializer != NULL);
            if (!list_empty(item->designation)) {
                semantic_error(item->token, "Designator is not allowed for scalar type");
                analyze_error_initializer(ctx, item->initializer);
                continue;
            }
            if (!is_first) {
                semantic_warn(item->token, "Excess elements in scalar initializer");
                analyze_error_initializer(ctx, item->initializer);
                continue;
            }
            is_first = false;
            if (!item->initializer->is_assignment_expr)
                semantic_warn(item->token, "Too many braces around scalar initializer");
            analyze_initializer(ctx, item->initializer, target_type, tree);
        }
        return;
    }

    if (list_empty(node->init.inits)) {
        if (type->type_kind == TYPE_ARRAY && type->type.array.length == 0)
            semantic_error(node->token, "Cannot deduce array size from empty initializer");
        return;
    }

    InitCursor* cursor = &(InitCursor){.node = node->init.inits->head, .designator = NULL, .expr = NULL};
    assert(cursor->node != NULL && cursor->node->data != NULL);
    AST_InitializerItem* item = cursor->node->data;
    if (!list_empty(item->designation))
        cursor->designator = item->designation->head;

    if (type->type_kind == TYPE_ARRAY && is_char_type(type->type.array.element_type) && cursor->designator == NULL) {
        if (item->initializer->is_assignment_expr) {
            cursor->expr = analyze_assignment_expression(ctx, item->initializer->init.assignment_expr);
            if (cursor->expr == NULL || cursor->expr->expr_type == EXPR_STRING) {
                if (cursor->expr != NULL) {
                    IR_Expression* expr = analyze_initializer_scalar(ctx, item->token, cursor->expr, type);
                    if (expr != NULL) {
                        tree->expr = expr;
                        tree->token = expr->token;
                    }
                    if (cursor->node->next != NULL)
                        semantic_warn(((AST_InitializerItem*)cursor->node->next->data)->token, "Excess elements in char array initializer");
                }
                for (ListNode* excess = cursor->node->next; excess != NULL; excess = excess->next)
                    analyze_error_initializer(ctx, ((AST_InitializerItem*)excess->data)->initializer);
                return;
            }
        }
    }
    analyze_initializer_items(ctx, type, cursor, true, tree);
}

static void analyze_static_assert_decl(Semantic* ctx, AST_StaticAssertDecl* node) {
    assert(node != NULL);
    assert(node->token != NULL);
    assert(node->expr != NULL);
    assert(node->expr->token != NULL);
    assert(node->message != NULL);
    assert(node->message->type == TOKEN_STRING);

    IR_Expression* expr = analyze_conditional_expression(ctx, node->expr);
    if (expr == NULL) return;
    intmax_t value = 0;
    if (!eval_const_int(expr, &value))
        semantic_error(node->expr->token, "This expression is not a constant expression.");
    else if (value == 0)
        static_assert_report(ctx, node->token, node->message->literal.str);
}

static IR_Decl* analyze_init_decl(Semantic* ctx, AST_InitDecl* node, DeclSpecInfo* info) {
    assert(node != NULL);
    assert(node->token != NULL);
    assert(node->declarator != NULL);

    IR_Type* type = NULL;
    Token* id = analyze_declarator(ctx, node->declarator, info->type, &type);
    assert(id != NULL);
    if (type == NULL) return NULL;

    IR_SymbolKind kind = SYMBOL_VAR;
    if (info->storage == KEYWORD_TYPEDEF) kind = SYMBOL_TYPEDEF;
    else if (type->type_kind == TYPE_FUNCTION) kind = SYMBOL_FUNC;

    // TODO: `typedef int F(void); F f, g;` makes f and g share the proto of the typedef, so g overwrites the name; copy the proto in this case
    if (kind == SYMBOL_FUNC)
        type->type.func_type->name = id->value;

    if (kind != SYMBOL_FUNC && (info->is_inline || info->is_noreturn))
        semantic_warn(id, "Function specifier on a non-function declaration");
    if (info->align != 0) {
        if (kind == SYMBOL_TYPEDEF)
            semantic_error(info->align_keyword, "Alignment specifier is not allowed for typedef");
        else if (kind == SYMBOL_FUNC)
            semantic_error(info->align_keyword, "Alignment specifier is not allowed for function");
        else if (info->storage == KEYWORD_REGISTER)
            semantic_error(info->align_keyword, "Alignment specifier is not allowed for register object");
        else if (info->align < type->align)
            semantic_error(info->align_keyword, "Alignment specifier cannot reduce the alignment of the type");
    }
    if (info->is_thread_local) {
        if (kind == SYMBOL_FUNC)
            semantic_error(id, "Thread-local storage class is not allowed for function");
        else if (ctx->scope->kind != SCOPE_FILE && info->storage == NULL)
            semantic_error(id, "Block-scope thread-local variable must be 'static' or 'extern'");
    }

    IR_Symbol* symbol = declare_name(ctx, id, type, kind, info->storage);
    if (symbol == NULL) return NULL;

    if (kind == SYMBOL_TYPEDEF) {
        if (node->initializer != NULL)
            semantic_error(node->token, "typedef is initialized");
        return NULL;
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
        bool is_allowed = false;
        if (node->initializer != NULL)
            is_allowed = symbol->type->type_kind == TYPE_ARRAY;
        else
            is_allowed = info->storage == KEYWORD_EXTERN || (ctx->scope->kind == SCOPE_FILE && symbol->type->type_kind != TYPE_VOID);
        if (!is_allowed) {
            semantic_error(id, "Variable has incomplete type");
            return NULL;
        }
    }

    IR_Decl* decl = create_struct(IR_Decl);
    *decl = (IR_Decl){.token = node->token, .symbol = symbol};
    if (kind == SYMBOL_FUNC) {
        if (node->initializer != NULL)
            semantic_error(node->token, "Function is initialized like a variable");
        decl->is_func_proto = true;
        decl->decl.func_proto = type->type.func_type;
    } else if (node->initializer != NULL) {
        InitNode* tree = create_init_tree(symbol->type);
        analyze_initializer(ctx, node->initializer, &symbol->type, tree);
        decl->decl.initializer = create_list(IR_Initializer*);
        convert_init_tree(tree, false, decl->decl.initializer);
        symbol->is_defined = true;
    }
    return decl;
}

static list(IR_Decl*) analyze_var_decl(Semantic* ctx, AST_VarDecl* node) {
    assert(node != NULL);
    assert(node->token != NULL);
    if (!node->is_static_assert_decl) {
        assert(node->decl.general_decl.decl_specs != NULL);
        assert(node->decl.general_decl.init_decls != NULL);
    } else
        assert(node->decl.static_assert_decl != NULL);

    list(IR_Decl*) result = create_list(IR_Decl*);
    if (node->is_static_assert_decl) {
        analyze_static_assert_decl(ctx, node->decl.static_assert_decl);
        return result;
    }
    DeclSpecInfo* info = analyze_decl_specs(ctx, node->decl.general_decl.decl_specs, list_empty(node->decl.general_decl.init_decls));
    if (info == NULL) return result;

    foreach (AST_InitDecl*, init_decl, node->decl.general_decl.init_decls) {
        IR_Decl* decl = analyze_init_decl(ctx, init_decl, info);
        if (decl != NULL)
            append(result, decl);
    }
    return result;
}

static IR_FuncDef* analyze_func_decl(Semantic* ctx, AST_FuncDecl* node) {
    assert(node != NULL);
    assert(node->token != NULL);
    assert(node->decl_specs != NULL);
    assert(node->declarator != NULL);
    assert(node->body != NULL);

    DeclSpecInfo* info = analyze_decl_specs(ctx, node->decl_specs, false);
    if (info == NULL) return NULL;
    if (info->storage == KEYWORD_TYPEDEF || info->storage == KEYWORD_REGISTER || info->storage == KEYWORD_AUTO) {
        semantic_error(node->token, "Invalid storage class for function");
        return NULL;
    }
    if (info->is_thread_local)
        semantic_error(node->token, "Thread-local storage class is not allowed for function");
    if (info->align != 0)
        semantic_error(info->align_keyword, "Alignment specifier is not allowed for function");
    IR_Type* type = NULL;
    Token* id = analyze_declarator(ctx, node->declarator, info->type, &type);
    assert(id != NULL);
    if (type == NULL) return NULL;
    if (type->type_kind != TYPE_FUNCTION || type == info->type) {
        semantic_error(node->token, "Function declarator must have function type");
        return NULL;
    }
    IR_FuncProto* proto = type->type.func_type;
    proto->name = id->value;
    if (proto->return_type->type_kind != TYPE_VOID && !is_complete_type(proto->return_type)) {
        semantic_error(node->token, "Function has incomplete return type");
        return NULL;
    }
    bool has_error = false;
    foreach (IR_Param*, param, proto->params) {
        if (!is_complete_type(param->type)) {
            semantic_error(param->token, "Function has incomplete parameter type");
            has_error = true;
        }
        if (param->symbol == NULL)
            semantic_warn(param->token, "Function has unnamed parameter");
    }
    if (has_error) return NULL;
    IR_Symbol* symbol = declare_name(ctx, id, type, SYMBOL_FUNC, info->storage);
    if (symbol == NULL) return NULL;
    if (symbol->is_defined) {
        semantic_error(node->token, "Function is already defined");
        return NULL;
    }
    symbol->is_defined = true;
    symbol->is_inline |= info->is_inline;
    symbol->is_noreturn |= info->is_noreturn;
    IR_FuncDef* func = create_struct(IR_FuncDef);
    *func = (IR_FuncDef){.token = node->token, .proto = proto, .locals = create_list(IR_Symbol*), .labels = create_list(IR_Symbol*)};

    ctx->func = func;
    proto->scope->kind = SCOPE_BLOCK;
    func->body = analyze_compound_stmt(ctx, node->body, node->token, proto->scope);
    ctx->func = NULL;

    // TODO: handle goto-statement and label-statement
    foreach (IR_Symbol*, label, func->labels) {
        if (!label->is_defined)
            semantic_error(label->token, "Label is used but not defined");
    }
    return func;
}

static list(IR_ExternDecl*) analyze_extern_decl(Semantic* ctx, AST_ExternDecl* node) {
    assert(node != NULL);
    assert(node->token != NULL);
    if (node->is_func_decl)
        assert(node->decl.func_decl != NULL);
    else
        assert(node->decl.var_decl != NULL);

    list(IR_ExternDecl*) result = create_list(IR_ExternDecl*);
    if (node->is_func_decl) {
        IR_FuncDef* func_def = analyze_func_decl(ctx, node->decl.func_decl);
        if (func_def == NULL) return result;
        IR_ExternDecl* extern_decl = create_struct(IR_ExternDecl);
        *extern_decl = (IR_ExternDecl){.token = node->token, .decl.func_def = func_def, .is_func = true, .is_func_def = true};
        append(result, extern_decl);
        return result;
    }
    foreach (IR_Decl*, decl, analyze_var_decl(ctx, node->decl.var_decl)) {
        IR_ExternDecl* extern_decl = create_struct(IR_ExternDecl);
        if (decl->is_func_proto)
            *extern_decl = (IR_ExternDecl){.token = node->token, .decl.func_proto = decl->decl.func_proto, .is_func = true};
        else
            *extern_decl = (IR_ExternDecl){.token = node->token, .decl.var_decl = decl};
        append(result, extern_decl);
    }
    return result;
}

IR_TU* semantic_analyze(AST_TU* ast) {
    assert(ast != NULL);
    assert(ast->token != NULL);
    assert(ast->filename != NULL);
    assert(ast->extern_decls != NULL);

    IR_TU* tu = create_struct(IR_TU);
    *tu = (IR_TU){.token = ast->token, .extern_decls = create_list(IR_ExternDecl*), .global_scope = create_scope(NULL, SCOPE_FILE), .static_vars = create_list(IR_Symbol*), .filename = ast->filename};
    Semantic ctx = {.tu = tu, .func = NULL, .scope = tu->global_scope, .error_count = 0};
    foreach (AST_ExternDecl*, extern_decl, ast->extern_decls)
        foreach (IR_ExternDecl*, decl, analyze_extern_decl(&ctx, extern_decl))
            append(tu->extern_decls, decl);
    return tu;
}
