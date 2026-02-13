#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "instructions.h"
#include "symbol_table.h"
#include "second_pass.h"

/* Parses a single instruction line into an Instruction structure */
static int parse_instruction_line(const char *line, Instruction *inst, int line_number)
{
    char temp_line[256];
    char *token;

    memset(inst, 0, sizeof(*inst));
    inst->line_number = line_number;

    strncpy(temp_line, line, sizeof(temp_line));
    temp_line[sizeof(temp_line) - 1] = '\0';

    /* Removes label if it exists */
    char *colon = strchr(temp_line, ':');
    if (colon)
    {
        memmove(temp_line, colon + 1, strlen(colon + 1) + 1);
    }

    token = strtok(temp_line, " \t\n");
    if (!token)
        return 0;

    strncpy(inst->opcode, token, sizeof(inst->opcode) - 1);
    inst->opcode[sizeof(inst->opcode) - 1] = '\0';

    token = strtok(NULL, ", \t\n");
    if (token)
    {
        inst->operands[0].method = detect_addressing_method(token);
        strncpy(inst->operands[0].label, token, MAX_LABEL_LEN);
        inst->operands[0].label[MAX_LABEL_LEN - 1] = '\0';
        inst->num_operands++;
    }

    token = strtok(NULL, ", \t\n");
    if (token)
    {
        inst->operands[1].method = detect_addressing_method(token);
        strncpy(inst->operands[1].label, token, MAX_LABEL_LEN);
        inst->operands[1].label[MAX_LABEL_LEN - 1] = '\0';
        inst->num_operands++;
    }

    return 1;
}

/* Executes the second pass of the assembler */
int do_second_pass(const char *am_filename,
                   BinaryWord *code_img, int *code_size,
                   BinaryWord *data_img, int *data_size)
{
    FILE *fp;
    char line[256];
    int line_number = 1;
    Instruction inst;
    int words_count;
    BinaryWord *encoded;
    int i;
    char *p;

    fp = fopen(am_filename, "r");
    if (!fp)
    {
        fprintf(stderr, "[Error] Cannot open file: %s\n", am_filename);
        return 0;
    }

    *code_size = 0;
    *data_size = 0;

    while (fgets(line, sizeof(line), fp))
    {
        p = line;
        while (isspace((unsigned char)*p))
            p++;

        if (*p == '\0' || *p == '\n' || *p == ';')
        {
            line_number++;
            continue;
        }

        /* Skips directives */
        if (*p == '.' ||
            strstr(p, ".data") || strstr(p, ".string") ||
            strstr(p, ".extern") || strstr(p, ".entry") ||
            strstr(p, ".define") || strstr(p, ".dat"))
        {
            line_number++;
            continue;
        }

        if (!parse_instruction_line(p, &inst, line_number))
        {
            line_number++;
            continue;
        }

        words_count = 0;
        encoded = encode_instruction(&inst, &words_count);
        if (!encoded)
        {
            fclose(fp);
            return 0;
        }

        for (i = 0; i < words_count; i++)
        {
            code_img[*code_size + i] = encoded[i];
        }
        *code_size += words_count;
        free(encoded);

        line_number++;
    }

    fclose(fp);
    return 1;
}
