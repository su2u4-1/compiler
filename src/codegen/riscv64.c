#include "codegen.h"
#include "lib.h"

#define TARGET_RISCV64  // temp, for write this file

#ifdef TARGET_RISCV64
#include "riscv64_internal.h"

static bool has_error = false;
static size_t label_counter = 0;
static list(Instruction*) continue_stack = NULL;
static list(Instruction*) break_stack = NULL;
static Instruction* func_end_label = NULL;

static Instruction* generate_label(void) {
    Instruction* inst = create_struct(Instruction);
    *inst = (Instruction){
        .kind = INST_LABEL,
        .operand_count = 1,
        .operands[0].kind = OPERAND_LABEL,
        .operands[0].label = string_splice(".L%zu", label_counter++),
    };
    return inst;
}

static void handle_expression(list(Instruction*) instructions, IR_Expression* expr);
static void handle_initializer(list(Instruction*) instructions, list(IR_Initializer*) initializers, IR_Symbol* symbol);
static void handle_statement(list(Instruction*) instructions, IR_Statement* stmt);

static void get_address(list(Instruction*) instructions, IR_Expression* expr) {
    assert(instructions != NULL);
    assert(expr != NULL);

    switch ((int)expr->expr_type) {
        case EXPR_VAR:
            // I register = address of symbol
            return;
        case EXPR_MEMBER:
            get_address(instructions, expr->expr.member.obj);
            // I register += member->offset
            return;
        case EXPR_COMPOUND_LITERAL:
            handle_initializer(instructions, expr->expr.compound_literal.init_list, expr->expr.compound_literal.memory);
            // I register = address of memory
            return;
        case EXPR_PREFIX:
            if (expr->expr.prefix.op == SYMBOL_MUL) {
                handle_expression(instructions, expr->expr.prefix.expr);
                return;
            }
            break;
        default: break;
    }
    handle_expression(instructions, expr);
}

static void read_value(list(Instruction*) instructions, IR_Type* type) {
    assert(instructions != NULL);
    assert(type != NULL);

    if (type->type_kind == TYPE_STRUCT || type->type_kind == TYPE_UNION || type->type_kind == TYPE_ARRAY || type->type_kind == TYPE_FUNCTION) return;
    // TODO: bit-field
    // TODO: implement function
    // other: I/F register = value at the address
}

static void handle_initializer(list(Instruction*) instructions, list(IR_Initializer*) initializers, IR_Symbol* symbol) {
    assert(instructions != NULL);
    assert(initializers != NULL);
    assert(symbol != NULL);

    IR_TypeKind kind = symbol->type->type_kind;
    if (kind == TYPE_ARRAY || kind == TYPE_STRUCT || kind == TYPE_UNION) {
        // set symbol memory to 0
    }
    foreach (IR_Initializer*, init, initializers) {
        // address = start of stack - symbol->stack_offset + init->offset
        if (init->expr == NULL) {
            // clear init->size bytes at address to 0
            continue;
        }
        kind = init->expr->type->type_kind;
        handle_expression(instructions, init->expr);
        if (init->bitfield_size > 0) {
            // TODO: bit-field
        } else if (kind == TYPE_ARRAY) {
            // string: copy min(init->size, string length + 1) bytes from result to address
        } else if (kind == TYPE_STRUCT || kind == TYPE_UNION) {
            // copy init->size bytes from result to address
        } else {
            // address <- result
        }
    }
}
static uintmax_t get_element_type_size(IR_Type* pointer) {
    assert(pointer != NULL);
    assert(pointer->type_kind == TYPE_POINTER);

    if (pointer->type.pointer_type->type_kind == TYPE_VOID)
        return 1;
    return get_type_size(pointer->type.pointer_type);
}

