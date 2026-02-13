#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "instructions.h"
#include "symbol_table.h"
#include "writeFiles.h"

#define OPCODE_COUNT 16

/* Structure representing an operation from the table on page 28 */
typedef struct
{
    char *name;
    int opcode;
    int funct;
    int num_operands;
} OpcodeInfo;

/* Table containing supported operations */
static OpcodeInfo opcode_table[OPCODE_COUNT] = {
    {"mov", 0, 0, 2}, {"cmp", 1, 0, 2}, {"add", 2, 1, 2}, {"sub", 2, 2, 2}, {"lea", 4, 0, 2}, {"clr", 5, 1, 1}, {"not", 5, 2, 1}, {"inc", 5, 3, 1}, {"dec", 5, 4, 1}, {"jmp", 9, 1, 1}, {"bne", 9, 2, 1}, {"jsr", 9, 3, 1}, {"red", 12, 0, 1}, {"prn", 13, 0, 1}, {"rts", 14, 0, 0}, {"stop", 15, 0, 0}};

/* Detects the addressing method used by the operand */
AddressingMethod detect_addressing_method(const char *operand_str)
{
    if (!operand_str)
        return -1;
    if (operand_str[0] == '#')
        return IMMEDIATE;
    if (operand_str[0] == '&')
        return RELATIVE;
    if (strncmp(operand_str, "r", 1) == 0 && isdigit((unsigned char)operand_str[1]))
        return REGISTER;
    return DIRECT;
}

/* Calculates the number of words an instruction occupies */
int calculate_instruction_size(Instruction *inst)
{
    int size = 1;
    int i;
    for (i = 0; i < inst->num_operands; i++)
    {
        if (inst->operands[i].method == REGISTER &&
            inst->num_operands == 2 &&
            inst->operands[0].method == REGISTER &&
            inst->operands[1].method == REGISTER)
        {
            size += 1;
            break;
        }
        else
        {
            size += 1;
        }
    }
    return size;
}

/* Encodes the E/R/A field */
int get_era_bit(const char *label)
{
    Symbol *s;
    if (is_external(label))
        return 1;

    s = get_symbol(label);
    if (s && (s->type == SYMBOL_CODE || s->type == SYMBOL_DATA))
        return 2;
    return 4;
}

/* Creates a binary word */
BinaryWord create_word(unsigned int value)
{
    BinaryWord w;
    w.bits = value & 0xFFFFFF;
    return w;
}

/* Encodes an instruction into binary */
BinaryWord *encode_instruction(Instruction *inst, int *word_count)
{
    int size, ERA, opcode, funct, i, curr;
    unsigned int word;
    BinaryWord *words;
    Operand *op;
    Symbol *s;

    size = calculate_instruction_size(inst);
    *word_count = size;
    words = calloc(size, sizeof(BinaryWord));
    if (!words)
        return NULL;

    ERA = 4;
    word = 0;

    opcode = -1;
    funct = 0;
    for (i = 0; i < OPCODE_COUNT; i++)
    {
        if (strcmp(inst->opcode, opcode_table[i].name) == 0)
        {
            opcode = opcode_table[i].opcode;
            funct = opcode_table[i].funct;
            break;
        }
    }

    if (opcode == -1)
    {
        fprintf(stderr, "[Error] Line %d: Illegal operation: %s\n",
                inst->line_number, inst->opcode);
        free(words);
        return NULL;
    }

    inst->opcode_val = opcode;
    inst->funct_val = funct;

    word |= (opcode & 0x3F) << 18;
    if (inst->num_operands > 0)
    {
        word |= (inst->operands[0].method & 0x3) << 16;
        if (inst->num_operands == 2)
            word |= (inst->operands[1].method & 0x3) << 11;
    }

    if (inst->num_operands > 0 && inst->operands[0].method == REGISTER)
        word |= (inst->operands[0].value & 0x7) << 13;
    if (inst->num_operands == 2 && inst->operands[1].method == REGISTER)
        word |= (inst->operands[1].value & 0x7) << 8;

    word |= (funct & 0x1F) << 3;
    word |= ERA & 0x7;

    words[0] = create_word(word);

    curr = 1;
    for (i = 0; i < inst->num_operands; i++)
    {
        op = &inst->operands[i];
        ERA = 4;

        switch (op->method)
        {
        case IMMEDIATE:
            word = (unsigned int)(op->value & 0xFFFFFF);
            ERA = 4;
            break;
        case DIRECT:
            s = get_symbol(op->label); /* Variable declared outside block */
            if (!s)
            {
                fprintf(stderr, "[Error] Line %d: Undefined symbol: %s\n",
                        inst->line_number, op->label);
                free(words);
                return NULL;
            }
            word = (unsigned int)(s->address);
            ERA = get_era_bit(op->label);
            if (s->type == SYMBOL_EXTERN)
            {
                add_external_usage(op->label, 100 + curr); /* Add external usage */
            }
            break;
        case RELATIVE:
            s = get_symbol(op->label);
            if (!s)
            {
                fprintf(stderr, "[Error] Line %d: Undefined symbol: %s\n",
                        inst->line_number, op->label);
                free(words);
                return NULL;
            }
            word = (unsigned int)(s->address - inst->line_number);
            ERA = 4;
            break;
        case REGISTER:
            if (inst->num_operands == 2 && i == 1)
                continue;
            word = 0;
            word |= (op->value & 0x7) << 8;
            break;
        }

        word = (word << 3) | (ERA & 0x7);
        words[curr++] = create_word(word);
    }

    return words;
}

/* Checks if the name represents a valid instruction */
int is_instruction(const char *name)
{
    int i;
    for (i = 0; i < OPCODE_COUNT; i++)
    {
        if (strcmp(name, opcode_table[i].name) == 0)
        {
            return 1;
        }
    }
    return 0;
}
