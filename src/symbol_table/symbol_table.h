#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define MAX_NAME_LENGTH 100
#define MAX_TYPE_LENGTH 20

typedef struct Symbol {
    char name[MAX_NAME_LENGTH];
    char type[MAX_TYPE_LENGTH];

    int line;
    int scope_level;

    struct Symbol *next;
} Symbol;

typedef struct {
    Symbol *head;
    int current_scope;
} SymbolTable;

/* Initialize symbol table */
void symbol_table_init(SymbolTable *table);

/* Insert a variable */
int symbol_table_insert(
    SymbolTable *table,
    const char *name,
    const char *type,
    int line
);

/* Search for a variable */
Symbol *symbol_table_lookup(
    SymbolTable *table,
    const char *name
);

/* Scope management */
void symbol_table_enter_scope(SymbolTable *table);
void symbol_table_exit_scope(SymbolTable *table);

/* Print symbol table */
void symbol_table_print(SymbolTable *table);

/* Free allocated memory */
void symbol_table_free(SymbolTable *table);

#endif