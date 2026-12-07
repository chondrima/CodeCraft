#include <stdio.h>
#include <string.h>
#include "semantic.h"

static int semantic_error_count = 0;

void semantic_init(SymbolTable *table)
{
    symbol_table_init(table);
}

static void report_error_at(int line, const char *message)
{
    if (line > 0)
        printf("Semantic Error at line %d: %s\n", line, message);
    else
        printf("Semantic Error: %s\n", message);

    semantic_error_count++;
}

int semantic_check_declaration(
    SymbolTable *table,
    const char *name,
    int line)
{
    Symbol *symbol = symbol_table_lookup(table, name);

    if (symbol == NULL)
    {
        if (line > 0)
            printf("Semantic Error at line %d: Variable '%s' is not declared.\n",
                   line, name);
        else
            printf("Semantic Error: Variable '%s' is not declared.\n", name);

        semantic_error_count++;
        return 0;
    }

    return 1;
}

int semantic_declare_variable(
    SymbolTable *table,
    const char *name,
    const char *type,
    int line)
{
    if (symbol_table_insert(table, name, type, line))
        return 1;

    if (line > 0)
        printf("Semantic Error at line %d: Variable '%s' is already declared in this scope.\n",
               line, name);
    else
        printf("Semantic Error: Variable '%s' is already declared in this scope.\n",
               name);

    semantic_error_count++;
    return 0;
}

int semantic_check_assignment(
    SymbolTable *table,
    const char *name,
    const char *value_type,
    int line)
{
    Symbol *symbol = symbol_table_lookup(table, name);

    if (symbol == NULL)
    {
        semantic_check_declaration(table, name, line);
        return 0;
    }

    if (strcmp(symbol->type, value_type) != 0)
    {
        if (line > 0)
            printf("Semantic Error at line %d: Cannot assign '%s' to '%s' of type '%s'.\n",
                   line, value_type, name, symbol->type);
        else
            printf("Semantic Error: Cannot assign '%s' to '%s' of type '%s'.\n",
                   value_type, name, symbol->type);

        semantic_error_count++;
        return 0;
    }

    return 1;
}

static int is_numeric(const char *type)
{
    return type != NULL &&
           (strcmp(type, "int") == 0 ||
            strcmp(type, "float") == 0);
}

static const char *get_expression_type(
    ASTNode *node,
    SymbolTable *table)
{
    if (node == NULL)
        return NULL;

    switch (node->type)
    {
        case AST_INTEGER:
            return "int";

        case AST_FLOAT:
            return "float";

        case AST_BOOLEAN:
            return "bool";

        case AST_STRING:
            return "string";

        case AST_IDENTIFIER:
        {
            Symbol *symbol =
                symbol_table_lookup(table, node->value);

            if (symbol == NULL)
            {
                semantic_check_declaration(
                    table, node->value, node->line);
                return NULL;
            }

            return symbol->type;
        }

        case AST_BINARY:
        {
            if (node->child == NULL ||
                node->child->next == NULL)
                return NULL;

            const char *left =
                get_expression_type(node->child, table);

            const char *right =
                get_expression_type(node->child->next, table);

            if (left == NULL || right == NULL)
                return NULL;

            if (strcmp(node->value, "+") == 0 ||
                strcmp(node->value, "-") == 0 ||
                strcmp(node->value, "*") == 0 ||
                strcmp(node->value, "/") == 0 ||
                strcmp(node->value, "%") == 0)
            {
                if (!is_numeric(left) || !is_numeric(right))
                {
                    report_error_at(
                        node->line,
                        "Arithmetic operators require numeric operands.");
                    return NULL;
                }

                if (strcmp(node->value, "%") == 0 &&
                    (strcmp(left, "int") != 0 ||
                     strcmp(right, "int") != 0))
                {
                    report_error_at(
                        node->line,
                        "Modulo operator requires integer operands.");
                    return NULL;
                }

                return (strcmp(left, "float") == 0 ||
                        strcmp(right, "float") == 0)
                           ? "float" : "int";
            }

            if (strcmp(node->value, ">") == 0 ||
                strcmp(node->value, "<") == 0 ||
                strcmp(node->value, ">=") == 0 ||
                strcmp(node->value, "<=") == 0 ||
                strcmp(node->value, "==") == 0 ||
                strcmp(node->value, "!=") == 0)
            {
                if ((is_numeric(left) && is_numeric(right)) ||
                    strcmp(left, right) == 0)
                    return "bool";

                report_error_at(
                    node->line,
                    "Incompatible types in comparison.");
                return NULL;
            }

            if (strcmp(node->value, "&&") == 0 ||
                strcmp(node->value, "||") == 0)
            {
                if (strcmp(left, "bool") == 0 &&
                    strcmp(right, "bool") == 0)
                    return "bool";

                report_error_at(
                    node->line,
                    "Logical operators require boolean operands.");
                return NULL;
            }

            return NULL;
        }

        case AST_UNARY:
        {
            const char *operand =
                get_expression_type(node->child, table);

            if (operand == NULL)
                return NULL;

            if (strcmp(node->value, "!") == 0)
            {
                if (strcmp(operand, "bool") == 0)
                    return "bool";

                report_error_at(
                    node->line,
                    "Logical NOT requires a boolean operand.");
                return NULL;
            }

            if (is_numeric(operand))
                return operand;

            report_error_at(
                node->line,
                "Unary numeric operator requires a numeric operand.");
            return NULL;
        }

        default:
            return NULL;
    }
}

