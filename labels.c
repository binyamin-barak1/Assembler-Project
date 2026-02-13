#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "labels.h"
#include "symbol_table.h"
#include "instructions.h"

#define MAX_LABEL_LENGTH 31

int is_instruction(const char *name); /* Ensure the declaration exists */

/* Internal function: checks if a string is a reserved word (instruction, register, or directive) */
static int is_reserved_word(const char *name)
{
    /* Check if it's a recognized instruction */
    if (is_instruction(name))
    {
        return 1;
    }
    /* Check if it's a register name (r0-r7) */
    if (name[0] == 'r' && name[1] >= '0' && name[1] <= '7' && name[2] == '\0')
    {
        return 1;
    }
    /* Check if it's a directive (excluding the dot) */
    if (strcmp(name, "data") == 0 || strcmp(name, "string") == 0 ||
        strcmp(name, "entry") == 0 || strcmp(name, "extern") == 0)
    {
        return 1;
    }
    /* Check for macro keywords (if applicable) */
    if (strcmp(name, "macro") == 0 || strcmp(name, "endmacro") == 0)
    {
        return 1;
    }
    return 0;
}

/* Validates a label name */
int labels_validate_name(const char *name)
{
    size_t len = strlen(name), i;
    if (len == 0)
    {
        fprintf(stderr, "Error: label name cannot be empty\n");
        return 0;
    }
    if (len >= MAX_LABEL_LENGTH)
    {
        fprintf(stderr, "Error: label name '%s' exceeds the maximum length (max %d characters)\n",
                name, MAX_LABEL_LENGTH - 1);
        return 0;
    }
    /* First character must be a letter */
    if (!isalpha((unsigned char)name[0]))
    {
        fprintf(stderr, "Error: label name '%s' must begin with an alphabetic character\n", name);
        return 0;
    }
    /* Remaining characters must be alphanumeric */
    for (i = 1; i < len; i++)
    {
        if (!isalnum((unsigned char)name[i]))
        {
            fprintf(stderr, "Error: label name '%s' contains invalid character '%c'\n",
                    name, name[i]);
            return 0;
        }
    }
    /* Ensure the name isn't a reserved word */
    if (is_reserved_word(name))
    {
        fprintf(stderr, "Error: label name '%s' is a reserved word and cannot be used\n", name);
        return 0;
    }
    return 1;
}

/* Extracts a label name from a line */
int labels_extract(char *line, char *label_out)
{
    char *ptr = line;
    /* Skip leading whitespace */
    while (*ptr != '\0' && isspace((unsigned char)*ptr))
    {
        ptr++;
    }
    if (*ptr == '\0' || *ptr == ';')
    {
        /* Empty line or comment – no label */
        return 0;
    }
    /* Locate the colon character */
    char *colon = strchr(ptr, ':');
    if (!colon)
    {
        return 0; /* No label present in the line */
    }
    /* Ensure the colon belongs to a label (no spaces before it) */
    char *space = strchr(ptr, ' ');
    if (space && space < colon)
    {
        /* Space found before colon – invalid label format */
        fprintf(stderr, "Error: invalid label format '%.*s'\n", (int)(colon - ptr + 1), ptr);
        return -1;
    }
    /* Extract the label name */
    size_t name_length = colon - ptr;
    if (name_length >= MAX_LABEL_LENGTH)
    {
        fprintf(stderr, "Error: label name exceeds the maximum length (max %d characters)\n", MAX_LABEL_LENGTH);
        return -1;
    }
    strncpy(label_out, ptr, name_length);
    label_out[name_length] = '\0';
    return 1;
}
