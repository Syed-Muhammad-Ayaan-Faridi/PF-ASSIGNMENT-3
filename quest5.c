#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INIT_CAP 4
#define MAX_INPUT 1024  

typedef struct {
    char **lines;
    int size;
    int capacity;
} Buffer;

void memError() {
    printf("Memory allocation failed!\n");
    exit(1);
}

void ensureCapacity(Buffer *b) {
    if (b->size < b->capacity) return;

    b->capacity *= 2;

    b->lines = (char*)realloc(b->lines, b->capacity * sizeof(char));
    if (!b->lines) memError();
}

void shrinkToFit(Buffer *b) {
    b->lines = (char*)realloc(b->lines, b->size * sizeof(char));
    if (!b->lines && b->size > 0) memError();
    b->capacity = b->size;
}

void insertLine(Buffer *b, int index, const char *text) {
    if (index < 0 || index > b->size) return;

    ensureCapacity(b);

    memmove(&b->lines[index + 1], &b->lines[index],(b->size - index) * sizeof(char*));

    b->lines[index] = (char*)malloc(strlen(text) + 1);
    if (!b->lines[index]) memError();

    strcpy(b->lines[index], text);

    b->size++;
}

void deleteLine(Buffer *b, int index) {
    if (index < 0 || index >= b->size) return;

    free(b->lines[index]);

    memmove(&b->lines[index], &b->lines[index + 1],
            (b->size - index - 1) * sizeof(char*));

    b->size--;
}

void printAllLines(Buffer *b) {
    for (int i = 0; i < b->size; i++)
        printf("%d: %s", i, b->lines[i]);
}

void freeAll(Buffer *b) {
    for (int i = 0; i < b->size; i++)
        free(b->lines[i]);

    free(b->lines);
}

void saveToFile(Buffer *b, const char *fname) {
    FILE *f = fopen(fname, "w");
    if (!f) {
        printf("Cannot open file!\n");
        return;
    }

    for (int i = 0; i < b->size; i++)
        fprintf(f, "%s", b->lines[i]);

    fclose(f);
}

void loadFromFile(Buffer *b, const char *fname) {
    FILE *f = fopen(fname, "r");
    if (!f) {
        printf("Cannot open file!\n");
        return;
    }

    char temp[MAX_INPUT];

    while (fgets(temp, sizeof(temp), f))
        insertLine(b, b->size, temp);

    fclose(f);
}

int main() {
    Buffer b;
    b.size = 0;
    b.capacity = INIT_CAP;
    b.lines = (char*)malloc(b.capacity * sizeof(char));
    if (!b.lines) memError();

    char input[MAX_INPUT];
    int choice, index;

    while (1) {
        printf("\n1 Add line\n2 Insert line\n3 Delete line\n4 Print\n5 Shrink\n6 Save\n7 Load\n0 Exit\n> ");
        scanf("%d", &choice);
        getchar(); 

        if (choice == 0) break;

        if (choice == 1) {
            printf("Enter line: ");
            fgets(input, MAX_INPUT, stdin);
            insertLine(&b, b.size, input);
        }

        else if (choice == 2) {
            printf("Index: ");
            scanf("%d", &index);
            getchar();
            printf("Enter line: ");
            fgets(input, MAX_INPUT, stdin);
            insertLine(&b, index, input);
        }

        else if (choice == 3) {
            printf("Index: ");
            scanf("%d", &index);
            getchar();
            deleteLine(&b, index);
        }

        else if (choice == 4)
            printAllLines(&b);

        else if (choice == 5)
            shrinkToFit(&b);

        else if (choice == 6) {
            printf("File name: ");
            fgets(input, MAX_INPUT, stdin);
            input[strcspn(input, "\n")] = 0;
            saveToFile(&b, input);
        }

        else if (choice == 7) {
            printf("File name: ");
            fgets(input, MAX_INPUT, stdin);
            input[strcspn(input, "\n")] = 0;
            loadFromFile(&b, input);
        }
    }

    freeAll(&b);
    return 0;
}