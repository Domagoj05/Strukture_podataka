#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 64

typedef struct directory* dirPosition;
struct directory {
    char* name;
    dirPosition next;
    dirPosition subdirPosition;
};

typedef struct _stack* stackPos;
typedef struct _stack {
    dirPosition dirLevel;
    stackPos next;
} Stack;

void push(stackPos head, dirPosition dir)
{
    stackPos novi = (stackPos)malloc(sizeof(Stack));
    if (novi == NULL) {
        printf("Greska pri alokaciji!\n");
        exit(1);
    }
    novi->dirLevel = dir;
    novi->next = head->next;
    head->next = novi;
}

void pop(stackPos head)
{
    stackPos prvi = head->next;
    if (prvi == NULL)
        return;
    head->next = prvi->next;
    free(prvi);
}

dirPosition trenutni(stackPos head)
{
    return head->next->dirLevel;
}

void printPath(stackPos p)
{
    if (p == NULL)
        return;
    printPath(p->next);
    if (p->next != NULL)
        printf("\\");
    printf("%s", p->dirLevel->name);
}

dirPosition createDir(const char* name)
{
    dirPosition d = (dirPosition)malloc(sizeof(struct directory));
    if (d == NULL) {
        printf("Greska pri alokaciji!\n");
        exit(1);
    }
    d->name = (char*)malloc(strlen(name) + 1);
    if (d->name == NULL) {
        printf("Greska pri alokaciji!\n");
        exit(1);
    }
    strcpy(d->name, name);
    d->next = NULL;
    d->subdirPosition = NULL;
    return d;
}

dirPosition findSubDir(dirPosition current, const char* name)
{
    dirPosition p = current->subdirPosition;
    while (p != NULL) {
        if (strcmp(p->name, name) == 0)
            return p;
        p = p->next;
    }
    return NULL;
}

void md(dirPosition current, const char* name)
{
    dirPosition novi, p;

    if (findSubDir(current, name) != NULL) {
        printf("Direktorij s tim imenom vec postoji.\n");
        return;
    }

    novi = createDir(name);

    if (current->subdirPosition == NULL) {
        current->subdirPosition = novi;
    }
    else {
        p = current->subdirPosition;
        while (p->next != NULL)
            p = p->next;
        p->next = novi;
    }
}

void cd(stackPos stackHead, const char* name)
{
    dirPosition target = findSubDir(trenutni(stackHead), name);
    if (target == NULL) {
        printf("Sustav ne moze pronaci navedenu stazu.\n");
        return;
    }
    push(stackHead, target);
}

void cdBack(stackPos stackHead)
{
    if (stackHead->next->next == NULL) {
        printf("Vec ste u korijenskom direktoriju.\n");
        return;
    }
    pop(stackHead);
}

void printDir(dirPosition current)
{
    dirPosition currentSubDir = NULL;

    if (current->subdirPosition != NULL) {
        currentSubDir = current->subdirPosition;
        while (currentSubDir != NULL) {
            printf("  %s\n", currentSubDir->name);
            printDir(currentSubDir);
            currentSubDir = currentSubDir->next;
        }
    }
}

void freeDirs(dirPosition d)
{
    dirPosition sljedeci;
    while (d != NULL) {
        sljedeci = d->next;
        freeDirs(d->subdirPosition);
        free(d->name);
        free(d);
        d = sljedeci;
    }
}

int citaj_redak(char* buf, int size)
{
    if (fgets(buf, size, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

int main(void)
{
    struct directory head = { NULL, NULL, NULL };
    Stack stackHead = { NULL, NULL };
    char buf[MAX_NAME + 16];
    int izbor;

    head.next = createDir("C:");

    push(&stackHead, head.next);

    do {
        printf("\n");
        printPath(stackHead.next);
        printf(">\n");
        printf("--------------------------\n");
        printf("1 - md     (novi direktorij)\n");
        printf("2 - cd dir (udji u direktorij)\n");
        printf("3 - cd..   (nazad)\n");
        printf("4 - dir    (ispis sadrzaja)\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");

        if (!citaj_redak(buf, sizeof(buf)))
            break;
        izbor = atoi(buf);

        switch (izbor) {
        case 1:
            printf("Ime novog direktorija: ");
            if (!citaj_redak(buf, sizeof(buf)))
                break;
            if (buf[0] == '\0')
                printf("Ime ne smije biti prazno.\n");
            else
                md(trenutni(&stackHead), buf);
            break;
        case 2:
            printf("Ime direktorija: ");
            if (!citaj_redak(buf, sizeof(buf)))
                break;
            cd(&stackHead, buf);
            break;
        case 3:
            cdBack(&stackHead);
            break;
        case 4:
            printf("\n %s\n", trenutni(&stackHead)->name);
            printDir(trenutni(&stackHead));
            break;
        case 5:
            printf("Izlaz iz programa.\n");
            break;
        default:
            printf("Nepoznata opcija, pokusajte ponovno.\n");
        }
    } while (izbor != 5);

    freeDirs(head.next);
    while (stackHead.next != NULL)
        pop(&stackHead);

    return 0;
}