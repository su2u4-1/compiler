#include "codegen.h"
#include "lib.h"

#define TARGET_RISCV64  // temp, for write this file

#ifdef TARGET_RISCV64
#include "riscv64_internal.h"

static bool has_error = false;
static size_t label_counter = 0;
static list(Instruction*) continue_stack = NULL;
static list(Instruction*) break_stack = NULL;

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

static void handle_expression(list(Instruction*) instructions, IR_Expression* expr) {
    assert(expr != NULL);

    switch (expr->expr_type) {
        case EXPR_VAR:  // var
            expr->expr.symbol;
            break;
        case EXPR_STRING:  // string
            expr->expr.string_literal;
            break;
        case EXPR_CONSTANT_INT:  // constant int
            expr->expr.int_value;
            break;
        case EXPR_CONSTANT_FLOAT:  // constant float
            expr->expr.float_value;
            break;
        case EXPR_POSTFIX:  // postfix ++ --
            expr->expr.postfix;
            break;
        case EXPR_PREFIX:  // & * - ~ ! prefix ++ --
            expr->expr.prefix;
            break;
        case EXPR_BINARY:  // + - * / % << >> < > <= >= == != & ^ | && ||
            expr->expr.binary;
            break;
        case EXPR_ASSIGN:  // = += -= *= /= %= <<= >>= &= ^= |=
            expr->expr.assign;
            break;
        case EXPR_CONDITIONAL:  // ? :
            expr->expr.conditional;
            break;
        case EXPR_COMMA:  // ,
            expr->expr.comma_exprs;
            break;
        case EXPR_CAST:  // (type)
            expr->expr.cast;
            break;
        case EXPR_CALL:  // callee(args)
            expr->expr.call;
            break;
        case EXPR_MEMBER:  // obj.member
            expr->expr.member;
            break;
        case EXPR_COMPOUND_LITERAL:  // (type) { init_list }
            expr->expr.compound_literal;
            break;
        default: assert(false);
    }
}

static void handle_statement(list(Instruction*) instructions, IR_Statement* stmt);

static void handle_while(list(Instruction*) instructions, IR_Expression* cond, IR_Statement* body, bool is_do_while) {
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
                    // declare variable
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
            // return expr;
            return;
        case IR_STMT_DECL:
            if (stmt->stmt.decl->is_func_proto) break;
            // declare variable
            break;
        default: assert(false);
    }
}

static void handle_function(list(Instruction*) instructions, IR_FuncDef* func_def) {
    assert(func_def != NULL);

    foreach (IR_Statement*, stmt, func_def->body->statements) {
        handle_statement(instructions, stmt);
    }

    // TODO: add function context setup and teardown instructions (prologue and epilogue)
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
