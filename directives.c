#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "directives.h"
#include "symbol_table.h"

#define MAX_LABEL_LENGTH 31

int data_image[MAX_DATA_IMAGE];
int DC = 0;

/* Process the .data directive */
void process_data(const char *params)
{
    if (!params)
        return;
    char *p = strdup(params);
    if (!p)
    {
        fprintf(stderr, "Error: memory allocation failed in .data processing\n");
        return;
    }
    char *token = strtok(p, ",");
    while (token)
    {
        while (*token && isspace((unsigned char)*token))
        {
            token++;
        }
        if (*token == '\0')
        {
            token = strtok(NULL, ",");
            continue;
        }
        char *endptr;
        long value = strtol(token, &endptr, 10);
        if (*endptr != '\0' && !isspace((unsigned char)*endptr))
        {
            fprintf(stderr, "Error: invalid number '%s' in .data directive\n", token);
        }
        else
        {
            data_image[DC++] = (int)value;
        }
        token = strtok(NULL, ",");
    }
    free(p);
}

/* Process the .string directive */
void process_string(const char *params)
{
    if (!params)
        return;
    const char *start = params;
    while (*start && isspace((unsigned char)*start))
    {
        start++;
    }
    if (*start != '"')
    {
        fprintf(stderr, "Error: .string directive missing opening quote\n");
        return;
    }
    start++;
    const char *end_quote = strrchr(start, '"');
    if (!end_quote)
    {
        fprintf(stderr, "Error: .string directive missing closing quote\n");
        return;
    }
    const char *c;
    for (c = start; c < end_quote; c++)
    {
        data_image[DC++] = (unsigned char)*c;
    }
    data_image[DC++] = 0;
}

/* Process the .extern directive */
void process_extern(const char *params)
{
    if (!params)
        return;
    char name[MAX_LABEL_LENGTH];
    while (*params && isspace((unsigned char)*params))
    {
        params++;
    }
    sscanf(params, "%30s", name);
    if (strlen(name) == 0)
    {
        fprintf(stderr, "Error: .extern directive missing symbol name\n");
        return;
    }
    symbol_table_add(name, 0, SYMBOL_EXTERN);
}

/* Process the .entry directive */
void process_entry(const char *params)
{
    if (!params)
        return;
    char name[MAX_LABEL_LENGTH];
    while (*params && isspace((unsigned char)*params))
    {
        params++;
    }
    sscanf(params, "%30s", name);
    if (strlen(name) == 0)
    {
        fprintf(stderr, "Error: .entry directive missing symbol name\n");
        return;
    }
    mark_symbol_as_entry(name);
}
