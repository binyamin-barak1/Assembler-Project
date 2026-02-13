#ifndef PREPROCESSOR_H
#define PREPROCESSOR_H

#include <stdio.h>

/* Executes the preprocessor on an assembly input file.
   input_path: path to the input file (.as)
   output_path: path to the output file with expanded macros (usually .am extension)
   Returns 0 on success or -1 on failure (e.g., if the file is not found).
*/

#define MAX_LABEL_LENGTH 31

int preprocess_file(const char *input_path, const char *output_path);

#endif
