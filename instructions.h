/* instructions.h - Stage Two: Encoding commands into machine language */

#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include "symbol_table.h"

#define WORD_SIZE 24
#define MAX_OPERANDS 2

/* Operand addressing methods */
typedef enum
{
    IMMEDIATE = 0,
    DIRECT = 1,
    RELATIVE = 2,
    REGISTER = 3
} AddressingMethod;

/* Structure defining an operand */
typedef struct
{
    AddressingMethod method;
    int value;
    char label[MAX_LABEL_LEN];
} Operand;

/* Structure representing a binary word */
typedef struct
{
    unsigned int bits : WORD_SIZE;
} BinaryWord;

/* Structure representing an instruction */
typedef struct
{
    char opcode[5];
    int opcode_val;
    int funct_val;
    int num_operands;
    Operand operands[MAX_OPERANDS];
    int line_number;
} Instruction;

/* Function declarations */

/* Encodes an instruction into binary and calculates its word count */
BinaryWord *encode_instruction(Instruction *inst, int *word_count);

/* Detects the addressing method of the operand */
AddressingMethod detect_addressing_method(const char *operand_str);

/* Calculates the size (in words) of a given instruction */
int calculate_instruction_size(Instruction *inst);

#endif