static void analyze_node(
    ASTNode *node,
    SymbolTable *table,
    int create_scope);

static void analyze_list(
    ASTNode *node,
    SymbolTable *table)
{
    while (node != NULL)
    {
        analyze_node(node, table, 0);
        node = node->next;
    }
}

static void analyze_node(
    ASTNode *node,
    SymbolTable *table,
    int create_scope)
{
    if (node == NULL)
        return;

    switch (node->type)
    {
        case AST_PROGRAM:
        case AST_FUNCTION:
            analyze_list(node->child, table);
            break;

        case AST_BLOCK:
        {
            if (create_scope)
                symbol_table_enter_scope(table);

            analyze_list(node->child, table);

            if (create_scope)
                symbol_table_exit_scope(table);

            break;
        }

        case AST_DECLARATION:
        {
            ASTNode *identifier = node->child;

            if (identifier == NULL ||
                identifier->type != AST_IDENTIFIER)
                break;

            if (semantic_declare_variable(
                    table,
                    identifier->value,
                    node->value,
                    node->line))
            {
                ASTNode *initializer = identifier->next;

                if (initializer != NULL)
                {
                    const char *value_type =
                        get_expression_type(initializer, table);

                    if (value_type != NULL)
                    {
                        semantic_check_assignment(
                            table,
                            identifier->value,
                            value_type,
                            node->line);
                    }
                }
            }

            break;
        }

        case AST_ASSIGNMENT:
        {
            ASTNode *identifier = node->child;

            if (identifier == NULL)
                break;

            ASTNode *expression = identifier->next;

            Symbol *symbol =
                symbol_table_lookup(table, identifier->value);

            if (symbol == NULL)
            {
                semantic_check_declaration(
                    table,
                    identifier->value,
                    node->line);
                break;
            }

            const char *value_type =
                get_expression_type(expression, table);

            if (value_type != NULL)
            {
                semantic_check_assignment(
                    table,
                    identifier->value,
                    value_type,
                    node->line);
            }

            break;
        }

        case AST_UNARY:
        {
            ASTNode *identifier = node->child;

            if (identifier != NULL &&
                identifier->type == AST_IDENTIFIER)
            {
                Symbol *symbol =
                    symbol_table_lookup(table, identifier->value);

                if (symbol == NULL)
                {
                    semantic_check_declaration(
                        table,
                        identifier->value,
                        node->line);
                }
                else if (!is_numeric(symbol->type))
                {
                    report_error_at(
                        node->line,
                        "Increment and decrement require numeric variables.");
                }
            }

            break;
        }

        case AST_IF:
        case AST_WHILE:
        {
            ASTNode *condition = node->child;

            if (condition == NULL)
                break;

            const char *condition_type =
                get_expression_type(condition, table);

            if (condition_type != NULL &&
                strcmp(condition_type, "bool") != 0)
            {
                report_error_at(
                    condition->line,
                    "Condition must have boolean type.");
            }

            ASTNode *branch = condition->next;

            if (branch != NULL)
                analyze_node(branch, table,
                             branch->type == AST_BLOCK);

            if (node->type == AST_IF &&
                branch != NULL &&
                branch->next != NULL)
            {
                analyze_node(branch->next, table,
                             branch->next->type == AST_BLOCK);
            }

            break;
        }

              case AST_FOR:
        {
            ASTNode *init = node->child;
            ASTNode *condition = init->next;
            ASTNode *update = condition->next;
            ASTNode *body = update->next;

            symbol_table_enter_scope(table);

            analyze_node(init, table, 0);

            const char *condition_type =
                get_expression_type(condition, table);
            if (condition_type != NULL &&
                strcmp(condition_type, "bool") != 0)
            {
                report_error_at(condition->line,
                                "Condition must have boolean type.");
            }

            analyze_node(update, table, 0);
            analyze_node(body, table, body->type == AST_BLOCK);

            symbol_table_exit_scope(table);
            break;
        }

        case AST_PRINT:
        case AST_RETURN:
            get_expression_type(node->child, table);
            break;

        default:
            break;
    }
}  

int semantic_analyze(ASTNode *root)
{
    if (root == NULL)
        return 0;

    semantic_error_count = 0;

    SymbolTable table;
    semantic_init(&table);

    printf("\n========== SEMANTIC ANALYSIS ==========\n");

    analyze_node(root, &table, 0);

    printf("\nFinal Symbol Table:\n");
    symbol_table_print(&table);

    printf("\nSemantic Errors: %d\n", semantic_error_count);

    symbol_table_free(&table);

    if (semantic_error_count == 0)
        printf("Semantic analysis completed successfully!\n");
    else
        printf("Semantic analysis failed!\n");

    printf("=======================================\n");

    return semantic_error_count == 0;
}