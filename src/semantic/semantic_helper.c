#include "semantic_internal.h"

bool is_unsigned_type(IR_Type* type) {
    if (type->type_kind == TYPE_U_CHAR) return true;
    if (type->type_kind == TYPE_U_SHORT) return true;
    if (type->type_kind == TYPE_U_INT) return true;
    if (type->type_kind == TYPE_U_LONG) return true;
    if (type->type_kind == TYPE_U_LONG_LONG) return true;
    if (type->type_kind == TYPE_BOOL) return true;
    if (type->type_kind == TYPE_CHAR && !CHAR_IS_SIGNED) return true;
    return false;
}

void report_error(Semantic* ctx, Token* token, char* msg, bool is_warning) {
    if (is_warning)
        fprintf(stderr, "[Semantic warning] at %s:%zu:%zu: %s\n", token->filename, token->line, token->column, msg);
    else {
        fprintf(stderr, "[Semantic error] at %s:%zu:%zu: %s\n", token->filename, token->line, token->column, msg);
        ctx->error_count++;
    }
}

IR_Scope* create_scope(IR_Scope* parent, IR_ScopeKind kind) {
    IR_Scope* scope = create_struct(IR_Scope);
    *scope = (IR_Scope){.parent = parent, .kind = kind, .names = create_list(IR_Symbol*), .tags = create_list(IR_Symbol*)};
    return scope;
}

IR_Symbol* create_symbol(Token* token, string name, IR_Type* type, IR_SymbolKind kind) {
    IR_Symbol* symbol = create_struct(IR_Symbol);
    *symbol = (IR_Symbol){.token = token, .name = name, .type = type, .kind = kind, .linkage = LINKAGE_NONE};
    return symbol;
}

