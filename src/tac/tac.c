#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tac.h"

static int temp_count = 0;
static int label_count = 0;

static char temp_names[1000][20];

static char *new_temp()
{
    if (temp_count >= 1000)
        return "TEMP_ERROR";

    sprintf(temp_names[temp_count], "t%d", temp_count + 1);

    return temp_names[temp_count++];
}

static int new_label()
{
    return ++label_count;
}

/* Get child at a specific position */
static ASTNode *get_child(ASTNode *node, int index)
{
    if (node == NULL)
        return NULL;

    ASTNode *current = node->child;

    while (current != NULL && index > 0) {
        current = current->next;
        index--;
    }

    return current;
}


/* Generate TAC for expressions */
static const char *generate_expression(ASTNode *node)
{
    if (node == NULL)
        return "";

    switch (node->type) {

        case AST_IDENTIFIER:
        case AST_INTEGER:
        case AST_FLOAT:
        case AST_BOOLEAN:
        case AST_STRING:
            return node->value ? node->value : "";

        case AST_BINARY:
        {
            ASTNode *left = get_child(node, 0);
            ASTNode *right = get_child(node, 1);

            const char *left_value =
                generate_expression(left);

            const char *right_value =
                generate_expression(right);

            char *temp = new_temp();

            printf("%s = %s %s %s\n",
                   temp,
                   left_value,
                   node->value ? node->value : "?",
                   right_value);

            return temp;
        }

        case AST_UNARY:
        {
            ASTNode *operand = get_child(node, 0);

            const char *operand_value =
                generate_expression(operand);

            char *temp = new_temp();

            printf("%s = %s%s\n",
                   temp,
                   node->value ? node->value : "",
                   operand_value);

            return temp;
        }

        default:
            return "";
    }
}

/* Generate TAC for statements */
static void generate_statement(ASTNode *node);

/* Generate TAC for blocks and statement lists */
static void generate_statement_list(ASTNode *node)
{
    while (node != NULL) {
        generate_statement(node);
        node = node->next;
    }
}

/* Declaration */
static void generate_declaration(ASTNode *node)
{
    ASTNode *identifier = get_child(node, 0);
    ASTNode *expression = get_child(node, 1);

    if (identifier == NULL)
        return;

    if (expression != NULL) {
        const char *value =
            generate_expression(expression);

        printf("%s = %s\n",
               identifier->value,
               value);
    }
}

/* Assignment */
static void generate_assignment(ASTNode *node)
{
    ASTNode *identifier = get_child(node, 0);
    ASTNode *expression = get_child(node, 1);

    if (identifier == NULL || expression == NULL)
        return;

    const char *value =
        generate_expression(expression);

    printf("%s = %s\n",
           identifier->value,
           value);
}

/* Increment and decrement */
static void generate_increment_decrement(ASTNode *node)
{
    ASTNode *operand = get_child(node, 0);

    if (operand == NULL || operand->value == NULL)
        return;

    if (node->value != NULL &&
        strcmp(node->value, "++") == 0) {

        printf("%s = %s + 1\n",
               operand->value,
               operand->value);
    }
    else if (node->value != NULL &&
             strcmp(node->value, "--") == 0) {

        printf("%s = %s - 1\n",
               operand->value,
               operand->value);
    }
}

/* IF and IF-ELSE */
static void generate_if(ASTNode *node)
{
    ASTNode *condition = get_child(node, 0);
    ASTNode *then_branch = get_child(node, 1);
    ASTNode *else_branch = get_child(node, 2);

    if (condition == NULL)
        return;

    const char *condition_value =
        generate_expression(condition);

    int else_label = new_label();
    int end_label = new_label();

    printf("IF_FALSE %s GOTO L%d\n",
           condition_value,
           else_label);

    generate_statement(then_branch);

    if (node->value != NULL &&
        strcmp(node->value, "else") == 0) {

        printf("GOTO L%d\n", end_label);

        printf("L%d:\n", else_label);

        generate_statement(else_branch);

        printf("L%d:\n", end_label);
    }
    else {
        printf("L%d:\n", else_label);
    }
}

/* WHILE loop */
static void generate_while(ASTNode *node)
{
    ASTNode *condition = get_child(node, 0);
    ASTNode *body = get_child(node, 1);

    if (condition == NULL)
        return;

    int start_label = new_label();
    int end_label = new_label();

    printf("L%d:\n", start_label);

    const char *condition_value =
        generate_expression(condition);

    printf("IF_FALSE %s GOTO L%d\n",
           condition_value,
           end_label);

    generate_statement(body);

    printf("GOTO L%d\n", start_label);

    printf("L%d:\n", end_label);
}

/* FOR loop */
static void generate_for(ASTNode *node)
{
    ASTNode *init = get_child(node, 0);
    ASTNode *condition = get_child(node, 1);
    ASTNode *update = get_child(node, 2);
    ASTNode *body = get_child(node, 3);

    generate_statement(init);

    int start_label = new_label();
    int end_label = new_label();

    printf("L%d:\n", start_label);
    printf("IF_FALSE %s GOTO L%d\n",
           generate_expression(condition), end_label);

    generate_statement(body);
    generate_statement(update);

    printf("GOTO L%d\n", start_label);
    printf("L%d:\n", end_label);
}

/* Main statement generator */
static void generate_statement(ASTNode *node)
{
    if (node == NULL)
        return;

    switch (node->type) {

        case AST_PROGRAM:
        case AST_FUNCTION:
        case AST_BLOCK:
            generate_statement_list(node->child);
            break;

        case AST_DECLARATION:
            generate_declaration(node);
            break;

        case AST_ASSIGNMENT:
            generate_assignment(node);
            break;

        case AST_IF:
            generate_if(node);
            break;

        case AST_WHILE:
            generate_while(node);
            break;

        case AST_FOR:
            generate_for(node);
            break;

        case AST_PRINT:
        {
            ASTNode *expression = get_child(node, 0);

            const char *value =
                generate_expression(expression);

            printf("PRINT %s\n", value);
            break;
        }

        case AST_RETURN:
        {
            ASTNode *expression = get_child(node, 0);

            if (expression != NULL) {
                const char *value =
                    generate_expression(expression);

                printf("RETURN %s\n", value);
            }
            else {
                printf("RETURN\n");
            }

            break;
        }

        case AST_UNARY:
            if (node->value != NULL &&
                (strcmp(node->value, "++") == 0 ||
                 strcmp(node->value, "--") == 0)) {

                generate_increment_decrement(node);
            }
            else {
                generate_expression(node);
            }
            break;

        default:
            break;
    }
}

/* Public TAC generation function */
void generate_tac(ASTNode *root)
{
    temp_count = 0;
    label_count = 0;

    if (root == NULL) {
        printf("TAC Error: AST root is NULL.\n");
        return;
    }

    printf("\n========== THREE ADDRESS CODE ==========\n");

    generate_statement(root);

    printf("========== END OF THREE ADDRESS CODE ==========\n");
}