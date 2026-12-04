/****************************************
 * C-ploration 10 for CS 271
 *
 * [NAME] Brock Berg
 * [TERM] FALL 2026
 *
 ****************************************/
#include "parser.h"
#include "symtable.h"
#include "error.h"
#include "hack.h"

#define MAX_INSTRUCTION_COUNT 30000

int main(int argc, const char *argv[])
{
	instruction *instructions = malloc(MAX_INSTRUCTION_COUNT * sizeof(instruction));

	if (argc != 2)
	{
		exit_program(EXIT_INCORRECT_ARGUMENTS, argv[0]);
	}

	FILE *fin = fopen(argv[1], "r");
	if (fin == NULL)
	{
		exit_program(EXIT_CANNOT_OPEN_FILE, argv[1]);
	}

	int num_instructions = parse(fin, instructions);
	
	/*symtable_print_labels();*/
	fclose(fin);
	free(instructions);
}
