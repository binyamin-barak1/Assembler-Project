#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define MAX_LABEL_LEN 31

/* Externally accessible instruction and data counters */
extern int IC;
extern int DC;

/* Enumeration for symbol types */
typedef enum
{
    SYMBOL_CODE,
    SYMBOL_DATA,
    SYMBOL_EXTERN,
    SYMBOL_ENTRY
} SymbolType;

/* Structure defining a symbol in the symbol table */
typedef struct Symbol
{
    char name[MAX_LABEL_LEN]; /* Name of the symbol */
    int address;              /* Memory address of the symbol */
    SymbolType type;          /* Type of the symbol (code, data, extern, entry) */
    int is_defined;           /* Indicates whether the symbol is defined */
    struct Symbol *next;      /* Pointer to the next symbol in the table */
} Symbol;

/* Function declarations */

/* Initializes the symbol table */
void init_symbol_table(void);

/* Frees all memory allocated for the symbol table */
void free_symbol_table(void);

/* Adds a new symbol to the table */
int add_symbol(const char *name, int address, SymbolType type, int is_defined);

/* Retrieves a symbol by its name */
Symbol *get_symbol(const char *name);

/* Checks if a symbol is defined */
int is_symbol_defined(const char *name);

/* Updates the address of an existing symbol */
void update_symbol_address(const char *name, int new_address);

/* Updates the type of an existing symbol */
void update_symbol_type(const char *name, SymbolType new_type);

/* Marks a symbol as an entry */
void mark_symbol_as_entry(const char *name);

/* Checks if a symbol is external */
int is_external(const char *name);

/* Checks if a symbol is an entry */
int is_entry(const char *name);

/* Prints the current symbol table */
void print_symbol_table(void);

/* Adds a symbol to the table with automatic 'defined' marking */
int symbol_table_add(const char *name, int address, SymbolType type);

/* Adjusts addresses for all data symbols based on the instruction counter (IC) and offset */
void symbol_table_adjust_addresses(int ic, int start_address);

/* Validates and processes all .entry symbols */
void symbol_table_process_entries(void);

#endif
