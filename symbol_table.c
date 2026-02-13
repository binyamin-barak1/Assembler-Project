#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symbol_table.h"

Symbol *symbol_head = NULL;
int IC = 0;

/* Initializes the symbol table */
void init_symbol_table(void)
{
    symbol_head = NULL;
    IC = 0;
}

/* Frees all memory used by the symbol table */
void free_symbol_table(void)
{
    Symbol *curr = symbol_head;
    while (curr)
    {
        Symbol *next = curr->next;
        free(curr);
        curr = next;
    }
    symbol_head = NULL;
}

/* Adds a symbol to the table if it doesn't already exist */
int add_symbol(const char *name, int address, SymbolType type, int is_defined)
{
    Symbol *s;
    if (get_symbol(name))
        return 0;

    s = malloc(sizeof(Symbol));
    if (!s)
        return 0;

    strncpy(s->name, name, MAX_LABEL_LEN);
    s->name[MAX_LABEL_LEN - 1] = '\0';
    s->address = address;
    s->type = type;
    s->is_defined = is_defined;
    s->next = symbol_head;
    symbol_head = s;
    return 1;
}

/* Convenience function to add a fully defined symbol to the table */
int symbol_table_add(const char *name, int address, SymbolType type)
{
    return add_symbol(name, address, type, 1);
}

/* Adjusts addresses for data symbols based on IC and offset */
void symbol_table_adjust_addresses(int ic, int offset)
{
    Symbol *curr = symbol_head;
    while (curr)
    {
        if (curr->type == SYMBOL_DATA)
            curr->address += ic + offset;
        curr = curr->next;
    }
}

/* Processes .entry symbols and checks if they are defined */
void symbol_table_process_entries(void)
{
    Symbol *curr = symbol_head;
    while (curr)
    {
        if (curr->type == SYMBOL_ENTRY && !curr->is_defined)
        {
            fprintf(stderr, "Error: Entry symbol '%s' not defined.\n", curr->name);
        }
        curr = curr->next;
    }
}

/* Retrieves a symbol by name from the table */
Symbol *get_symbol(const char *name)
{
    Symbol *curr = symbol_head;
    while (curr)
    {
        if (strcmp(curr->name, name) == 0)
            return curr;
        curr = curr->next;
    }
    return NULL;
}

/* Checks if a symbol is defined */
int is_symbol_defined(const char *name)
{
    Symbol *s = get_symbol(name);
    return s && s->is_defined;
}

/* Updates the address of a given symbol */
void update_symbol_address(const char *name, int new_address)
{
    Symbol *s = get_symbol(name);
    if (s)
        s->address = new_address;
}

/* Updates the type of a given symbol */
void update_symbol_type(const char *name, SymbolType new_type)
{
    Symbol *s = get_symbol(name);
    if (s)
        s->type = new_type;
}

/* Marks a symbol as an entry */
void mark_symbol_as_entry(const char *name)
{
    Symbol *s = get_symbol(name);
    if (s)
        s->type = SYMBOL_ENTRY;
}

/* Checks if a symbol is external */
int is_external(const char *name)
{
    Symbol *s = get_symbol(name);
    return s && s->type == SYMBOL_EXTERN;
}

/* Checks if a symbol is an entry */
int is_entry(const char *name)
{
    Symbol *s = get_symbol(name);
    return s && s->type == SYMBOL_ENTRY;
}

/* Prints the current symbol table */
void print_symbol_table(void)
{
    Symbol *curr = symbol_head;
    printf("----- Symbol Table -----\n");
    while (curr)
    {
        printf("Name: %-10s | Address: %04d | Type: %d | Defined: %s\n",
               curr->name,
               curr->address,
               curr->type,
               curr->is_defined ? "Yes" : "No");
        curr = curr->next;
    }
    printf("-----------------------\n");
}
