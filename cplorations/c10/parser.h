/****************************************
 * C-ploration 10 for CS 271
 *
 * [NAME] Brock Berg
 * [TERM] FALL 2026
 *
 ****************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdint.h>
#include <hack.h>

#ifndef __PARSER_H__
#define __PARSER_H__

#define MAX_LINE_LENGTH 200
#define MAX_LABEL_LENGTH MAX_LINE_LENGTH - 2
#define MAX_HACK_ADDRESS INT16_MAX
#define MAX_INSTRUCTIONS MAX_HACK_ADDRESS

enum instr_type
{
    INVALID = -1,
    A_TYPE,
    C_TYPE,
};

typedef int16_t hack_addr;
typedef int16_t opcode;

typedef struct c_instruction
{
    opcode a : 1;
    opcode comp : 7;
    opcode dest : 4;
    opcode jump : 4;

} c_instruction;

typedef struct a_instruction
{
    union a_type
    {
        hack_addr address;
        char *label;
    } a_type;
    bool is_addr;

} a_instruction;

typedef struct instruction
{
    union inst_type
    {
        c_instruction C_inst;
        a_instruction A_inst;
    } inst_type;
    enum instr_type type;
} instruction;

/** function prototypes **/
bool is_Atype(const char *);
bool is_label(const char *);
bool is_Ctype(const char *);

bool parse_A_instruction(const char *line, a_instruction *instr);

char *strip(char *s);
char *extract_label(const char *line, char *label);

void parse_C_instruction(char *line, c_instruction *instr);
void add_predefined_symbols();
int parse(FILE * file, instruction *instructions);

#endif