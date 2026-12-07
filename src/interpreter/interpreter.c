#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../ast/ast.h"
#include "interpreter.h"

#define MAX_VARIABLES 1000
#define MAX_LOOP_ITERATIONS 100000

typedef struct {
    char name[100];
    double value;
    int used;
} Variable;

static Variable variables[MAX_VARIABLES];

/* Find variable */
static int find_variable(const char *name)
{
    int i;

    for (i = 0; i < MAX_VARIABLES; i++) {
        if (variables[i].used &&
            strcmp(variables[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

/* Set variable */
static void set_variable(const char *name, double value)
{
    int index = find_variable(name);
    int i;

    if (index == -1) {
        for (i = 0; i < MAX_VARIABLES; i++) {
            if (!variables[i].used) {
                index = i;
                variables[i].used = 1;

                strncpy(variables[i].name, name,
                        sizeof(variables[i].name) - 1);

                variables[i].name[
                    sizeof(variables[i].name) - 1
                ] = '\0';

                break;
            }
        }
    }

    if (index != -1) {
        variables[index].value = value;
    } else {
        printf("Runtime Error: Variable table is full.\n");
    }
}

/* Get variable */
static double get_variable(const char *name)
{
    int index = find_variable(name);

    if (index == -1) {
        printf("Runtime Error: Undefined variable '%s'\n", name);
        return 0;
    }

    return variables[index].value;
}

/* Get child node */
static ASTNode *get_child(ASTNode *node, int position)
{
    ASTNode *child;

    if (node == NULL)
        return NULL;

    child = node->child;

    while (child != NULL && position > 0) {
        child = child->next;
        position--;
    }

    return child;
}

/* Function declarations */
static double evaluate(ASTNode *node);
static void execute_statement(ASTNode *node);
static void execute_block(ASTNode *node);

/* Evaluate expression */
static double evaluate(ASTNode *node)
{
    double left, right;
    ASTNode *operand;

    if (node == NULL)
        return 0;

    switch (node->type) {

        case AST_INTEGER:
        case AST_FLOAT:
            return atof(node->value);

        case AST_BOOLEAN:
            return strcmp(node->value, "true") == 0 ? 1 : 0;

        case AST_IDENTIFIER:
            return get_variable(node->value);

        case AST_UNARY:

            operand = get_child(node, 0);

            if (strcmp(node->value, "-") == 0)
                return -evaluate(operand);

            if (strcmp(node->value, "!") == 0)
                return !evaluate(operand);

            if (strcmp(node->value, "++") == 0 ||
                strcmp(node->value, "--") == 0) {

                if (operand == NULL ||
                    operand->type != AST_IDENTIFIER) {
                    printf("Runtime Error: Invalid increment/decrement.\n");
                    return 0;
                }

                left = get_variable(operand->value);

                if (strcmp(node->value, "++") == 0)
                    left++;
                else
                    left--;

                set_variable(operand->value, left);

                return left;
            }

            return 0;

        case AST_BINARY:

            left = evaluate(get_child(node, 0));
            right = evaluate(get_child(node, 1));

            if (strcmp(node->value, "+") == 0)
                return left + right;

            if (strcmp(node->value, "-") == 0)
                return left - right;

            if (strcmp(node->value, "*") == 0)
                return left * right;

            if (strcmp(node->value, "/") == 0) {
                if (right == 0) {
                    printf("Runtime Error: Division by zero.\n");
                    return 0;
                }

                return left / right;
            }

            if (strcmp(node->value, "%") == 0) {
                if (right == 0) {
                    printf("Runtime Error: Modulo by zero.\n");
                    return 0;
                }

                return (int)left % (int)right;
            }

            if (strcmp(node->value, ">") == 0)
                return left > right;

            if (strcmp(node->value, "<") == 0)
                return left < right;

            if (strcmp(node->value, ">=") == 0)
                return left >= right;

            if (strcmp(node->value, "<=") == 0)
                return left <= right;

            if (strcmp(node->value, "==") == 0)
                return left == right;

            if (strcmp(node->value, "!=") == 0)
                return left != right;

            if (strcmp(node->value, "&&") == 0)
                return left && right;

            if (strcmp(node->value, "||") == 0)
                return left || right;

            return 0;

        default:
            return 0;
    }
}

/* Execute statement list */
static void execute_block(ASTNode *node)
{
    ASTNode *current = node;

    while (current != NULL) {
        execute_statement(current);
        current = current->next;
    }
}

/* Execute statement */
static void execute_statement(ASTNode *node)
{
    ASTNode *id;
    ASTNode *value;
    ASTNode *condition;
    ASTNode *then_block;
    ASTNode *else_block;
    ASTNode *body;
    ASTNode *init;
    ASTNode *update;

    int safety;

    if (node == NULL)
        return;

    switch (node->type) {

        case AST_PROGRAM:
        case AST_BLOCK:

            execute_block(node->child);
            break;

        case AST_DECLARATION:

            id = get_child(node, 0);
            value = get_child(node, 1);

            if (id != NULL) {
                if (value != NULL)
                    set_variable(id->value, evaluate(value));
                else
                    set_variable(id->value, 0);
            }

            break;

        case AST_ASSIGNMENT:

            id = get_child(node, 0);
            value = get_child(node, 1);

            if (id != NULL && value != NULL)
                set_variable(id->value, evaluate(value));

            break;

        case AST_UNARY:

            evaluate(node);
            break;

        case AST_PRINT:

            value = get_child(node, 0);

            if (value != NULL) {
                if (value->type == AST_STRING) {
                    printf("%s\n", value->value);
                } else {
                    double result = evaluate(value);

                    if (result == (long long)result)
                        printf("%lld\n", (long long)result);
                    else
                        printf("%g\n", result);
                }
            }

            break;

        case AST_IF:

            condition = get_child(node, 0);
            then_block = get_child(node, 1);
            else_block = get_child(node, 2);

            if (evaluate(condition))
                execute_statement(then_block);
            else if (else_block != NULL)
                execute_statement(else_block);

            break;

        case AST_WHILE:

            condition = get_child(node, 0);
            body = get_child(node, 1);

            safety = 0;

            while (evaluate(condition)) {
                execute_statement(body);

                if (++safety > MAX_LOOP_ITERATIONS) {
                    printf("Runtime Error: Loop limit exceeded.\n");
                    break;
                }
            }

            break;

        case AST_FOR:

            init = get_child(node, 0);
            condition = get_child(node, 1);
            update = get_child(node, 2);
            body = get_child(node, 3);

            if (init != NULL &&
                strcmp(init->value ? init->value : "",
                       "__EMPTY_FOR_INIT__") != 0) {
                execute_statement(init);
            }

            safety = 0;

            while (condition == NULL || evaluate(condition)) {

                execute_statement(body);

                if (update != NULL &&
                    strcmp(update->value ? update->value : "",
                           "__EMPTY_FOR_UPDATE__") != 0) {
                    execute_statement(update);
                }

                if (++safety > MAX_LOOP_ITERATIONS) {
                    printf("Runtime Error: Loop limit exceeded.\n");
                    break;
                }
            }

            break;

        case AST_RETURN:

            break;

        default:

            break;
    }
}

/* Main interpreter function */
void execute_program(ASTNode *root)
{
    memset(variables, 0, sizeof(variables));

    printf("\n========== PROGRAM OUTPUT ==========\n");

    if (root != NULL)
        execute_statement(root);

    printf("====================================\n");
}