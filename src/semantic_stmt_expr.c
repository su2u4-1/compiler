#include "semantic_internal.h"
#include "target.h"

#define integer_rank(t) ((t->type_kind) == TYPE_INT || (t->type_kind) == TYPE_U_INT ? 1 : ((t->type_kind) == TYPE_LONG || (t->type_kind) == TYPE_U_LONG ? 2 : 3))
#define float_rank(t) (!is_floating_type(t) ? 0 : ((t->type_kind) == TYPE_FLOAT || (t->type_kind) == TYPE_FLOAT_COMPLEX ? 1 : ((t->type_kind) == TYPE_DOUBLE || (t->type_kind) == TYPE_DOUBLE_COMPLEX ? 2 : 3)))
#define is_complex_type(t) ((t->type_kind) == TYPE_FLOAT_COMPLEX || (t->type_kind) == TYPE_DOUBLE_COMPLEX || (t->type_kind) == TYPE_LONG_DOUBLE_COMPLEX)
#define is_imaginary_type(t) ((t->type_kind) == TYPE_FLOAT_IMAGINARY || (t->type_kind) == TYPE_DOUBLE_IMAGINARY || (t->type_kind) == TYPE_LONG_DOUBLE_IMAGINARY)
#define is_bitfield(e) ((e)->expr_type == EXPR_MEMBER && (e)->expr.member.member->bitfield_size >= 0)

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

static bool is_unsigned_type(IR_Type* type) {
    if (type->type_kind == TYPE_U_CHAR) return true;
    if (type->type_kind == TYPE_U_SHORT) return true;
    if (type->type_kind == TYPE_U_INT) return true;
    if (type->type_kind == TYPE_U_LONG) return true;
    if (type->type_kind == TYPE_U_LONG_LONG) return true;
    if (type->type_kind == TYPE_BOOL) return true;
    if (type->type_kind == TYPE_CHAR && !CHAR_IS_SIGNED) return true;
    return false;
}

