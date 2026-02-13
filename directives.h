#ifndef DIRECTIVES_H
#define DIRECTIVES_H

#define MAX_DATA_IMAGE 1000
extern int data_image[MAX_DATA_IMAGE];
extern int DC;

/* Handles the .data directive: parses a list of numbers and adds them to data_image */
void process_data(const char *params);

/* Handles the .string directive: extracts characters from a string (including null terminator) and adds them to data_image */
void process_string(const char *params);

/* Handles the .extern directive: registers an external symbol in the symbol table */
void process_extern(const char *params);

/* Handles the .entry directive: retrieves the symbol name declared as entry to mark it in the second pass */
void process_entry(const char *params);

/* Handles regular instructions (e.g., mov, add, etc.) */
void process_instruction(const char *mnemonic, const char *operands);

#endif
