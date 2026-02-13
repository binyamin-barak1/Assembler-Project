#ifndef PARSER_H
#define PARSER_H

#define CODE_START_ADDRESS 100

/* Executes the first pass on an assembly file (after macro preprocessing).
   filename: the base name of the file (excluding extension). The function reads a file named <filename>.as,
             generates an intermediate file <filename>.am using the preprocessor,
             and processes it to build the data structures required for the second pass.
   Returns 0 if successful without critical errors, or -1 if an error occurs (e.g., file not found).
*/
int first_pass(const char *filename);

#endif
