#ifndef SEMANTIC_H
#define SEMANTIC_H
#include "../symbol_table/symbol_table.h"
#include "../ast/ast.h"

/* Initialize semantic analyzer */
void semantic_init(SymbolTable *table);

/* Check whether a variable is declared */
int semantic_check_declaration(
    SymbolTable *table,
    const char *name,
    int line
);

/* Declare a variable */
int semantic_declare_variable(
    SymbolTable *table,
    const char *name,
    const char *type,
    int line
);

/* Check assignment type compatibility */
int semantic_check_assignment(
    SymbolTable *table,
    const char *name,
    const char *value_type,
    int line
);

/* Analyze the generated AST */
int semantic_analyze(ASTNode *root);

#endif