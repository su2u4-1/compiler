#include "semantic_internal.h"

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
    return NULL;  // placeholder
}

bool eval_const_int(IR_Expression* expr, intmax_t* out) {
    return false;  // placeholder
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

IR_Expression* convert_for_assignment(Semantic* ctx, IR_Expression* expr, IR_Type* target_type, Token* token) {
    return NULL;  // placeholder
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