static IR_Expression* cast_to(Semantic* ctx, IR_Expression* expr, IR_Type* type) {
    assert(expr != NULL);
    assert(type != NULL);
    if (!is_bitfield(expr)) {
        if (expr->type == type) return expr;
        if (is_arithmetic_type(expr->type) && is_arithmetic_type(type) && expr->type->type_kind == type->type_kind && type->type_kind != TYPE_ENUM)
            return expr;
    }
    if (is_integer_type(type) || type->type_kind == TYPE_FLOAT || type->type_kind == TYPE_DOUBLE || type->type_kind == TYPE_LONG_DOUBLE) {
        if (expr->expr_type == EXPR_CONSTANT_INT || expr->expr_type == EXPR_CONSTANT_FLOAT) {
            assert(is_arithmetic_type(expr->type));
            uint8_t bits = type->type_kind == TYPE_LONG_DOUBLE ? LONG_DOUBLE_BITS : (uint8_t)type->size * 8;
            if (type->type_kind == TYPE_BOOL) {
                bool is_zero = expr->expr_type == EXPR_CONSTANT_INT ? integer_is_zero(expr->expr.int_value) : float_is_zero(expr->expr.float_value);
                expr->expr_type = EXPR_CONSTANT_INT;
                expr->expr.int_value = uintmax_to_integer(is_zero ? 0 : 1, BOOL_SIZE * 8, NULL);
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
                    semantic_warn(expr->token, "Floating-point value out of range for target integer type");
                expr->expr_type = EXPR_CONSTANT_INT;
            } else assert(false);
            expr->type = type;
            return expr;
        }
    }
    IR_Expression* cast_expr = create_struct(IR_Expression);
    cast_expr->token = expr->token;
    cast_expr->type = type;
    cast_expr->expr_type = EXPR_CAST;
    cast_expr->expr.cast = expr;
    return cast_expr;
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

static IR_Expression* value_convert(Semantic* ctx, IR_Expression* expr) {
    assert(expr != NULL);
    if (expr->type->type_kind == TYPE_ARRAY)
        return cast_to(ctx, expr, create_pointer_type(expr->token, expr->type->type.array.element_type));
    if (expr->type->type_kind == TYPE_FUNCTION)
        return cast_to(ctx, expr, create_pointer_type(expr->token, expr->type));
    expr->type = remove_qualifier(expr->type);
    expr->is_lvalue = false;
    return expr;
}

static IR_Type* integer_promote(IR_Type* type) {
    // TODO: bit-fields narrower than int should promote to int
    if (is_integer_type(type)) {
        if (type->type_kind == TYPE_BOOL || is_char_type(type) || type->type_kind == TYPE_SHORT || type->type_kind == TYPE_U_SHORT || type->type_kind == TYPE_ENUM)
            type = create_basic_type(type->token, is_unsigned_type(type) && type->size == INT_SIZE ? TYPE_U_INT : TYPE_INT, INT_SIZE, INT_ALIGN);
    } else if (!is_floating_type(type))
        assert(false);
    return type;
}

static IR_Type* usual_arith_convert(IR_Type* a, IR_Type* b) {
    assert(a != NULL && b != NULL);
    assert(is_arithmetic_type(a) && is_arithmetic_type(b));
    assert(!is_imaginary_type(a) && !is_imaginary_type(b));

    if (is_floating_type(a) || is_floating_type(b)) {
        bool has_complex = is_complex_type(a) || is_complex_type(b);
        if (float_rank(a) == 3 || float_rank(b) == 3) {
            if (has_complex)
                return create_basic_type(NULL, TYPE_LONG_DOUBLE_COMPLEX, LONG_DOUBLE_COMPLEX_SIZE, LONG_DOUBLE_COMPLEX_ALIGN);
            return create_basic_type(NULL, TYPE_LONG_DOUBLE, LONG_DOUBLE_SIZE, LONG_DOUBLE_ALIGN);
        } else if (float_rank(a) == 2 || float_rank(b) == 2) {
            if (has_complex)
                return create_basic_type(NULL, TYPE_DOUBLE_COMPLEX, DOUBLE_COMPLEX_SIZE, DOUBLE_COMPLEX_ALIGN);
            return create_basic_type(NULL, TYPE_DOUBLE, DOUBLE_SIZE, DOUBLE_ALIGN);
        } else {
            if (has_complex)
                return create_basic_type(NULL, TYPE_FLOAT_COMPLEX, FLOAT_COMPLEX_SIZE, FLOAT_COMPLEX_ALIGN);
            return create_basic_type(NULL, TYPE_FLOAT, FLOAT_SIZE, FLOAT_ALIGN);
        }
    }
    a = integer_promote(a);
    b = integer_promote(b);
    if (integer_rank(a) < integer_rank(b)) {
        IR_Type* tmp = a;
        a = b;
        b = tmp;
    }
    if (!is_unsigned_type(a) && is_unsigned_type(b) && a->size == b->size) {
        if (a->type_kind == TYPE_INT)
            return create_basic_type(NULL, TYPE_U_INT, UNSIGNED_INT_SIZE, UNSIGNED_INT_ALIGN);
        if (a->type_kind == TYPE_LONG)
            return create_basic_type(NULL, TYPE_U_LONG, UNSIGNED_LONG_SIZE, UNSIGNED_LONG_ALIGN);
        if (a->type_kind == TYPE_LONG_LONG)
            return create_basic_type(NULL, TYPE_U_LONG_LONG, UNSIGNED_LONG_LONG_SIZE, UNSIGNED_LONG_LONG_ALIGN);
    }
    return a;
}

static bool is_compatible_type(IR_Type* a, IR_Type* b) {
    assert(a != NULL && b != NULL);
    if (a == b)
        return true;
    if (a->is_atomic != b->is_atomic || a->is_const != b->is_const || a->is_volatile != b->is_volatile || a->is_restrict != b->is_restrict)
        return false;
    if ((a->type_kind == TYPE_ENUM && b->type_kind == TYPE_INT) || (a->type_kind == TYPE_INT && b->type_kind == TYPE_ENUM))
        return true;
    if (a->type_kind != b->type_kind)
        return false;
    // cast to int to silence clang warning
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
        case TYPE_FUNCTION: {
            if (a->type.func_type->is_variadic != b->type.func_type->is_variadic) return false;
            if (!is_compatible_type(a->type.func_type->return_type, b->type.func_type->return_type)) return false;
            assert(a->type.func_type->params != NULL && b->type.func_type->params != NULL);
            ListNode* param_a = a->type.func_type->params->head;
            ListNode* param_b = b->type.func_type->params->head;
            while (param_a != NULL && param_b != NULL) {
                IR_Param* pa = (IR_Param*)param_a->data;
                IR_Param* pb = (IR_Param*)param_b->data;
                if (!is_compatible_type(remove_qualifier(pa->type), remove_qualifier(pb->type)))
                    return false;
                param_a = param_a->next;
                param_b = param_b->next;
            }
            if (param_a != NULL || param_b != NULL)
                return false;
            __attribute__((fallthrough));
        }
        default: return true;
    }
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

static IR_Type* get_type_by_integer_literal(Integer* literal, Token* token) {
    switch (literal->source_type) {
        case SOURCE_TYPE_INT: return create_basic_type(token, TYPE_INT, INT_SIZE, INT_ALIGN);
        case SOURCE_TYPE_UNSIGNED_INT: return create_basic_type(token, TYPE_U_INT, UNSIGNED_INT_SIZE, UNSIGNED_INT_ALIGN);
        case SOURCE_TYPE_LONG: return create_basic_type(token, TYPE_LONG, LONG_SIZE, LONG_ALIGN);
        case SOURCE_TYPE_UNSIGNED_LONG: return create_basic_type(token, TYPE_U_LONG, UNSIGNED_LONG_SIZE, UNSIGNED_LONG_ALIGN);
        case SOURCE_TYPE_LONG_LONG: return create_basic_type(token, TYPE_LONG_LONG, LONG_LONG_SIZE, LONG_LONG_ALIGN);
        case SOURCE_TYPE_UNSIGNED_LONG_LONG: return create_basic_type(token, TYPE_U_LONG_LONG, UNSIGNED_LONG_LONG_SIZE, UNSIGNED_LONG_LONG_ALIGN);
        case SOURCE_TYPE_CHAR:
        case SOURCE_TYPE_SIGNED_CHAR:
        case SOURCE_TYPE_UNSIGNED_CHAR:
        case SOURCE_TYPE_SHORT:
        case SOURCE_TYPE_UNSIGNED_SHORT:
        default: assert(false); return NULL;
    }
}

static IR_Expression* analyze_expression(Semantic* ctx, list(AST_AssignmentExpression*) exprs);
static IR_Expression* analyze_primary_expression(Semantic* ctx, AST_PrimaryExpression* node) {
    assert(node != NULL);
    assert(node->token != NULL);

    IR_Expression* expr = create_struct(IR_Expression);
    expr->token = node->token;
    expr->is_lvalue = false;
    switch (node->primary_type) {
        case PRIMARY_IDENTIFIER:
            expr->expr.symbol = find_symbol(ctx->scope, node->primary.identifier->value, true, false);
            if (expr->expr.symbol == NULL) {
                semantic_error(node->token, string_splice("Undeclared identifier '%s'", node->primary.identifier->value));
                return NULL;
            }
            switch (expr->expr.symbol->kind) {
                case SYMBOL_VAR:
                    expr->expr_type = EXPR_VAR;
                    expr->is_lvalue = true;
                    expr->type = expr->expr.symbol->type;
                    break;
                case SYMBOL_FUNC:
                    expr->expr_type = EXPR_VAR;
                    expr->type = expr->expr.symbol->type;
                    break;
                case SYMBOL_ENUM_CONST:
                    expr->expr_type = EXPR_CONSTANT_INT;
                    expr->expr.int_value = intmax_to_integer(expr->expr.symbol->enum_value, INT_SIZE * 8, NULL);
                    expr->type = get_type_by_integer_literal(&expr->expr.int_value, node->token);
                    break;
                case SYMBOL_TYPEDEF:
                case SYMBOL_TAG:
                case SYMBOL_LABEL:
                default: assert(false);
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
                case SOURCE_TYPE_FLOAT: expr->type = create_basic_type(node->token, TYPE_FLOAT, FLOAT_SIZE, FLOAT_ALIGN); break;
                case SOURCE_TYPE_DOUBLE: expr->type = create_basic_type(node->token, TYPE_DOUBLE, DOUBLE_SIZE, DOUBLE_ALIGN); break;
                case SOURCE_TYPE_LONG_DOUBLE: expr->type = create_basic_type(node->token, TYPE_LONG_DOUBLE, LONG_DOUBLE_SIZE, LONG_DOUBLE_ALIGN); break;
                default: assert(false);
            }
            break;
        case PRIMARY_STRING_LITERAL: {
            expr->expr_type = EXPR_STRING;
            expr->expr.string_literal = node->primary.string_literal->literal.str;
            expr->type = create_struct(IR_Type);
            uintmax_t length = node->primary.string_literal->literal.str.length + 1;
            *expr->type = (IR_Type){.token = node->token, .type.array = {.element_type = create_basic_type(node->token, TYPE_CHAR, CHAR_SIZE, CHAR_ALIGN), .length = length}, .type_kind = TYPE_ARRAY, .size = length * CHAR_SIZE, .align = CHAR_ALIGN};
            expr->is_lvalue = true;
            break;
        }
        case PRIMARY_EXPRESSION:
            return analyze_expression(ctx, node->primary.expr);
        case PRIMARY_GENERIC_SELECTION: {
            IR_Expression* exp = analyze_assignment_expression(ctx, node->primary.generic_selection.expr);
            if (exp == NULL) return NULL;
            IR_Type* target_type = value_convert(ctx, exp)->type;
            IR_Expression* default_expr = NULL;
            IR_Expression* result = NULL;
            bool has_error = false, has_default = false;
            list(IR_Type*) generic_types = create_list(IR_Type*);
            foreach (AST_GenericAssociation*, assoc, node->primary.generic_selection.generic_assoc_list) {
                IR_Expression* assoc_expr = analyze_assignment_expression(ctx, assoc->assignment_expr);
                if (assoc_expr == NULL) has_error = true;
                if (assoc->type_name != NULL) {
                    IR_Type* assoc_type = analyze_type_name(ctx, assoc->type_name);
                    if (assoc_type == NULL)
                        has_error = true;
                    else if (!is_complete_type(assoc_type)) {
                        semantic_error(assoc->token, "Generic association has incomplete type");
                        has_error = true;
                    } else if (assoc_type->type_kind == TYPE_FUNCTION) {
                        semantic_error(assoc->token, "Generic association has function type");
                        has_error = true;
                    } else {
                        foreach (IR_Type*, t, generic_types) {
                            if (is_compatible_type(t, assoc_type)) {
                                semantic_error(assoc->token, "Duplicate generic association type");
                                has_error = true;
                                goto break_foreach_in_analyze_primary_expression;
                            }
                        }
                        append(generic_types, assoc_type);
                        if (is_compatible_type(target_type, assoc_type))
                            result = assoc_expr;
                    break_foreach_in_analyze_primary_expression:;
                    }
                } else {
                    if (has_default) {
                        semantic_error(assoc->token, "Duplicate default association in generic selection");
                        has_error = true;
                    }
                    default_expr = assoc_expr;
                    has_default = true;
                }
            }
            if (has_error) return NULL;
            else if (result != NULL) return result;
            else if (default_expr != NULL) return default_expr;
            semantic_error(node->token, "No matching generic association and no default association");
            return NULL;
        }
        default: assert(false);
    }
    return expr;
}

static IR_Expression* analyze_postfix_compound_literal(Semantic* ctx, Token* token, AST_TypeName* type_name, list(AST_InitializerItem*) initializer_list) {
    IR_Expression* expr = create_struct(IR_Expression);
    expr->token = token;

    IR_Type* type = analyze_type_name(ctx, type_name);
    if (type == NULL) return NULL;
    if (type->type_kind == TYPE_FUNCTION) {
        semantic_error(token, "Compound literal has function type");
        return NULL;
    }
    if (type->type_kind != TYPE_ARRAY && !is_complete_type(type)) {
        semantic_error(token, "Compound literal has incomplete type");
        return NULL;
    }
    expr->expr_type = EXPR_COMPOUND_LITERAL;

    AST_Initializer init_node = {.token = token, .init.inits = initializer_list, .is_assignment_expr = false};
    InitNode* tree = create_init_tree(type);
    analyze_initializer(ctx, &init_node, &type, tree);
    expr->expr.compound_literal.init_list = create_list(IR_Initializer*);
    convert_init_tree(tree, false, expr->expr.compound_literal.init_list);

    // TODO: declare_name does not handle unnamed objects yet
    expr->expr.compound_literal.memory = declare_name(ctx, NULL, type, SYMBOL_VAR, NULL);
    if (expr->expr.compound_literal.memory == NULL) return NULL;
    expr->expr.compound_literal.type_name = expr->type = type;
    expr->is_lvalue = true;
    return expr;
}

static IR_Expression* analyze_postfix_expression(Semantic* ctx, AST_PostfixExpression* node);
static IR_Expression* analyze_postfix_array_access(Semantic* ctx, Token* token, AST_PostfixExpression* postfix_expr, list(AST_AssignmentExpression*) index_expr) {
    IR_Expression* expr = create_struct(IR_Expression);
    expr->token = token;
    IR_Expression* array = analyze_postfix_expression(ctx, postfix_expr);
    if (array == NULL) return NULL;
    IR_Expression* index = analyze_expression(ctx, index_expr);
    if (index == NULL) return NULL;
    if (is_integer_type(array->type) && (index->type->type_kind == TYPE_ARRAY || index->type->type_kind == TYPE_POINTER)) {
        IR_Expression* tmp = array;
        array = index;
        index = tmp;
    }

    array = value_convert(ctx, array);
    IR_Type* type = array->type;
    if (type->type_kind != TYPE_POINTER) {
        semantic_error(token, "Array access requires array or pointer type");
        return NULL;
    }
    if (!check_pointer_arith(ctx, type, token))
        return NULL;
    IR_Type* element_type = type->type.pointer_type;
    if (element_type->type_kind == TYPE_FUNCTION) {
        semantic_error(token, "Subscript of pointer to function");
        return NULL;
    }
    if (element_type->type_kind == TYPE_VOID)
        semantic_warn(token, "Dereferencing 'void *' pointer");

    index = value_convert(ctx, index);
    if (!is_integer_type(index->type)) {
        semantic_error(token, "Array index must be an integer type");
        return NULL;
    }
    index = cast_to(ctx, index, create_size_type(token, true));

    IR_Expression* ptr = create_struct(IR_Expression);
    *ptr = (IR_Expression){
        .token = token,
        .expr_type = EXPR_BINARY,
        .expr.binary = {.left = array, .op = SYMBOL_ADD, .right = index},
        .type = create_pointer_type(token, element_type),
        .is_lvalue = false,
    };
    expr->expr_type = EXPR_PREFIX;
    expr->expr.prefix.expr = ptr;
    expr->expr.prefix.op = SYMBOL_MUL;
    expr->type = element_type;
    expr->is_lvalue = true;
    return expr;
}

static IR_Expression* analyze_postfix_func_call(Semantic* ctx, Token* token, AST_PostfixExpression* postfix_expr, list(AST_AssignmentExpression*) args) {
    IR_Expression* expr = create_struct(IR_Expression);
    expr->token = token;
    expr->expr_type = EXPR_CALL;
    expr->expr.call.callee = analyze_postfix_expression(ctx, postfix_expr);
    if (expr->expr.call.callee == NULL) return NULL;
    IR_Type* type = expr->expr.call.callee->type;
    if (type->type_kind != TYPE_FUNCTION && (type->type_kind != TYPE_POINTER || type->type.pointer_type->type_kind != TYPE_FUNCTION)) {
        semantic_error(token, "Callee is not a function or pointer to function");
        return NULL;
    }
    IR_FuncProto* proto = type->type_kind == TYPE_FUNCTION ? type->type.func_type : type->type.pointer_type->type.func_type;
    expr->expr.call.args = create_list(IR_Expression*);

    ListNode* arg_n = args->head;
    ListNode* param_n = proto->params->head;
    while (arg_n != NULL && param_n != NULL) {
        AST_AssignmentExpression* arg = arg_n->data;
        IR_Param* param = param_n->data;

        IR_Expression* arg_expr = analyze_assignment_expression(ctx, arg);
        if (arg_expr == NULL) return NULL;
        arg_expr = convert_for_assignment(ctx, value_convert(ctx, arg_expr), param->type, arg->token);
        if (arg_expr == NULL) return NULL;
        append(expr->expr.call.args, arg_expr);

        arg_n = arg_n->next;
        param_n = param_n->next;
    }
    if (arg_n != NULL) {
        if (!proto->is_variadic) {
            semantic_error(token, "Too many arguments in function call");
            return NULL;
        } else {
            for (; arg_n != NULL; arg_n = arg_n->next) {
                IR_Expression* arg_expr = analyze_assignment_expression(ctx, arg_n->data);
                if (arg_expr == NULL) return NULL;
                arg_expr = value_convert(ctx, arg_expr);
                if (is_integer_type(arg_expr->type))
                    arg_expr = cast_to(ctx, arg_expr, integer_promote(arg_expr->type));
                else if (arg_expr->type->type_kind == TYPE_FLOAT)
                    arg_expr = cast_to(ctx, arg_expr, create_basic_type(arg_expr->token, TYPE_DOUBLE, DOUBLE_SIZE, DOUBLE_ALIGN));
                append(expr->expr.call.args, arg_expr);
            }
        }
    }
    if (param_n != NULL) {
        semantic_error(token, "Too few arguments in function call");
        return NULL;
    }

    if (proto->return_type->type_kind != TYPE_VOID && !is_complete_type(proto->return_type)) {
        semantic_error(token, "Calling function with incomplete return type");
        return NULL;
    }
    expr->type = remove_qualifier(proto->return_type);
    expr->is_lvalue = false;
    return expr;
}

static IR_Expression* analyze_postfix_crem(Semantic* ctx, Token* token, AST_PostfixExpression* postfix_expr, bool is_increment) {
    IR_Expression* expr = create_struct(IR_Expression);
    expr->token = token;
    IR_Expression* operand = analyze_postfix_expression(ctx, postfix_expr);
    if (operand == NULL) return NULL;
    if (!is_scalar_type(operand->type)) {
        semantic_error(token, "Invalid operand type for increment or decrement");
        return NULL;
    }
    if (!check_modifiable_lvalue(ctx, operand, token))
        return NULL;
    if (operand->type->type_kind == TYPE_POINTER && !check_pointer_arith(ctx, operand->type, token))
        return NULL;
    expr->expr_type = EXPR_POSTFIX;
    expr->expr.postfix.is_increment = is_increment;
    expr->expr.postfix.expr = operand;
    expr->type = remove_qualifier(operand->type);
    expr->is_lvalue = false;
    return expr;
}

static IR_Expression* analyze_postfix_member_access(Semantic* ctx, Token* token, AST_PostfixExpression* postfix_expr, Token* identifier, bool is_ptr_access) {
    IR_Expression* expr = create_struct(IR_Expression);
    expr->token = token;
    expr->expr_type = EXPR_MEMBER;
    expr->expr.member.obj = analyze_postfix_expression(ctx, postfix_expr);
    if (expr->expr.member.obj == NULL) return NULL;
    expr->is_lvalue = expr->expr.member.obj->is_lvalue;
    if (is_ptr_access) {
        expr->expr.member.obj = value_convert(ctx, expr->expr.member.obj);
        if (expr->expr.member.obj->type->type_kind != TYPE_POINTER) {
            semantic_error(token, "Member access through pointer requires pointer type");
            return NULL;
        }
        IR_Expression* p = create_struct(IR_Expression);
        p->expr_type = EXPR_PREFIX;
        p->expr.prefix.op = SYMBOL_MUL;
        p->expr.prefix.expr = expr->expr.member.obj;
        p->type = p->expr.prefix.expr->type->type.pointer_type;
        p->is_lvalue = p->type->type_kind != TYPE_FUNCTION;
        p->token = token;
        expr->expr.member.obj = p;
        expr->is_lvalue = true;
    }
    if (expr->expr.member.obj->type->type_kind != TYPE_STRUCT && expr->expr.member.obj->type->type_kind != TYPE_UNION) {
        semantic_error(token, "Member access requires struct or union type");
        return NULL;
    }
    if (expr->expr.member.obj->type->type.struct_union_type->members == NULL) {
        semantic_error(token, "Member access requires complete struct or union type");
        return NULL;
    }
    if (expr->expr.member.obj->type->is_atomic)
        semantic_warn(token, "Accessing a member of an atomic struct or union");
    string name = identifier->value;
    while (true) {
        ListNode* n = find_member(expr->expr.member.obj->type->type.struct_union_type->members, name);
        if (n == NULL) {
            semantic_error(token, string_splice("Member '%s' not found in struct/union", name));
            return NULL;
        }
        expr->expr.member.member = n->data;
        expr->type = add_qualifier(expr->expr.member.member->type, expr->expr.member.obj->type->is_const, expr->expr.member.obj->type->is_volatile, false);
        if (expr->expr.member.member->name == name)
            break;
        IR_Expression* anonymous = create_struct(IR_Expression);
        *anonymous = *expr;
        expr->expr.member.obj = anonymous;
    }
    return expr;
}

static IR_Expression* analyze_postfix_expression(Semantic* ctx, AST_PostfixExpression* node) {
    assert(node != NULL);
    assert(node->token != NULL);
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
                assert(node->expr.postfix_op.identifier == NULL);
                return analyze_postfix_crem(ctx, node->token, node->expr.postfix_op.postfix_expr, node->expr.postfix_op.op_type == POSTFIX_INCREMENT);
            } else
                return analyze_postfix_member_access(ctx, node->token, node->expr.postfix_op.postfix_expr, node->expr.postfix_op.identifier, node->expr.postfix_op.op_type == POSTFIX_MEMBER_ACCESS_PTR);
        default: assert(false);
    }
    return NULL;
}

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
        expr->expr.int_value = uintmax_to_integer(value, SIZE_T_SIZE * 8, NULL);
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
            if (is_bitfield(operand))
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

        operand = value_convert(ctx, operand);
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
            operand = cast_to(ctx, operand, integer_promote(type));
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
            expr->expr.prefix.expr = cast_to(ctx, operand, expr->type);
        }
    } else if (node->expr_type == UNARY_PREFIX) {
        IR_Expression* operand = analyze_unary_expression(ctx, node->expr.prefix.unary_expr);
        if (operand == NULL) return NULL;
        if (node->expr.prefix.op == KEYWORD_SIZEOF) {
            if (is_bitfield(operand)) {
                semantic_error(node->token, "Invalid application of sizeof to a bit-field");
                return NULL;
            }
            uintmax_t value;
            if (!get_size_align(ctx, operand->type, true, node->token, &value))
                return NULL;
            expr->expr_type = EXPR_CONSTANT_INT;
            expr->is_lvalue = false;
            expr->expr.int_value = uintmax_to_integer(value, SIZE_T_SIZE * 8, NULL);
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
    expr = value_convert(ctx, expr);

    if ((type->type_kind == TYPE_STRUCT || type->type_kind == TYPE_UNION) && is_compatible_type(remove_qualifier(type), remove_qualifier(expr->type))) {
        semantic_warn(node->token, "Cast to the same struct or union type");
        return expr;
    }
    if (type->type_kind != TYPE_VOID && (!is_scalar_type(type) || !is_scalar_type(expr->type) || (type->type_kind == TYPE_POINTER && is_floating_type(expr->type)) || (is_floating_type(type) && expr->type->type_kind == TYPE_POINTER))) {
        semantic_error(node->token, "Invalid type conversion in cast expression");
        return NULL;
    }

    expr = cast_to(ctx, expr, type);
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
    left = value_convert(ctx, left);
    right = value_convert(ctx, right);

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
            if (((op != SYMBOL_EQ && op != SYMBOL_NE) || (left_base->type_kind != TYPE_VOID && right_base->type_kind != TYPE_VOID)) && !is_compatible_type(remove_qualifier(left_base), remove_qualifier(right_base)))
                semantic_warn(node->token, "Comparison of distinct pointer types");
        } else if ((op == SYMBOL_EQ || op == SYMBOL_NE) && left_is_ptr && is_null_pointer_constant(right))
            right = cast_to(ctx, right, left->type);
        else if ((op == SYMBOL_EQ || op == SYMBOL_NE) && is_null_pointer_constant(left) && right_is_ptr)
            left = cast_to(ctx, left, right->type);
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
            left = cast_to(ctx, left, expr->type);
            right = cast_to(ctx, right, integer_promote(right->type));
        } else {
            semantic_error(node->token, "Invalid operands for shift operator");
            return NULL;
        }
    } else if (op == SYMBOL_ADD) {  // +
        if (left_is_ptr && is_integer_type(right->type)) {
            if (!check_pointer_arith(ctx, left->type, node->token)) return NULL;
            expr->type = left->type;
            right = cast_to(ctx, right, create_size_type(node->token, true));
        } else if (is_integer_type(left->type) && right_is_ptr) {
            if (!check_pointer_arith(ctx, right->type, node->token)) return NULL;
            expr->type = right->type;
            left = cast_to(ctx, left, create_size_type(node->token, true));
        } else if (is_arithmetic_type(left->type) && is_arithmetic_type(right->type))
            use_same_type = true;
        else {
            semantic_error(node->token, "Invalid operands to binary expression");
            return NULL;
        }
    } else if (op == SYMBOL_SUB) {  // -
        if (left_is_ptr && right_is_ptr) {
            if (!is_compatible_type(remove_qualifier(left->type->type.pointer_type), remove_qualifier(right->type->type.pointer_type))) {
                semantic_error(node->token, "Pointer subtraction of distinct pointer types");
                return NULL;
            }
            if (!check_pointer_arith(ctx, left->type, node->token)) return NULL;
            expr->type = create_size_type(node->token, true);
        } else if (left_is_ptr && is_integer_type(right->type)) {
            if (!check_pointer_arith(ctx, left->type, node->token)) return NULL;
            expr->type = left->type;
            right = cast_to(ctx, right, create_size_type(node->token, true));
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
        left = cast_to(ctx, left, same_type);
        right = cast_to(ctx, right, same_type);
        if (expr->type == NULL)
            expr->type = same_type;
    }
    expr->expr.binary.left = left;
    expr->expr.binary.right = right;

    return expr;
}

