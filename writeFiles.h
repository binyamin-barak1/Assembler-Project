void add_external_usage(const char *label, int address);

#ifndef WRITEFILES_H
#define WRITEFILES_H

#include "instructions.h"
#include "symbol_table.h"

/*
 * In the final project, three output files need to be generated:
 * 1) .ob  - Object file (code + data)
 * 2) .ent - Symbols of type ENTRY
 * 3) .ext - Symbols of type EXTERN used in the code
 */

/*
 * Two arrays are recommended for tracking encoded words:
 * - code_img: contains all encoded code words
 * - data_img: contains all encoded data words
 * code_size and data_size hold the number of words in each array.
 *
 * Writing to .ob:
 * - The first line: code_size (decimal) followed by a space and data_size (decimal)
 * - Subsequent lines: addresses starting at 100 (decimal) and word encoding.
 *   Each line includes: address and a 6-character string representing 24 bits.
 */

/* Writes the .ob object file containing code and data */
void write_object_file(BinaryWord *code_img, int code_size,
                       BinaryWord *data_img, int data_size,
                       const char *filename);

/*
 * Writes the .ent (entry) file:
 * For each SYMBOL_ENTRY, outputs the symbol name, a space, and its finalized decimal address.
 */
void write_entries_file(const char *filename);

/*
 * Writes the .ext (extern) file:
 * For each external label usage, outputs the symbol name, a space, and the address where it is used.
 * (Address of the instruction or word referencing the symbol)
 */
void write_externals_file(const char *filename);

#endif