static void handle_expression(list(Instruction*) instructions, IR_Expression* expr) {
    assert(instructions != NULL);
    assert(expr != NULL);

    switch (expr->expr_type) {
        case EXPR_VAR:
        case EXPR_MEMBER:
        case EXPR_COMPOUND_LITERAL:
            get_address(instructions, expr);
            read_value(instructions, expr->type);
            break;
        case EXPR_PREFIX:
            if (expr->expr.prefix.op == SYMBOL_MUL) {
                get_address(instructions, expr);
                read_value(instructions, expr->type);
            } else if (expr->expr.prefix.op == SYMBOL_BITWISE_AND) {
                get_address(instructions, expr->expr.prefix.expr);
            } else if (expr->expr.prefix.op == SYMBOL_INCREMENT || expr->expr.prefix.op == SYMBOL_DECREMENT) {
                get_address(instructions, expr->expr.prefix.expr);
                // address = result
                read_value(instructions, expr->expr.prefix.expr->type);
                uintmax_t size = 1;
                if (expr->expr.prefix.expr->type->type_kind == TYPE_POINTER)
                    size = get_element_type_size(expr->expr.prefix.expr->type);
                // result = result +/- size
                // address <- result
            } else {
                handle_expression(instructions, expr->expr.prefix.expr);
                // result = op result
                // op: - ~ !
            }
            break;
        case EXPR_STRING:
            expr->expr.string_literal;
            // set string literal to constant
            // set I register = string pointer
            break;
        case EXPR_CONSTANT_INT:
            expr->expr.int_value;
            // set I register = literal
            break;
        case EXPR_CONSTANT_FLOAT:
            expr->expr.float_value;
            // set F register = literal
            break;
        case EXPR_POSTFIX:
            get_address(instructions, expr->expr.postfix.expr);
            // address = result
            read_value(instructions, expr->expr.postfix.expr->type);
            uintmax_t size = 1;
            if (expr->expr.postfix.expr->type->type_kind == TYPE_POINTER)
                size = get_element_type_size(expr->expr.postfix.expr->type);
            // address <- result +/- size
            break;
        case EXPR_BINARY:
            handle_expression(instructions, expr->expr.binary.left);
            if (expr->expr.binary.op == SYMBOL_LOGICAL_OR || expr->expr.binary.op == SYMBOL_LOGICAL_AND) {
                // result = bool(result)
                Instruction* L_end = generate_label();
                if (expr->expr.binary.op == SYMBOL_LOGICAL_OR) {
                    // if cond: jump L_end
                } else {
                    // if !cond: jump L_end
                }
                handle_expression(instructions, expr->expr.binary.right);
                // result = bool(result)
                append(instructions, L_end);
            } else {
                // push result (value)
                handle_expression(instructions, expr->expr.binary.right);
                // pop to value
                bool l_is_pointer = expr->expr.binary.left->type->type_kind == TYPE_POINTER;
                bool r_is_pointer = expr->expr.binary.right->type->type_kind == TYPE_POINTER;
                if ((expr->expr.binary.op == SYMBOL_ADD || expr->expr.binary.op == SYMBOL_SUB) && (l_is_pointer || r_is_pointer)) {
                    if (l_is_pointer && !r_is_pointer) {
                        uintmax_t size = get_element_type_size(expr->expr.binary.left->type);
                        // result = result * size
                    } else if (!l_is_pointer && r_is_pointer) {
                        uintmax_t size = get_element_type_size(expr->expr.binary.right->type);
                        // value = value * size
                    }
                    // result = value +/- result
                    if (l_is_pointer && r_is_pointer) {
                        assert(expr->expr.binary.op == SYMBOL_SUB);
                        uintmax_t size = get_element_type_size(expr->expr.binary.left->type);
                        // result = result / size
                    }
                } else {
                    // result = value op result
                    // op: + - * / % << >> < > <= >= == != & ^ |
                }
            }
            break;
        case EXPR_ASSIGN:
            handle_expression(instructions, expr->expr.assign.right);
            // push result (value)
            get_address(instructions, expr->expr.assign.left);
            if (expr->expr.assign.op != SYMBOL_ASSIGN) {
                // push result (address)
                read_value(instructions, expr->expr.assign.left->type);
                // pop to address
                // pop to value
                if ((expr->expr.assign.op == SYMBOL_ADD_ASSIGN || expr->expr.assign.op == SYMBOL_SUB_ASSIGN) && expr->expr.assign.left->type->type_kind == TYPE_POINTER) {
                    uintmax_t size = get_element_type_size(expr->expr.assign.left->type);
                    // value = value * size
                } else if (expr->expr.assign.op != SYMBOL_L_SHIFT_ASSIGN && expr->expr.assign.op != SYMBOL_R_SHIFT_ASSIGN) {
                    // result cast to right-side type
                }
                // result = result op value
                // op: += -= *= /= %= <<= >>= &= ^= |=
            } else {
                // address = result
                // pop to value
                // result = value
            }
            // result cast to left-side type
            // address <- result
            break;
        case EXPR_CONDITIONAL:  // ? :
            handle_expression(instructions, expr->expr.conditional.cond_expr);
            Instruction* L_then = generate_label();
            Instruction* L_end = generate_label();
            // if cond: jump L_then
            handle_expression(instructions, expr->expr.conditional.false_expr);
            // jump L_end
            append(instructions, L_then);
            handle_expression(instructions, expr->expr.conditional.true_expr);
            append(instructions, L_end);
            break;
        case EXPR_COMMA:
            foreach (IR_Expression*, e, expr->expr.comma_exprs)
                handle_expression(instructions, e);
            break;
        case EXPR_CAST:
            handle_expression(instructions, expr->expr.cast);
            // result = convert result from expr->expr.cast->type to expr->type
            break;
        case EXPR_CALL:
            foreach (IR_Expression*, arg, expr->expr.call.args) {
                handle_expression(instructions, arg);
                // push result
            }
            handle_expression(instructions, expr->expr.call.callee);
            // move result to callee
            // set argument register
            // call callee
            break;
        default: assert(false);
    }
}