IR_Expression* analyze_conditional_expression(Semantic* ctx, AST_ConditionalExpression* node) {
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
    cond_expr = value_convert(ctx, cond_expr);
    true_expr = value_convert(ctx, true_expr);
    false_expr = value_convert(ctx, false_expr);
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
        true_expr = cast_to(ctx, true_expr, expr->type);
        false_expr = cast_to(ctx, false_expr, expr->type);
    } else if (true_is_ptr && false_is_ptr) {
        IR_Type* true_base = true_type->type.pointer_type;
        IR_Type* false_base = false_type->type.pointer_type;
        // TODO: merge qualifiers of both pointed-to types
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
            semantic_warn(node->token, "Pointer type mismatch in conditional expression");
            expr->type = create_pointer_type(node->token, create_basic_type(node->token, TYPE_VOID, VOID_SIZE, VOID_ALIGN));
        }
    } else if (true_is_ptr && is_integer_type(false_type)) {
        if (!is_null_pointer_constant(false_expr))
            semantic_warn(node->token, "Pointer/integer type mismatch in conditional expression");
        expr->type = true_type;
        false_expr = cast_to(ctx, false_expr, true_type);
    } else if (false_is_ptr && is_integer_type(true_type)) {
        if (!is_null_pointer_constant(true_expr))
            semantic_warn(node->token, "Pointer/integer type mismatch in conditional expression");
        expr->type = false_type;
        true_expr = cast_to(ctx, true_expr, false_type);
    } else if (true_type->type_kind == TYPE_VOID || false_type->type_kind == TYPE_VOID) {
        if (true_type->type_kind != false_type->type_kind)
            semantic_warn(node->token, "Only one operand of conditional expression is void");
        expr->type = create_basic_type(node->token, TYPE_VOID, VOID_SIZE, VOID_ALIGN);
    } else if ((true_type->type_kind == TYPE_STRUCT || true_type->type_kind == TYPE_UNION) && is_compatible_type(remove_qualifier(true_type), remove_qualifier(false_type)))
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

IR_Expression* analyze_assignment_expression(Semantic* ctx, AST_AssignmentExpression* node) {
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
    right = value_convert(ctx, right);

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
            right = cast_to(ctx, right, create_size_type(node->token, true));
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

    last_expr = value_convert(ctx, last_expr);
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
                expr = cast_to(ctx, value_convert(ctx, expr), ctx->switch_stmt->stmt.switch_stmt.cond_expr->type);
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

IR_CompoundStatement* analyze_compound_stmt(Semantic* ctx, list(AST_DeclStmt*) stmts, Token* token, IR_Scope* scope) {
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
            cond = value_convert(ctx, cond);
            if (!is_integer_type(cond->type))
                semantic_error(cond->token, "Switch condition must have integer type");
            else
                cond = cast_to(ctx, cond, integer_promote(cond->type));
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
            cond = value_convert(ctx, cond);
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
                stmt->stmt.while_stmt.cond_expr = value_convert(ctx, stmt->stmt.while_stmt.cond_expr);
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
                stmt->stmt.for_stmt.cond_expr = value_convert(ctx, stmt->stmt.for_stmt.cond_expr);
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