IR_Symbol* find_symbol(IR_Scope* scope, string name, bool search_names, bool current_only) {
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

IR_Symbol* declare_name(Semantic* ctx, Token* id, IR_Type* type, IR_SymbolKind kind, string storage) {
    if (id == NULL) {
        IR_Symbol* symbol = create_symbol(NULL, NULL, type, kind);
        if (ctx->scope->kind == SCOPE_FILE) {
            symbol->is_static_storage = true;
            append(ctx->tu->static_vars, symbol);
        } else if (ctx->scope->kind == SCOPE_BLOCK)
            append(ctx->func->locals, symbol);
        return symbol;
    }
    if (type->type_kind == TYPE_FUNCTION) {
        if (storage == KEYWORD_AUTO || storage == KEYWORD_REGISTER || (ctx->scope->kind != SCOPE_FILE && storage == KEYWORD_STATIC)) {
            semantic_error(id, "Invalid storage class for function declaration");
            return NULL;
        }
    }
    if (ctx->scope->kind == SCOPE_FILE && (storage == KEYWORD_AUTO || storage == KEYWORD_REGISTER)) {
        semantic_error(id, "Invalid storage class for file-scope declaration");
        return NULL;
    }
    IR_Symbol* symbol = find_symbol(ctx->scope, id->value, true, true);
    IR_Linkage linkage = LINKAGE_NONE;
    // TODO: block-scope extern should inherit linkage from outer scopes
    if (storage == KEYWORD_STATIC && ctx->scope->kind == SCOPE_FILE)
        linkage = LINKAGE_INTERNAL;
    else if (storage == KEYWORD_EXTERN || (storage == NULL && type->type_kind == TYPE_FUNCTION))
        linkage = symbol != NULL ? symbol->linkage : LINKAGE_EXTERNAL;
    else if ((kind == SYMBOL_VAR || kind == SYMBOL_FUNC) && storage == NULL && ctx->scope->kind == SCOPE_FILE)
        linkage = LINKAGE_EXTERNAL;
    if (symbol != NULL) {
        if (kind != symbol->kind)
            semantic_error(id, string_splice("Redeclaration of '%s' with different kind", id->value));
        else if (symbol->kind == SYMBOL_ENUM_CONST)
            semantic_error(id, string_splice("Redeclaration of enum constant '%s'", id->value));
        else if (symbol->kind == SYMBOL_TYPEDEF) {
            if (is_compatible_type(symbol->type, type)) return symbol;
            semantic_error(id, string_splice("Redeclaration of '%s' with incompatible type", id->value));
        } else {
            if (symbol->linkage == LINKAGE_NONE || linkage == LINKAGE_NONE)
                semantic_error(id, string_splice("Redeclaration of '%s'", id->value));
            else if (symbol->linkage != linkage)
                semantic_error(id, string_splice("Redeclaration of '%s' with different linkage", id->value));
            else if (!is_compatible_type(symbol->type, type))
                semantic_error(id, string_splice("Redeclaration of '%s' with incompatible type", id->value));
            else {
                if (type->type_kind == TYPE_ARRAY && !is_complete_type(symbol->type) && is_complete_type(type))
                    symbol->type = type;
                if (kind == SYMBOL_VAR && !symbol->is_defined && ctx->scope->kind == SCOPE_FILE && storage != KEYWORD_EXTERN)
                    symbol->is_tentative = true;
                return symbol;
            }
        }
        return NULL;
    } else {
        symbol = create_symbol(id, id->value, type, kind);
        symbol->linkage = linkage;
        if (kind == SYMBOL_VAR) {
            symbol->is_register = (storage == KEYWORD_REGISTER);
            if (ctx->scope->kind == SCOPE_FILE) {
                symbol->is_static_storage = true;
                symbol->is_tentative = (storage != KEYWORD_EXTERN);
            } else if (ctx->scope->kind == SCOPE_BLOCK) {
                if (storage == KEYWORD_EXTERN)
                    symbol->is_static_storage = true;
                else if (storage == KEYWORD_STATIC) {
                    symbol->is_static_storage = true;
                    append(ctx->tu->static_vars, symbol);
                } else
                    append(ctx->func->locals, symbol);
            }
        }
        append(ctx->scope->names, symbol);
        return symbol;
    }
}

static bool eval_integer(IR_Expression* expr, Integer* out) {
    assert(expr != NULL);
    assert(out != NULL);
    Integer value;

    switch (expr->expr_type) {
        case EXPR_VAR:
            if (expr->expr.symbol->kind == SYMBOL_ENUM_CONST) {
                TVStatus status;
                value = intmax_to_integer(expr->expr.symbol->enum_value, INT_SIZE * 8, &status);
                if (status != TV_OK) return false;
                break;
            } else return false;
        case EXPR_CONSTANT_INT:
            value = expr->expr.int_value;
            break;
        case EXPR_PREFIX:
            if (expr->expr.prefix.op == SYMBOL_SUB || expr->expr.prefix.op == SYMBOL_BITWISE_NOT || expr->expr.prefix.op == SYMBOL_LOGICAL_NOT) {
                if (!eval_integer(expr->expr.prefix.expr, &value)) return false;
                TVStatus status = TV_OK;
                if (expr->expr.prefix.op == SYMBOL_SUB)
                    value = integer_neg(value, &status);
                else if (expr->expr.prefix.op == SYMBOL_BITWISE_NOT)
                    value = integer_not(value);
                else
                    value = intmax_to_integer(integer_is_zero(value) ? 1 : 0, INT_SIZE * 8, NULL);
                // TODO: overflow should be a warning and keep the wrapped value like gcc and clang
                if (status != TV_OK) return false;
                break;
            } else return false;
        case EXPR_BINARY: {
            Integer left, right;
            if (!eval_integer(expr->expr.binary.left, &left)) return false;
            if (expr->expr.binary.op == SYMBOL_LOGICAL_AND && integer_is_zero(left)) {
                value = intmax_to_integer(0, INT_SIZE * 8, NULL);
                break;
            }
            if (expr->expr.binary.op == SYMBOL_LOGICAL_OR && !integer_is_zero(left)) {
                value = intmax_to_integer(1, INT_SIZE * 8, NULL);
                break;
            }
            if (!eval_integer(expr->expr.binary.right, &right)) return false;
            TVStatus status = TV_OK;
            if (expr->expr.binary.op == SYMBOL_ADD) value = integer_add(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_SUB) value = integer_sub(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_MUL) value = integer_mul(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_DIV) value = integer_div(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_MOD) value = integer_mod(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_L_SHIFT) value = integer_shl(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_R_SHIFT) value = integer_shr(left, right, &status);
            else if (expr->expr.binary.op == SYMBOL_LT || expr->expr.binary.op == SYMBOL_GT || expr->expr.binary.op == SYMBOL_LE || expr->expr.binary.op == SYMBOL_GE || expr->expr.binary.op == SYMBOL_EQ || expr->expr.binary.op == SYMBOL_NE) {
                TVCompare com = integer_cmp(left, right);
                if (com == TV_UNORDERED) return false;
                if (expr->expr.binary.op == SYMBOL_LT) value = intmax_to_integer(com == TV_LESS ? 1 : 0, INT_SIZE * 8, NULL);
                else if (expr->expr.binary.op == SYMBOL_GT) value = intmax_to_integer(com == TV_GREATER ? 1 : 0, INT_SIZE * 8, NULL);
                else if (expr->expr.binary.op == SYMBOL_LE) value = intmax_to_integer(com != TV_GREATER ? 1 : 0, INT_SIZE * 8, NULL);
                else if (expr->expr.binary.op == SYMBOL_GE) value = intmax_to_integer(com != TV_LESS ? 1 : 0, INT_SIZE * 8, NULL);
                else if (expr->expr.binary.op == SYMBOL_EQ) value = intmax_to_integer(com == TV_EQUAL ? 1 : 0, INT_SIZE * 8, NULL);
                else value = intmax_to_integer(com != TV_EQUAL ? 1 : 0, INT_SIZE * 8, NULL);
            } else if (expr->expr.binary.op == SYMBOL_BITWISE_AND) value = integer_and(left, right);
            else if (expr->expr.binary.op == SYMBOL_XOR) value = integer_xor(left, right);
            else if (expr->expr.binary.op == SYMBOL_BITWISE_OR) value = integer_or(left, right);
            else if (expr->expr.binary.op == SYMBOL_LOGICAL_AND) value = intmax_to_integer(integer_is_zero(left) || integer_is_zero(right) ? 0 : 1, INT_SIZE * 8, NULL);
            else if (expr->expr.binary.op == SYMBOL_LOGICAL_OR) value = intmax_to_integer(integer_is_zero(left) && integer_is_zero(right) ? 0 : 1, INT_SIZE * 8, NULL);
            else return false;
            // TODO: overflow should be a warning and keep the wrapped value like gcc and clang
            if (status != TV_OK) return false;
            break;
        }
        case EXPR_CONDITIONAL: {
            Integer cond;
            if (!eval_integer(expr->expr.conditional.cond_expr, &cond)) return false;
            if (!eval_integer(integer_is_zero(cond) ? expr->expr.conditional.false_expr : expr->expr.conditional.true_expr, &value)) return false;
            break;
        }
        case EXPR_CAST:
            if (!is_integer_type(expr->type)) return false;
            if (!eval_integer(expr->expr.cast, &value)) return false;
            if (expr->type->type_kind == TYPE_BOOL)
                value = uintmax_to_integer(integer_is_zero(value) ? 0 : 1, BOOL_SIZE * 8, NULL);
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
        case EXPR_COMPOUND_LITERAL: return false;
        default: assert(false);
    }

    *out = value;
    return true;
}

bool eval_const_int(IR_Expression* expr, intmax_t* out) {
    assert(out != NULL);
    Integer value;
    if (!eval_integer(expr, &value)) return false;
    TVStatus status;
    *out = integer_to_intmax(value, &status);
    return status == TV_OK;
}

bool is_complete_type(IR_Type* type) {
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

bool is_integer_type(IR_Type* type) {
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

bool is_floating_type(IR_Type* type) {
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

IR_Type* create_pointer_type(Token* token, IR_Type* base) {
    IR_Type* type = create_struct(IR_Type);
    *type = (IR_Type){.token = token, .type.pointer_type = base, .type_kind = TYPE_POINTER, .size = POINTER_SIZE, .align = POINTER_ALIGN};
    return type;
}

IR_Type* remove_qualifier(IR_Type* type) {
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

bool is_compatible_type(IR_Type* a, IR_Type* b) {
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

IR_Expression* cast_to(Semantic* ctx, IR_Expression* expr, IR_Type* type) {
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

IR_Expression* value_convert(Semantic* ctx, IR_Expression* expr) {
    assert(expr != NULL);
    if (expr->type->type_kind == TYPE_ARRAY)
        return cast_to(ctx, expr, create_pointer_type(expr->token, expr->type->type.array.element_type));
    if (expr->type->type_kind == TYPE_FUNCTION)
        return cast_to(ctx, expr, create_pointer_type(expr->token, expr->type));
    expr->type = remove_qualifier(expr->type);
    expr->is_lvalue = false;
    return expr;
}

IR_Expression* convert_for_assignment(Semantic* ctx, IR_Expression* expr, IR_Type* target_type, Token* token) {
    assert(expr != NULL);
    assert(target_type != NULL);
    assert(token != NULL);

    expr = value_convert(ctx, expr);
    target_type = remove_qualifier(target_type);
    IR_Type *a = target_type, *b = expr->type;
    if (is_arithmetic_type(a) && is_arithmetic_type(b))
        ;
    else if (a->type_kind == TYPE_BOOL && b->type_kind == TYPE_POINTER)
        ;
    else if ((a->type_kind == TYPE_STRUCT || a->type_kind == TYPE_UNION) && is_compatible_type(a, b))
        return expr;
    else if (a->type_kind == TYPE_POINTER && is_null_pointer_constant(expr))
        ;
    else if (a->type_kind == TYPE_POINTER && b->type_kind == TYPE_POINTER) {
        IR_Type* a_base = a->type.pointer_type;
        IR_Type* b_base = b->type.pointer_type;
        if (a_base->type_kind != TYPE_VOID && b_base->type_kind != TYPE_VOID && !is_compatible_type(remove_qualifier(a_base), remove_qualifier(b_base)))
            semantic_warn(token, "Incompatible pointer types in assignment");
        else if ((b_base->is_const && !a_base->is_const) || (b_base->is_volatile && !a_base->is_volatile) || (b_base->is_restrict && !a_base->is_restrict))
            semantic_warn(token, "Assignment discards qualifiers from pointer target type");
    } else if ((a->type_kind == TYPE_POINTER && is_integer_type(b)) || (is_integer_type(a) && b->type_kind == TYPE_POINTER))
        semantic_warn(token, "Pointer/integer type mismatch in assignment");
    else {
        if (b->type_kind == TYPE_VOID)
            semantic_error(token, "Void value not ignored");
        else
            semantic_error(token, "Incompatible types in assignment");
        return NULL;
    }

    return cast_to(ctx, expr, target_type);
}

IR_Type* create_basic_type(Token* token, IR_TypeKind kind, uintmax_t size, uintmax_t align) {
    IR_Type* type = create_struct(IR_Type);
    *type = (IR_Type){.token = token, .type_kind = kind, .size = size, .align = align};
    return type;
}

IR_Type* add_qualifier(IR_Type* type, bool is_const, bool is_volatile, bool is_restrict) {
    if (!is_const && !is_volatile && !is_restrict)
        return type;
    IR_Type* result = create_struct(IR_Type);
    *result = *type;
    if (type->type_kind != TYPE_ARRAY) {
        result->is_const |= is_const;
        result->is_volatile |= is_volatile;
        result->is_restrict |= is_restrict;
    } else
        result->type.array.element_type = add_qualifier(type->type.array.element_type, is_const, is_volatile, is_restrict);
    return result;
}

bool is_null_pointer_constant(IR_Expression* expr) {
    if (is_integer_type(expr->type)) {
        Integer value;
        return eval_integer(expr, &value) && integer_is_zero(value);
    }
    if (expr->expr_type == EXPR_CAST && expr->type->type_kind == TYPE_POINTER) {
        IR_Type* base = expr->type->type.pointer_type;
        if (base->type_kind == TYPE_VOID && !base->is_const && !base->is_volatile && !base->is_restrict && !base->is_atomic)
            return is_null_pointer_constant(expr->expr.cast);
    }
    return false;
}

ListNode* find_member(list(IR_StructUnionDecl*) members, string name) {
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

IR_StructUnionDecl* find_duplicate_member(list(IR_StructUnionDecl*) outer, list(IR_StructUnionDecl*) inner) {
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

void convert_init_tree(InitNode* tree, bool has_base, list(IR_Initializer*) result) {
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

uintmax_t get_type_size(IR_Type* type) {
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

uintmax_t get_type_align(IR_Type* type) {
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

InitNode* create_init_tree(IR_Type* type) {
    InitNode* node = create_struct(InitNode);
    *node = (InitNode){.token = NULL, .type = type, .offset = 0, .expr = NULL, .member = NULL, .index = 0, .is_set = false, .head = NULL, .tail = NULL, .next = NULL};
    return node;
}