static void handle_while(list(Instruction*) instructions, IR_Expression* cond, IR_Statement* body, bool is_do_while) {
    assert(instructions != NULL);
    assert(cond != NULL);
    assert(body != NULL);

    Instruction* L_start = generate_label();
    Instruction* L_end = generate_label();
    append(break_stack, L_end);
    append(instructions, L_start);
    if (is_do_while) {
        Instruction* L_continue = generate_label();
        append(continue_stack, L_continue);
        handle_statement(instructions, body);
        append(instructions, L_continue);
        handle_expression(instructions, cond);
        // if cond: jump L_start
    } else {
        append(continue_stack, L_start);
        handle_expression(instructions, cond);
        // if !cond: jump L_end
        handle_statement(instructions, body);
        // jump L_start
    }
    append(instructions, L_end);
    pop_back(continue_stack, Instruction*);
    pop_back(break_stack, Instruction*);
}

static void handle_for(list(Instruction*) instructions, IR_Expression* cond, IR_Expression* incr, IR_Statement* body) {
    assert(instructions != NULL);
    assert(body != NULL);

    Instruction* L_start = generate_label();
    Instruction* L_end = generate_label();
    Instruction* L_continue = generate_label();
    append(continue_stack, L_continue);
    append(break_stack, L_end);
    append(instructions, L_start);
    if (cond != NULL) {
        handle_expression(instructions, cond);
        // if !cond: jump L_end
    }
    handle_statement(instructions, body);
    append(instructions, L_continue);
    if (incr != NULL)
        handle_expression(instructions, incr);
    // jump L_start
    append(instructions, L_end);
    pop_back(continue_stack, Instruction*);
    pop_back(break_stack, Instruction*);
}

