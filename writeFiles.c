#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "writeFiles.h"

/*
 * Defines a structure to manage information about external label usage.
 * During encoding (e.g., in instructions.c), when an external symbol is detected,
 * its name and usage address are recorded.
 */

typedef struct
{
    char label[MAX_LABEL_LEN];
    int address;
} ExtUsage;

/* Dynamic array to store external usage records */
static ExtUsage *ext_usage_list = NULL;
static int ext_usage_count = 0;
static int ext_usage_capacity = 0;

/* Ensures the array has enough capacity to store additional records */
static void ensure_ext_capacity(void)
{
    if (ext_usage_count >= ext_usage_capacity)
    {
        int new_cap = (ext_usage_capacity == 0) ? 16 : ext_usage_capacity * 2;
        ExtUsage *new_list = realloc(ext_usage_list, new_cap * sizeof(ExtUsage));
        if (!new_list)
        {
            fprintf(stderr, "[Error] Failed to allocate memory for external usage\n");
            exit(EXIT_FAILURE);
        }
        ext_usage_list = new_list;
        ext_usage_capacity = new_cap;
    }
}

/*
 * Adds a record for an external label detected during encoding.
 * Called from instructions.c (or other encoding stages) when ERA=E.
 */
void add_external_usage(const char *label, int address)
{
    ensure_ext_capacity();
    strncpy(ext_usage_list[ext_usage_count].label, label, MAX_LABEL_LEN);
    ext_usage_list[ext_usage_count].label[MAX_LABEL_LEN - 1] = '\0';
    ext_usage_list[ext_usage_count].address = address;
    ext_usage_count++;
}

/*
 * Converts a 24-bit binary word into a 6-character hex string.
 * Example: 0x123ABC -> "123ABC"
 */
static void word_to_hex24(BinaryWord w, char *out)
{
    sprintf(out, "%06X", w.bits & 0xFFFFFF); /* Ensures 6 hex digits */
}

/* Writes the .ob object file */
void write_object_file(BinaryWord *code_img, int code_size,
                       BinaryWord *data_img, int data_size,
                       const char *filename)
{
    char out_name[FILENAME_MAX];
    FILE *fp;
    int i;
    int address = 100;

    /* Creates the output file name with the .ob extension */
    snprintf(out_name, sizeof(out_name), "%s.ob", filename);

    fp = fopen(out_name, "w");
    if (!fp)
    {
        fprintf(stderr, "[Error] Unable to open output file: %s\n", out_name);
        return;
    }

    /* Writes the first line: code size and data size */
    fprintf(fp, "%d %d\n", code_size, data_size);

    /* Writes the code section, starting at address 100 */
    for (i = 0; i < code_size; i++)
    {
        char hex_str[7];
        word_to_hex24(code_img[i], hex_str);
        fprintf(fp, "%04d %s\n", address++, hex_str);
    }

    /* Writes the data section */
    for (i = 0; i < data_size; i++)
    {
        char hex_str[7];
        word_to_hex24(data_img[i], hex_str);
        fprintf(fp, "%04d %s\n", address++, hex_str);
    }

    fclose(fp);
}

/* Writes the .ent entries file */
#define IC_INIT 100

void write_entries_file(const char *filename)
{
    char out_name[FILENAME_MAX];
    FILE *fp;
    Symbol *curr;
    extern Symbol *symbol_head;
    int wrote_any = 0;

    /* Creates the output file name with the .ent extension */
    snprintf(out_name, sizeof(out_name), "%s.ent", filename);

    fp = fopen(out_name, "w");
    if (!fp)
    {
        return;
    }

    /* Iterates through the symbol table to write entry symbols */
    curr = symbol_head;

    while (curr)
    {
        if (curr->type == SYMBOL_ENTRY)
        {
            fprintf(fp, "%s %d\n", curr->name, curr->address + IC_INIT);
            wrote_any = 1;
        }
        curr = curr->next;
    }

    fclose(fp);

    /* Deletes the file if no entries were written */
    if (!wrote_any)
    {
        remove(out_name);
    }
}

/* Writes the .ext externals file */
void write_externals_file(const char *filename)
{
    char out_name[FILENAME_MAX];
    FILE *fp;
    int i;
    int wrote_any = 0;

    /* Creates the output file name with the .ext extension */
    snprintf(out_name, sizeof(out_name), "%s.ext", filename);

    fp = fopen(out_name, "w");
    if (!fp)
    {
        return;
    }

    /* Writes records for all external symbols detected during encoding */
    for (i = 0; i < ext_usage_count; i++)
    {
        fprintf(fp, "%s %d\n", ext_usage_list[i].label, ext_usage_list[i].address);
        wrote_any = 1;
    }

    fclose(fp);

    /* Deletes the file if no externals were written */
    if (!wrote_any)
    {
        remove(out_name);
    }
}
