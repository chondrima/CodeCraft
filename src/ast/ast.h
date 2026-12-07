#ifndef AST_H
#define AST_H

typedef enum {
    AST_PROGRAM,
    AST_FUNCTION,
    AST_BLOCK,
    AST_DECLARATION,
    AST_ASSIGNMENT,
    AST_IF,
    AST_WHILE,
    AST_FOR,
    AST_PRINT,
    AST_RETURN,
    AST_BINARY,
    AST_UNARY,
    AST_IDENTIFIER,
    AST_INTEGER,
    AST_FLOAT,
    AST_BOOLEAN,
    AST_STRING
} NodeType;

typedef struct ASTNode {
    NodeType type;
    char *value;

    int line;  // Source line number

    struct ASTNode *child;
    struct ASTNode *next;

} ASTNode;

ASTNode *ast_create(NodeType type, const char *value);

void ast_add_child(ASTNode *parent, ASTNode *child);

const char *ast_type_name(NodeType type);

void ast_print(ASTNode *node, int level);

void ast_free(ASTNode *node);

#endif