static void handle_if(list(Instruction*) instructions, IR_Expression* cond, IR_Statement* then, IR_Statement* else_) {
    assert(instructions != NULL);
    assert(cond != NULL);
    assert(then != NULL);

    Instruction* L_then = generate_label();
    Instruction* L_end = generate_label();
    handle_expression(instructions, cond);
    // if cond: jump L_then
    if (else_ != NULL)
        handle_statement(instructions, else_);
    // jump L_end
    append(instructions, L_then);
    handle_statement(instructions, then);
    append(instructions, L_end);
}

static void handle_switch(list(Instruction*) instructions, IR_Expression* cond, IR_Statement* body, list(IR_Statement*) cases, IR_Statement* default_) {
    assert(instructions != NULL);
    assert(cond != NULL);
    assert(body != NULL);

    Instruction* L_end = generate_label();
    append(break_stack, L_end);
    handle_expression(instructions, cond);
    foreach (IR_Statement*, case_, cases) {
        assert(case_->stmt_type == IR_STMT_CASE_LABEL);
        case_->label = generate_label();
        case_->stmt.case_label.value;
        // if value == cond: jump label
    }
    if (default_ != NULL) {
        default_->label = generate_label();
        // jump default_label
    } else {
        // jump L_end
    }
    handle_statement(instructions, body);
    append(instructions, L_end);
    pop_back(break_stack, Instruction*);
}

static void handle_statement(list(Instruction*) instructions, IR_Statement* stmt) {
    assert(instructions != NULL);
    assert(stmt != NULL);

    switch (stmt->stmt_type) {
        case IR_STMT_COMPOUND:
            foreach (IR_Statement*, inner_stmt, stmt->stmt.compound_stmt->statements)
                handle_statement(instructions, inner_stmt);
            break;
        case IR_STMT_EXPRESSION:
            if (stmt->stmt.expr != NULL)
                handle_expression(instructions, stmt->stmt.expr);
            break;
        case IR_STMT_ID_LABEL:
            if (stmt->stmt.id_label.symbol->label == NULL)
                stmt->stmt.id_label.symbol->label = generate_label();
            append(instructions, stmt->stmt.id_label.symbol->label);
            handle_statement(instructions, stmt->stmt.id_label.stmt);
            break;
        case IR_STMT_CASE_LABEL:
            assert(stmt->label != NULL);
            append(instructions, stmt->label);
            handle_statement(instructions, stmt->stmt.case_label.stmt);
            break;
        case IR_STMT_DEFAULT_LABEL:
            assert(stmt->label != NULL);
            append(instructions, stmt->label);
            handle_statement(instructions, stmt->stmt.default_label);
            break;
        case IR_STMT_IF:
            handle_if(instructions, stmt->stmt.if_stmt.cond_expr, stmt->stmt.if_stmt.then_stmt, stmt->stmt.if_stmt.else_stmt);
            break;
        case IR_STMT_SWITCH:
            handle_switch(instructions, stmt->stmt.switch_stmt.cond_expr, stmt->stmt.switch_stmt.body, stmt->stmt.switch_stmt.cases, stmt->stmt.switch_stmt.default_stmt);
            break;
        case IR_STMT_WHILE:
            handle_while(instructions, stmt->stmt.while_stmt.cond_expr, stmt->stmt.while_stmt.body, false);
            break;
        case IR_STMT_DO_WHILE:
            handle_while(instructions, stmt->stmt.while_stmt.cond_expr, stmt->stmt.while_stmt.body, true);
            break;
        case IR_STMT_FOR: {
            if (stmt->stmt.for_stmt.init_decls != NULL) {
                foreach (IR_Decl*, decl, stmt->stmt.for_stmt.init_decls) {
                    assert(!decl->is_func_proto);
                    if (!decl->symbol->is_static_storage && decl->decl.initializer != NULL)
                        handle_initializer(instructions, decl->decl.initializer, decl->symbol);
                }
            } else if (stmt->stmt.for_stmt.init_expr != NULL)
                handle_expression(instructions, stmt->stmt.for_stmt.init_expr);
            handle_for(instructions, stmt->stmt.for_stmt.cond_expr, stmt->stmt.for_stmt.incr_expr, stmt->stmt.for_stmt.body);
            break;
        }
        case IR_STMT_GOTO:
            if (stmt->stmt.goto_label->label == NULL)
                stmt->stmt.goto_label->label = generate_label();
            // jump label
            break;
        case IR_STMT_CONTINUE:
            assert(!list_empty(continue_stack));
            Instruction* L_start = peek_back(continue_stack, Instruction*);
            // jump L_start
            break;
        case IR_STMT_BREAK:
            assert(!list_empty(break_stack));
            Instruction* L_end = peek_back(break_stack, Instruction*);
            // jump L_end
            break;
        case IR_STMT_RETURN:
            if (stmt->stmt.return_expr != NULL)
                handle_expression(instructions, stmt->stmt.return_expr);
            assert(func_end_label != NULL);
            // jump L_end
            return;
        case IR_STMT_DECL:
            if (stmt->stmt.decl->is_func_proto) break;
            if (!stmt->stmt.decl->symbol->is_static_storage && stmt->stmt.decl->decl.initializer != NULL)
                handle_initializer(instructions, stmt->stmt.decl->decl.initializer, stmt->stmt.decl->symbol);
            break;
        default: assert(false);
    }
}

