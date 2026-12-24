#include "semantic_internal.h"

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

static void static_assert_report(Semantic* ctx, Token* token, StringLiteral str) {
    ctx->error_count++;
    fprintf(stderr, "[Static assertion failed] at %s:%zu:%zu: ", token->filename, token->line, token->column);
    print_string_literal(stderr, str);
    fputc('\n', stderr);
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
                else if (!eval_const_int(expr, &v))
                    semantic_error(struct_decl->constant_expr->token, "Bitfield size must be a constant integer expression");
                else if (v < 0)
                    semantic_error(struct_decl->constant_expr->token, "Bitfield size must be non-negative");
                else if (v > (out_type->type_kind == TYPE_BOOL ? 1 : (intmax_t)type_size(out_type) * 8))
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

IR_Type* analyze_type_name(Semantic* ctx, AST_TypeName* node) {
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
                    // TODO: support imaginary types
                    semantic_error(type->token, "Imaginary types are not supported");
                    has_error = true;
                    // if (type_bits & 2048) semantic_error(type->token, "Duplicate '_Imaginary' type specifier");
                    // else type_bits |= 2048;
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
    while (qualified->type_kind == TYPE_ARRAY)
        qualified = qualified->type.array.element_type;
    if (is_restrict && (qualified->type_kind != TYPE_POINTER || qualified->type.pointer_type->type_kind == TYPE_FUNCTION)) {
        semantic_error(other->token, "'restrict' requires a pointer to an object type");
        is_restrict = false;
    }
    other = add_qualifier(other, is_const, is_volatile, is_restrict);
    other->size = get_type_size(other);
    other->align = get_type_align(other);
    decl_spec_info->type = other;
    if (decl_spec_info->is_thread_local && decl_spec_info->storage != NULL && decl_spec_info->storage != KEYWORD_EXTERN && decl_spec_info->storage != KEYWORD_STATIC)
        semantic_error(other->token, "Thread-local storage class is only allowed with 'extern' or 'static'");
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
        // TODO: VLA is not supported
        if (!eval_const_int(expr, &length)) {
            semantic_error(length_expr->token, "Array size is not an integer constant expression");
            return NULL;
        }
        // TODO: support arr[0]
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

    // TODO: qualifiers and static inside [] are only allowed for parameters, and abstract declarator only allows a bare [*]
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
    // TODO: `int f()` without prototype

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

void analyze_initializer(Semantic* ctx, AST_Initializer* node, IR_Type** target_type, InitNode* tree) {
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
        semantic_error(node->expr->token, "This expression is not a constant expression");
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
        if (symbol->is_defined) {
            semantic_error(id, string_splice("Redefinition of '%s'", id->value));
            return NULL;
        }
        if (info->storage == KEYWORD_EXTERN && ctx->scope->kind != SCOPE_FILE)
            semantic_error(id, "Block-scope extern variable cannot have an initializer");
        InitNode* tree = create_init_tree(symbol->type);
        analyze_initializer(ctx, node->initializer, &symbol->type, tree);
        decl->decl.initializer = create_list(IR_Initializer*);
        convert_init_tree(tree, false, decl->decl.initializer);
        // TODO: initializers of static storage objects must be constant expressions
        symbol->is_defined = true;
        symbol->is_tentative = false;
    }
    return decl;
}

list(IR_Decl*) analyze_var_decl(Semantic* ctx, AST_VarDecl* node) {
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
    *tu = (IR_TU){
        .token = ast->token,
        .extern_decls = create_list(IR_ExternDecl*),
        .global_scope = create_scope(NULL, SCOPE_FILE),
        .static_vars = create_list(IR_Symbol*),
        .filename = ast->filename,
        .error_count = 0,
    };
    Semantic* ctx = create_struct(Semantic);
    *ctx = (Semantic){.tu = tu, .func = NULL, .scope = tu->global_scope, .error_count = 0};
    foreach (AST_ExternDecl*, extern_decl, ast->extern_decls)
        foreach (IR_ExternDecl*, decl, analyze_extern_decl(ctx, extern_decl))
            append(tu->extern_decls, decl);
    // TODO: warn about static functions that are used but never defined
    foreach (IR_ExternDecl*, decl, tu->extern_decls) {
        if (decl->is_func)
            continue;
        IR_Symbol* symbol = decl->decl.var_decl->symbol;
        if (!symbol->is_tentative || is_complete_type(symbol->type))
            continue;
        if (symbol->type->type_kind == TYPE_ARRAY) {
            semantic_warn(symbol->token, "Array is assumed to have one element");
            IR_Type* type = create_struct(IR_Type);
            *type = *symbol->type;
            type->type.array.length = 1;
            type->size = type_size(type->type.array.element_type);
            symbol->type = type;
        } else {
            semantic_error(symbol->token, "Variable has incomplete type");
            symbol->is_tentative = false;
        }
    }
    tu->error_count = ctx->error_count;
    return tu;
}
