#include <stdio.h>
#include "ast.h"

int main()
{
    // Create PROGRAM root
    ASTNode *root = ast_create(AST_PROGRAM, NULL);

    // Create DECLARATION node
    ASTNode *declaration = ast_create(AST_DECLARATION, "int");

    // Create IDENTIFIER node
    ASTNode *identifier = ast_create(AST_IDENTIFIER, "a");

    // Create INTEGER node
    ASTNode *number = ast_create(AST_INTEGER, "10");

    // Build the tree
    ast_add_child(root, declaration);

    ast_add_child(declaration, identifier);
    ast_add_child(declaration, number);

    // Print AST
    printf("Generated AST:\n");
    ast_print(root, 0);

    // Free memory
    ast_free(root);

    return 0;
}