static void handle_function(list(Instruction*) instructions, IR_FuncDef* func_def) {
    assert(instructions != NULL);
    assert(func_def != NULL);
    assert(func_end_label == NULL);

    Instruction* L_start = create_struct(Instruction);
    *L_start = (Instruction){.kind = INST_LABEL, .operand_count = 1, .operands[0].kind = OPERAND_LABEL, .operands[0].label = func_def->proto->name};
    append(instructions, L_start);
    func_end_label = generate_label();

    size_t offset = 16;
    foreach (IR_Param*, param, func_def->proto->params) {
        if (param->symbol == NULL) continue;
        uintmax_t align = param->symbol->align > 0 ? param->symbol->align : get_type_align(param->type);
        offset += get_type_size(param->type);
        offset = align_up(offset, align);
        param->symbol->stack_offset = offset;
    }
    foreach (IR_Symbol*, symbol, func_def->locals) {
        uintmax_t align = symbol->align > 0 ? symbol->align : get_type_align(symbol->type);
        offset += get_type_size(symbol->type);
        offset = align_up(offset, align);
        symbol->stack_offset = offset;
    }
    offset = align_up(offset, 16);
    // set memory
    // save return address
    // save caller start of stack
    // set callee start of stack
    foreach (IR_Param*, param, func_def->proto->params) {
        if (param->symbol == NULL) continue;
        // copy parameter from register to memory
    }
    foreach (IR_Statement*, stmt, func_def->body->statements) {
        handle_statement(instructions, stmt);
    }

    if (strncmp(func_def->proto->name, "main", 5) == 0) {
        // result = 0;
    }
    append(instructions, func_end_label);
    if (func_def->proto->return_type->type_kind == TYPE_STRUCT || func_def->proto->return_type->type_kind == TYPE_UNION) {
        // TODO: copy result for return
    }
    // get return address
    // restore caller start of stack
    // free local memory
    // jump return address

    func_end_label = NULL;
}

bool generate_code(string filename, IR_TU* tu) {
    assert(tu != NULL);
    assert(filename != NULL);

    has_error = false;
    continue_stack = create_list(Instruction*);
    break_stack = create_list(Instruction*);
    list(Instruction*) instructions = create_list(Instruction*);
    foreach (IR_ExternDecl*, decl, tu->extern_decls) {
        if (decl->is_func && decl->is_func_def) {
            handle_function(instructions, decl->decl.func_def);
        }
    }

    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "[Error] at <codegen/riscv64.c> Failed to open file: %s\n", filename);
        return false;
    }

    // TODO: write the assembly code to the file

    fclose(file);
    return !has_error;
}

#endif  // TARGET_RISCV64
