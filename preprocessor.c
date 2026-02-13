#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "preprocessor.h"
#include "symbol_table.h"

/* Structure representing a defined macro */
typedef struct Macro
{
    char name[MAX_LABEL_LENGTH];
    char **lines;
    int line_count;
    int capacity;
    struct Macro *next;
} Macro;

/* Linked list of defined macros */
static Macro *macro_list = NULL;

/* Searches the macro list for a macro by name */
static Macro *find_macro(const char *name)
{
    Macro *m = macro_list;
    while (m)
    {
        if (strcmp(m->name, name) == 0)
        {
            return m;
        }
        m = m->next;
    }
    return NULL;
}

/* Adds a new macro to the macro list */
static Macro *add_macro(const char *name)
{
    Macro *m = (Macro *)malloc(sizeof(Macro));
    if (!m)
    {
        fprintf(stderr, "Error: memory allocation failed for macro '%s'\n", name);
        return NULL;
    }
    strncpy(m->name, name, MAX_LABEL_LENGTH);
    m->name[MAX_LABEL_LENGTH - 1] = '\0';
    m->line_count = 0;
    m->capacity = 10;
    m->lines = (char **)malloc(m->capacity * sizeof(char *));
    if (!m->lines)
    {
        fprintf(stderr, "Error: memory allocation failed for macro lines\n");
        free(m);
        return NULL;
    }
    m->next = macro_list;
    macro_list = m;
    return m;
}

/* Frees memory allocated for macros (called at the end of processing) */
static void free_macros()
{
    Macro *m = macro_list;
    while (m)
    {
        Macro *next = m->next;
        int i;
        for (i = 0; i < m->line_count; i++)
        {
            free(m->lines[i]);
        }
        free(m->lines);
        free(m);
        m = next;
    }
    macro_list = NULL;
}

/* Reads an input file and writes an output file with expanded macros */
int preprocess_file(const char *input_path, const char *output_path)
{
    FILE *fin = fopen(input_path, "r");
    if (!fin)
    {
        fprintf(stderr, "Error: cannot open input file '%s'\n", input_path);
        return -1;
    }
    FILE *fout = fopen(output_path, "w");
    if (!fout)
    {
        fprintf(stderr, "Error: cannot open output file '%s'\n", output_path);
        fclose(fin);
        return -1;
    }
    char line[256];
    int in_macro = 0;
    Macro *current_macro = NULL;
    while (fgets(line, sizeof(line), fin))
    {
        /* Remove newline character at the end of the line, if present */
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n')
        {
            line[len - 1] = '\0';
            len--;
        }
        /* Skip empty lines or full-line comments */
        char *trim_line = line;
        while (*trim_line && isspace((unsigned char)*trim_line))
        {
            trim_line++;
        }
        if (*trim_line == '\0' || *trim_line == ';')
        {
            /* If not inside a macro definition, copy empty/comment line as-is */
            if (!in_macro)
            {
                fputs(line, fout);
                fputc('\n', fout);
            }
            continue;
        }
        if (!in_macro)
        {
            /* Not inside a macro definition */
            if (strncmp(trim_line, "macro", 5) == 0 && isspace((unsigned char)trim_line[5]))
            {
                /* Start a new macro definition */
                char macro_name[MAX_LABEL_LENGTH];
                sscanf(trim_line + 5, "%s", macro_name);
                current_macro = add_macro(macro_name);
                if (!current_macro)
                {
                    /* Memory allocation failed */
                    fclose(fin);
                    fclose(fout);
                    free_macros();
                    return -1;
                }
                in_macro = 1;
            }
            else if (strncmp(trim_line, "endmacro", 8) == 0)
            {
                /* Endmacro without a matching start – safely ignore */
                in_macro = 0;
                current_macro = NULL;
            }
            else
            {
                /* Check if line starts with a defined macro name */
                char token[MAX_LABEL_LENGTH];
                Macro *m;
                sscanf(trim_line, "%s", token);
                m = find_macro(token);
                if (m && token[0] != '\0')
                {
                    /* Expand macro if its name matches the first token */
                    int i;
                    for (i = 0; i < m->line_count; i++)
                    {
                        fputs(m->lines[i], fout);
                        fputc('\n', fout);
                    }
                }
                else
                {
                    /* Line is not a macro call – copy it as-is */
                    fputs(line, fout);
                    fputc('\n', fout);
                }
            }
        }
        else
        {
            /* Inside a macro definition */
            if (strncmp(trim_line, "endmacro", 8) == 0)
            {
                /* End the macro definition */
                in_macro = 0;
                current_macro = NULL;
            }
            else
            {
                /* Add line to the macro */
                if (current_macro)
                {
                    if (current_macro->line_count >= current_macro->capacity)
                    {
                        char **new_lines;
                        current_macro->capacity *= 2;
                        new_lines = realloc(current_macro->lines,
                                            current_macro->capacity * sizeof(char *));
                        if (!new_lines)
                        {
                            fprintf(stderr, "Error: memory allocation failed while expanding macro '%s'\n",
                                    current_macro->name);
                            fclose(fin);
                            fclose(fout);
                            free_macros();
                            return -1;
                        }
                        current_macro->lines = new_lines;
                    }
                    current_macro->lines[current_macro->line_count] =
                        (char *)malloc(strlen(trim_line) + 1);
                    if (!current_macro->lines[current_macro->line_count])
                    {
                        fprintf(stderr, "Error: memory allocation failed for macro line\n");
                        fclose(fin);
                        fclose(fout);
                        free_macros();
                        return -1;
                    }
                    strcpy(current_macro->lines[current_macro->line_count], trim_line);
                    current_macro->line_count++;
                }
            }
        }
    }
    fclose(fin);
    fclose(fout);
    /* Free memory allocated for macros */
    free_macros();
    return 0;
}
