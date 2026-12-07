#include <stdio.h>
#include "symbol_table.h"

int main()
{
    SymbolTable table;
    symbol_table_init(&table);

    printf("\nTEST 1: Global declarations\n");

    symbol_table_insert(&table, "x", "int", 1);
    symbol_table_insert(&table, "y", "float", 2);

    printf("\nTEST 2: Redeclaration\n");

    symbol_table_insert(&table, "x", "int", 3);

    printf("\nTEST 3: Enter inner scope\n");

    symbol_table_enter_scope(&table);

    symbol_table_insert(&table, "z", "bool", 4);

    /* Test variable shadowing */
    symbol_table_insert(&table, "x", "float", 5);

    symbol_table_print(&table);

    printf("\nTEST 4: Lookup variable\n");

    Symbol *result = symbol_table_lookup(&table, "x");

    if (result != NULL)
    {
        printf("Found: %s, Type: %s, Scope: %d\n",
               result->name,
               result->type,
               result->scope_level);
    }

    printf("\nTEST 5: Exit inner scope\n");

    symbol_table_exit_scope(&table);

    symbol_table_print(&table);

    printf("\nTEST 6: Check removed variable\n");

    result = symbol_table_lookup(&table, "z");

    if (result == NULL)
        printf("Variable 'z' is out of scope.\n");

    symbol_table_free(&table);

    return 0;
}