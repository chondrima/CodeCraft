#include <stdio.h>
#include "semantic.h"

int main()
{
    SymbolTable table;

    semantic_init(&table);

    printf("\nTEST 1: Valid variable declaration\n");

    semantic_declare_variable(&table, "x", "int", 1);
    semantic_declare_variable(&table, "y", "float", 2);

    printf("\nTEST 2: Redeclaration\n");

    semantic_declare_variable(&table, "x", "int", 3);

    printf("\nTEST 3: Undeclared variable\n");

    semantic_check_declaration(&table, "z", 4);

    printf("\nTEST 4: Valid assignment\n");

    semantic_check_assignment(&table, "x", "int", 5);

    printf("\nTEST 5: Type mismatch\n");

    semantic_check_assignment(&table, "x", "float", 6);

    printf("\nTEST 6: Symbol table\n");

    symbol_table_print(&table);

    symbol_table_free(&table);

    return 0;
}
