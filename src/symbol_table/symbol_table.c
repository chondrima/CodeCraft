#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"

/* Initialize symbol table */
void symbol_table_init(SymbolTable *table)
{
    if (table == NULL)
        return;

    table->head = NULL;
    table->current_scope = 0;
}

/* Insert a variable */
int symbol_table_insert(
    SymbolTable *table,
    const char *name,
    const char *type,
    int line)
{
    if (table == NULL || name == NULL || type == NULL)
        return 0;

    if (strlen(name) >= MAX_NAME_LENGTH ||
        strlen(type) >= MAX_TYPE_LENGTH)
        return 0;

    Symbol *current = table->head;

    /* Check redeclaration in the same scope */
    while (current != NULL)
    {
        if (strcmp(current->name, name) == 0 &&
            current->scope_level == table->current_scope)
        {
            /* Error is reported by semantic.c */
            return 0;
        }

        current = current->next;
    }

    Symbol *new_symbol = malloc(sizeof(Symbol));

    if (new_symbol == NULL)
        return 0;

    strcpy(new_symbol->name, name);
    strcpy(new_symbol->type, type);

    new_symbol->line = line;
    new_symbol->scope_level = table->current_scope;

    new_symbol->next = table->head;
    table->head = new_symbol;

    return 1;
}

/* Find the nearest visible declaration */
Symbol *symbol_table_lookup(
    SymbolTable *table,
    const char *name)
{
    if (table == NULL || name == NULL)
        return NULL;

    Symbol *current = table->head;
    Symbol *found = NULL;

    while (current != NULL)
    {
        if (strcmp(current->name, name) == 0 &&
            current->scope_level <= table->current_scope)
        {
            if (found == NULL ||
                current->scope_level > found->scope_level)
            {
                found = current;
            }
        }

        current = current->next;
    }

    return found;
}

/* Enter a new scope */
void symbol_table_enter_scope(SymbolTable *table)
{
    if (table != NULL)
        table->current_scope++;
}

/* Exit current scope */
void symbol_table_exit_scope(SymbolTable *table)
{
    if (table == NULL || table->current_scope == 0)
        return;

    Symbol *current = table->head;
    Symbol *previous = NULL;

    while (current != NULL)
    {
        if (current->scope_level == table->current_scope)
        {
            Symbol *temp = current;

            if (previous == NULL)
                table->head = current->next;
            else
                previous->next = current->next;

            current = current->next;
            free(temp);
        }
        else
        {
            previous = current;
            current = current->next;
        }
    }

    table->current_scope--;
}

/* Print symbol table */
void symbol_table_print(SymbolTable *table)
{
    if (table == NULL)
        return;

    Symbol *current = table->head;

    printf("\n========== SYMBOL TABLE ==========\n");
    printf("%-15s %-10s %-10s %-10s\n",
           "Name", "Type", "Line", "Scope");

    while (current != NULL)
    {
        printf("%-15s %-10s %-10d %-10d\n",
               current->name,
               current->type,
               current->line,
               current->scope_level);

        current = current->next;
    }

    printf("==================================\n");
}

/* Free symbol table memory */
void symbol_table_free(SymbolTable *table)
{
    if (table == NULL)
        return;

    Symbol *current = table->head;

    while (current != NULL)
    {
        Symbol *temp = current;
        current = current->next;
        free(temp);
    }

    table->head = NULL;
    table->current_scope = 0;
}
