#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "symbol_table.h"
#include "second_pass.h"
#include "writeFiles.h"
#include "instructions.h"
#include "parser.h"

static int debug_mode = 0;

/* Prints usage instructions for the program */
static void print_usage(const char *prog_name)
{
    printf("Usage: %s [-d] file1 [file2 ...]\n", prog_name);
    printf("    -d  Debug mode, prints additional messages\n");
    printf("    file1, file2, ... are .as files\n");
    printf("Example: %s -d program.as\n", prog_name);
}

int main(int argc, char **argv)
{
    int file_index;
    char base_name[256];
    char *dot_pos;
    int i;
    BinaryWord code_img[2000];
    BinaryWord data_img[1000];
    int code_size = 0, data_size = 0;

    file_index = 1;

    /* If no files provided, show usage instructions */
    if (argc < 2)
    {
        print_usage(argv[0]);
        return 1;
    }

    /* Check if debug mode is enabled */
    if (strcmp(argv[1], "-d") == 0)
    {
        debug_mode = 1;
        file_index = 2;
    }

    /* Ensure at least one file is specified */
    if (file_index >= argc)
    {
        print_usage(argv[0]);
        return 1;
    }

    /* Process each input file */
    for (i = file_index; i < argc; i++)
    {
        const char *filename = argv[i];
        strncpy(base_name, filename, sizeof(base_name));
        base_name[255] = '\0';

        /* Remove file extension to create base name */
        dot_pos = strrchr(base_name, '.');
        if (dot_pos)
            *dot_pos = '\0';

        if (debug_mode)
        {
            printf("[DEBUG] Processing file: %s\n", filename);
            printf("        base_name: %s\n", base_name);
        }

        init_symbol_table();

        if (first_pass(base_name) != 0)
        {
            fprintf(stderr, "[Error] First pass failed for %s\n", filename);
            free_symbol_table();
            continue;
        }

        char am_filename[256];
        snprintf(am_filename, sizeof(am_filename), "%s.am", base_name);

        if (!do_second_pass(am_filename, code_img, &code_size, data_img, &data_size))
        {
            fprintf(stderr, "[Error] Second pass failed for %s\n", filename);
            free_symbol_table();
            continue;
        }

        /* Write output files */
        write_object_file(code_img, code_size, data_img, data_size, base_name);
        write_entries_file(base_name);
        write_externals_file(base_name);

        if (debug_mode)
        {
            printf("[DEBUG] Second pass completed for %s\n", filename);
            printf("        code_size=%d data_size=%d\n", code_size, data_size);
        }

        free_symbol_table();
    }

    return 0;
}
