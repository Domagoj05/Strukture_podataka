#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Stack* Position;

typedef struct Stack {
	int broj;
	Position next;
} stack;

// Prototipi
int Push(Position head, int num);
int Pop(Position head, int* popResult);
int Oslobodi(Position head);

int main() {
	stack head = { .broj = 0, .next = NULL };
	char buffer[1024] = { 0 };

	FILE* fp = fopen("postfix.txt", "r");
	if (fp == NULL) {
		printf("Greska pri otvaranju datoteke!\n");
		return -1;
	}

	// spremit u buffer
	fgets(buffer, 1024, fp);

	fclose(fp);

	char* p = buffer;
	int broj = 0;
	int procitano = 0;

	
	while (strlen(p) > 0) {
		if (sscanf(p, " %d %n", &broj, &procitano) == 1) {
			if (Push(&head, broj) != 0) {
				Oslobodi(&head);
				return -1;
			}
			p += procitano;
		}
		else {
			char znak;
			if (sscanf(p, " %c %n", &znak, &procitano) == 1) {
				int op1 = 0, op2 = 0;

				if (Pop(&head, &op2) != 0 || Pop(&head, &op1) != 0) {
					Oslobodi(&head);
					return -1;
				}

				int rez = 0;
				if (znak == '+') rez = op1 + op2;
				else if (znak == '-') rez = op1 - op2;
				else if (znak == '*') rez = op1 * op2;
				else if (znak == '/') {
					if (op2 == 0) {
						Oslobodi(&head);
						return -1;
					}
					rez = op1 / op2;
				}
				else {
					Oslobodi(&head);
					return -1;
				}

				Push(&head, rez);
				p += procitano;
			}
			else {
				break;
			}
		}
	}

	int konacniRezultat = 0;
	Pop(&head, &konacniRezultat);

	if (head.next != NULL) {
		Oslobodi(&head);
		return -1;
	}

	printf("Rezultat: %d\n", konacniRezultat);

	Oslobodi(&head);
	return 0;
}

int Push(Position head, int num) {
	Position novi = (Position)malloc(sizeof(stack));
	if (novi == NULL) {
		return -1;
	}
	novi->broj = num;
	novi->next = head->next;
	head->next = novi;

	return 0;
}

int Pop(Position head, int* popResult) {
	if (head->next == NULL) {
		return -1;
	}

	Position temp = head->next;
	*popResult = temp->broj;
	head->next = temp->next;

	free(temp);
	return 0;
}

int Oslobodi(Position head) {
	Position temp;
	while (head->next != NULL) {
		temp = head->next;
		head->next = temp->next;
		free(temp);
	}
	return 0;
}