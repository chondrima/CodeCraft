#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

ASTNode *ast_create(NodeType type, const char *value)
{
    ASTNode *node = malloc(sizeof(ASTNode));

    if (node == NULL)
        return NULL;

    node->type = type;

    if (value != NULL) {
        node->value = malloc(strlen(value) + 1);

        if (node->value == NULL) {
            free(node);
            return NULL;
        }

        strcpy(node->value, value);
    }
    else {
        node->value = NULL;
    }

    node->line = 0;

    node->child = NULL;
    node->next = NULL;

    return node;
}

void ast_add_child(ASTNode *parent, ASTNode *child)
{
    if (parent == NULL || child == NULL)
        return;

    if (parent->child == NULL) {
        parent->child = child;
    }
    else {
        ASTNode *current = parent->child;

        while (current->next != NULL)
            current = current->next;

        current->next = child;
    }
}

const char *ast_type_name(NodeType type)
{
    switch (type) {
        case AST_PROGRAM: return "PROGRAM";
        case AST_FUNCTION: return "FUNCTION";
        case AST_BLOCK: return "BLOCK";
        case AST_DECLARATION: return "DECLARATION";
        case AST_ASSIGNMENT: return "ASSIGNMENT";
        case AST_IF: return "IF";
        case AST_WHILE: return "WHILE";
        case AST_FOR: return "FOR";
        case AST_PRINT: return "PRINT";
        case AST_RETURN: return "RETURN";
        case AST_BINARY: return "BINARY";
        case AST_UNARY: return "UNARY";
        case AST_IDENTIFIER: return "IDENTIFIER";
        case AST_INTEGER: return "INTEGER";
        case AST_FLOAT: return "FLOAT";
        case AST_BOOLEAN: return "BOOLEAN";
        case AST_STRING: return "STRING";
        default: return "UNKNOWN";
    }
}

void ast_print(ASTNode *node, int level)
{
    if (node == NULL)
        return;

    for (int i = 0; i < level; i++)
        printf("  ");

    printf("%s", ast_type_name(node->type));

    if (node->value != NULL)
        printf(": %s", node->value);

    printf("\n");

    ast_print(node->child, level + 1);
    ast_print(node->next, level);
}

void ast_free(ASTNode *node)
{
    if (node == NULL)
        return;

    ast_free(node->child);
    ast_free(node->next);

    free(node->value);
    free(node);
}