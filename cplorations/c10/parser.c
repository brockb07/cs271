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

bool is_Atype(const char *line)
{
	if (line[0] == '@')
	{
		return true;
	}
	return false;
}

bool is_label(const char *line)
{
	if (line[0] == '(' && line[strlen(line) - 1] == ')')
	{
		return true;
	}
	return false;
}

bool is_Ctype(const char *line)
{
	if (!is_Atype(line) && !is_label(line))
	{
		return true;
	}
	return false;
}

bool parse_A_instruction(const char *line, a_instruction *instr)
{
	char *s = malloc(strlen(line));
	strcpy(s, line + 1);

	char *s_end = NULL;
	long result = strtol(s, &s_end, 10);

	if (s == s_end)
	{
		instr->a_type.label = malloc(strlen(line));
		strcpy(instr->a_type.label, s);
		instr->is_addr = false;
	}
	else if (*s_end != 0)
	{
		return false;
	}
	else
	{
		instr->a_type.address = result;
		instr->is_addr = true;
	}
	return true;
}

/* Function: strip
 * -------------
 * remove whitespace and comments from a line
 *
 * s: the char* string to strip
 *
 * returns: the stripped char* string
 */
char *strip(char *s)
{

	char s_new[strlen(s) + 1];
	int i = 0;

	for (char *s2 = s; *s2; s2++)
	{
		if (*s2 == '/' && *(s2 + 1) == '/')
		{
			break;
		}
		else if (!isspace(*s2))
		{
			s_new[i++] = *s2;
		}
	}

	s_new[i] = '\0';
	strcpy(s, s_new);

	return s;
}

char *extract_label(const char *line, char *label)
{
	int i = 0;

	for (const char *s = line; *s; s++)
	{
		if (*s == '(' || *s == ')')
		{
			continue;
		}
		else
		{
			label[i] = *s;
			i++;
		}
	}
	label[i] = '\0';

	return label;
}

void parse_C_instruction(char *line, c_instruction *instr)
{
	char *temp = strtok(line, ";");
	char *jump = strtok(NULL, ";");
	char *dest = strtok(temp, "=");
	char *comp = strtok(NULL, "=");
	if (comp == NULL)
	{
		comp = dest;
		dest = NULL;
	}

	int a = (strchr(comp, 'M') != NULL) ? 1 : 0;

	instr->comp = str_to_compid(comp, &a);
	instr->dest = str_to_destid(dest);
	instr->jump = str_to_jumpid(jump);
	instr->a = a;
}

void add_predefined_symbols()
{
	for (int i = 0; i < NUM_PREDEFINED_SYMBOLS; i++)
	{
		predefined_symbol symbol = predefined_symbols[i];
		symtable_insert(symbol.name, symbol.address);
	}
};

/* Function: parse
 * -------------
 * iterate each line in the file and strip whitespace and comments.
 *
 * file: pointer to FILE to parse
 *
 * returns: nothing
 */
int parse(FILE *file, instruction *instructions)
{
	char line[MAX_LINE_LENGTH] = {0};
	unsigned int line_num = 0;
	unsigned int instr_num = 0;
	instruction instr;

	add_predefined_symbols();

	while (fgets(line, sizeof(line), file))
	{
		line_num++;
		if (instr_num > MAX_INSTRUCTIONS)
		{
			exit_program(EXIT_TOO_MANY_INSTRUCTIONS, MAX_INSTRUCTIONS + 1);
		}

		strip(line);
		if (!*line)
		{
			continue;
		}

		char inst_type = '\0';
		if (is_Atype(line))
		{
			inst_type = 'A';
			if (!parse_A_instruction(line, &instr.inst_type.A_inst))
			{
				exit_program(EXIT_INVALID_A_INSTR, line_num, line);
			}
			instr.type = A_TYPE;

			if (instr.inst_type.A_inst.is_addr)
			{
				printf("A: %d\n", instr.inst_type.A_inst.a_type.address);
			}
			else
			{
				printf("A: %s\n", instr.inst_type.A_inst.a_type.label);
			}
		}
		else if (is_label(line))
		{
			inst_type = 'L';
			char label[MAX_LABEL_LENGTH] = {0};
			strcpy(line, extract_label(line, label));

			if (!isalpha(*label))
			{
				exit_program(EXIT_INVALID_LABEL, line_num, label);
			}
			if (symtable_find(label) != NULL)
			{
				exit_program(EXIT_SYMBOL_ALREADY_EXISTS, line_num, label);
			}

			symtable_insert(label, instr_num);
			continue;
		}
		else if (is_Ctype(line))
		{
			inst_type = 'C';
			char temp_line[MAX_LINE_LENGTH] = {0};
			strcpy(temp_line, line);
			parse_C_instruction(temp_line, &instr.inst_type.C_inst);

			if (instr.inst_type.C_inst.comp == COMP_INVALID)
			{
				exit_program(EXIT_INVALID_C_COMP, line_num, line);
			}
			else if (instr.inst_type.C_inst.dest == DEST_INVALID)
			{
				exit_program(EXIT_INVALID_C_DEST, line_num, line);
			}
			else if (instr.inst_type.C_inst.jump == JMP_INVALID)
			{
				exit_program(EXIT_INVALID_C_JUMP, line_num, line);
			}
			instr.type = C_TYPE;

			printf("C: d=%d, c=%d, j=%d\n", instr.inst_type.C_inst.dest, instr.inst_type.C_inst.comp, instr.inst_type.C_inst.jump);
		}

		/*printf("%u: %c  %s\n", instr_num, inst_type, line);*/
		instructions[instr_num++] = instr;
	}

	return instr_num;
}