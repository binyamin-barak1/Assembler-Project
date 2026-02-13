#ifndef SECOND_PASS_H
#define SECOND_PASS_H

#include "instructions.h"
#include "symbol_table.h"
#include "writeFiles.h"

/*
 * Main function for the second pass on the .am file.
 * Populates the code and data arrays and updates their sizes.
 */
int do_second_pass(const char *am_filename,
                   BinaryWord *code_img, int *code_size,
                   BinaryWord *data_img, int *data_size);

#endif
