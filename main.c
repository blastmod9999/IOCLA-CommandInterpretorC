#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Elimina Enter dupa fiecare comanda
void enter_del(char *str)
{
	char *p = strchr(str, '\n');
	if (p) {
		*p = '\0';
	}
}

int logical(char *command)
{
	char var, vr2, var3, op;
	int value;
	//folosim sscanf pentru a verifica daca se citeste cu exactitate ce dorim
	//si o distribuim in functie de
	//tipul de comanda %c = %c %c %d || %c = %c %c %c;
	if (sscanf(command, "%c = %c %c %d;", &var, &vr2, &op, &value) == 4) {
		if (op == '&')
			printf("AND e%cx, %d\n", var, value);
		else if (op == '|')
			printf("OR e%cx, %d\n", var, value);
		else if (op == '^')
			printf("XOR e%cx, %d\n", var, value);
	} else if (sscanf(command, "%c = %c %c %c;", &var, &vr2, &op, &var3) == 4) {
		if (op == '&')
			printf("AND e%cx, e%cx\n", var, var3);
		else if (op == '|')
			printf("OR e%cx, e%cx\n", var, var3);
		else if (op == '^')
			printf("XOR e%cx, e%cx\n", var, var3);
	}
	return 1;
}

int direct(char *command)
{
	char var, vr2;
	int value;

	int ok = 0;

	if (sscanf(command, "%c = %c >> %d;", &var, &vr2, &value) == 3) {
		printf("SHR e%cx, %d\n", var, value);
		ok = 1;
	} else if (sscanf(command, "%c = %c << %d;", &var, &vr2, &value) == 3) {
		printf("SHL e%cx, %d\n", var, value);
		ok = 1;
	} else if (sscanf(command, "%c = %d;", &var, &value) == 2) {
		printf("MOV e%cx, %d\n", var, value);
		ok = 1;
	} else if (sscanf(command, "%c = %c;", &var, &vr2) == 2) {
		printf("MOV e%cx, e%cx\n", var, vr2);
		ok = 1;
	}

	return ok;
}

int algebric(char *command)
{
	char var, vr2, var3, op;
	int value;

	if (sscanf(command, "%c = %c %c %d;", &var, &vr2, &op, &value) == 4) {
		if (op == '+')
			printf("ADD e%cx, %d\n", var, value);
		else if (op == '-')
			printf("SUB e%cx, %d\n", var, value);
	} else if (sscanf(command, "%c = %c %c %c;", &var, &vr2, &op, &var3) == 4) {
		if (op == '+')
			printf("ADD e%cx, e%cx\n", var, var3);
		else if (op == '-')
			printf("SUB e%cx, e%cx\n", var, var3);
	}
	return 1;
}

int multiply(char *command)
{
	char var, vr2, var3, op;
	int value;

	if (sscanf(command, "%c = %c %c %d;", &var, &vr2, &op, &value) == 4) {
		if (op == '*') {
			if (vr2 == 'a') {
				printf("MUL %d\n", value);
				return 1;
			}
			printf("MOV eax, e%cx\n", var);
			printf("MUL %d\n", value);
			printf("MOV e%cx, eax\n", var);
		} else if (op == '/') {
			if (value == 0) {
				printf("Error\n");
				return -1;
			}
			printf("MOV eax, e%cx\n", var);
			printf("DIV %d\n", value);
			printf("MOV e%cx, eax\n", var);
		}
	} else if (sscanf(command, "%c = %c %c %c;", &var, &vr2, &op, &var3) == 4) {
		if (op == '*') {
			printf("MOV eax, e%cx\n", var);
			printf("MUL e%cx\n", var3);
			printf("MOV e%cx, eax\n", var);
		} else if (op == '/') {
			printf("MOV eax, e%cx\n", var);
			printf("DIV e%cx\n", var3);
			printf("MOV e%cx, eax\n", var);
		}
	}
	return 1;
}

