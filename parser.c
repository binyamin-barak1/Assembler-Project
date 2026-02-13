#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "parser.h"
#include "preprocessor.h"
#include "symbol_table.h"
#include "labels.h"
#include "instructions.h"
#include "directives.h"

/* Executes the first pass of the assembler */
int first_pass(const char *filename)
{
    char input_file[256], pre_file[256];
    FILE *fp;
    char line[256];
    int line_number = 0;

    /* Prepare file names */
    snprintf(input_file, sizeof(input_file), "%s.as", filename);
    snprintf(pre_file, sizeof(pre_file), "%s.am", filename);

    /* Run preprocessor */
    if (preprocess_file(input_file, pre_file) != 0)
        return -1;

    /* Open preprocessed file */
    fp = fopen(pre_file, "r");
    if (!fp)
    {
        fprintf(stderr, "Error: cannot open preprocessed file '%s'\n", pre_file);
        return -1;
    }

    /* Initialize counters */
    IC = 0;
    DC = 0;

    while (fgets(line, sizeof(line), fp))
    {
        line_number++;

        /* Remove newline */
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n')
            line[len - 1] = '\0';

        /* Skip leading spaces */
        char *trim = line;
        while (*trim && isspace((unsigned char)*trim))
            trim++;

        /* Skip empty lines or comments */
        if (*trim == '\0' || *trim == ';')
            continue;

        /* Handle label (if exists) */
        char label[MAX_LABEL_LENGTH];
        int label_result = labels_extract(trim, label);
        if (label_result == -1)
            continue;

        int has_label = (label_result == 1);

        /* Check if directive or instruction */
        if (*trim == '.')
        {
            char directive_name[20];
            sscanf(trim, "%19s", directive_name);
            char *params_ptr = trim + strlen(directive_name);

            while (*params_ptr == ' ' || *params_ptr == '\t')
                params_ptr++;

            if (strcmp(directive_name, ".data") == 0)
            {
                int original_DC = DC;
                process_data(*params_ptr ? params_ptr : "");
                if (has_label)
                    symbol_table_add(label, original_DC, SYMBOL_DATA);
            }
            else if (strcmp(directive_name, ".string") == 0)
            {
                int original_DC = DC;
                process_string(*params_ptr ? params_ptr : "");
                if (has_label)
                    symbol_table_add(label, original_DC, SYMBOL_DATA);
            }
            else if (strcmp(directive_name, ".extern") == 0)
            {
                if (has_label)
                    fprintf(stderr, "Warning: label '%s' before .extern is ignored\n", label);

                process_extern(*params_ptr ? params_ptr : "");
            }
            else if (strcmp(directive_name, ".entry") == 0)
            {
                if (has_label)
                    fprintf(stderr, "Warning: label '%s' before .entry is ignored\n", label);

                process_entry(*params_ptr ? params_ptr : "");
            }
            else
            {
                fprintf(stderr, "Error: unknown directive '%s' on line %d\n", directive_name, line_number);
            }
        }
        else
        {
            /* Instruction line */
            if (has_label)
                symbol_table_add(label, IC, SYMBOL_CODE);

            char mnemonic[10];
            sscanf(trim, "%9s", mnemonic);

            char *operands = strstr(trim, mnemonic);
            if (operands)
                operands += strlen(mnemonic);

            process_instruction(mnemonic, operands);
        }
    }

    fclose(fp);

    /* Adjust symbol table addresses and mark entries */
    symbol_table_adjust_addresses(IC, CODE_START_ADDRESS);
    symbol_table_process_entries();

    return 0;
}

/* Dummy implementation to satisfy the linker */
void process_instruction(const char *mnemonic, const char *operands)
{
    (void)mnemonic;
    (void)operands;
}