//Functia care distribuie comenzile in functie de tipul acestora
//si le trimite la functiile necesare petru transpiler
int commands(char *command)
{
	int ok = 0;
	enter_del(command);
	if (strchr(command, '&') || strchr(command, '|') || strchr(command, '^'))
		ok = logical(command);
	else if (strchr(command, '+') || strchr(command, '-'))
		ok = algebric(command);
	else if (strchr(command, '*') || strchr(command, '/'))
		ok = multiply(command);
	else
		ok = direct(command);

	return ok;
}

void if_command(char *command)
{
	char var, op[2];
	int value = 0;
	enter_del(command);

	if (sscanf(command, "\nif (%c %s %d) {", &var, op, &value) == 3)
	{
		printf("CMP e%cx, %d\n", var, value);
		if (op[0] == '>' && op[1] == '=')
			printf("JL end_label\n");
		else if (op[0] == '<' && op[1] == '=')
			printf("JG end_label\n");
		else if (op[0] == '=' && op[1] == '=')
			printf("JNE end_label\n");
		else if (op[0] == '>')
			printf("JLE end_label\n");
		else if (op[0] == '<')
			printf("JGE end_label\n");
		else
			printf("Error\n");
	}

	while (fgets(command, 50, stdin) != 0) {
		if (strcmp(command, "}\n") == 0) {
			printf("end_label:\n");
			break;
		}
		//Eliminam indentarea comenzii si tratam comenzile
		//precum le tratam pe cele dinafara for/while/if
		commands(command + 1);
	}
}

void while_command(char *command)
{
	char var, op[2];
	int value = 0;
	enter_del(command);

	if (sscanf(command, "while (%c %s %d) {", &var, op, &value) == 3)
	{
		printf("start_loop:\n");
		printf("CMP e%cx, %d\n", var, value);
		if (op[0] == '>' && op[1] == '=')
			printf("JL end_label\n");
		else if (op[0] == '<' && op[1] == '=')
			printf("JG end_label\n");
		else if (op[0] == '=' && op[1] == '=')
			printf("JNE end_label\n");
		else if (op[0] == '>')
			printf("JLE end_label\n");
		else if (op[0] == '<')
			printf("JGE end_label\n");
		else
			printf("Error\n");
	}

	while (fgets(command, 50, stdin) != 0) {
		if (strcmp(command, "}\n") == 0) {
			printf("JMP start_loop\n");
			printf("end_label:\n");
			break;
		}
		//Eliminam indentarea comenzii si tratam comenzile
		//precum le tratam pe cele dinafara for/while/if
		commands(command + 1);
	}
}

void for_command(char *command)
{
	char var, op[2];
	int value = 0;
	enter_del(command);
	if (sscanf(command, "for (%c = 0; %c %s %d; %c = %c + 1) {",
			   &var, &var, op, &value, &var, &var) == 6) {
		printf("MOV e%cx, 0\n", var);
		printf("start_loop:\n");
		printf("CMP e%cx, %d\n", var, value);
		if (op[0] == '>' && op[1] == '=')
			printf("JL end_label\n");
		else if (op[0] == '<' && op[1] == '=')
			printf("JG end_label\n");
		else if (op[0] == '=' && op[1] == '=')
			printf("JNE end_label\n");
		else if (op[0] == '>')
			printf("JLE end_label\n");
		else if (op[0] == '<')
			printf("JGE end_label\n");
		else
			printf("Error\n");
	}

	while (fgets(command, 50, stdin) != 0) {
		if (strcmp(command, "}\n") == 0) {
			printf("ADD e%cx, 1\n", var);
			printf("JMP start_loop\n");
			printf("end_loop:\n");
			break;
		}
		//Eliminam indentarea comenzii si tratam comenzile
		//precum le tratam pe cele dinafara for/while/if
		commands(command + 1);
	}
}

int main(void)
{
	char *command;
	command = malloc(50 * sizeof(char));
	if (!command)
		printf("malloc failed");

	while (fgets(command, 50, stdin) != 0) {
		commands(command);
		if (strstr(command, "while") != 0)
			while_command(command);
		else if (strstr(command, "for") != 0)
			for_command(command);
		else if (strstr(command, "if") != 0)
			if_command(command);
	}

	free(command);
	return 0;
}
