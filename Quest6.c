#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int studentID;
    char name[100];
    char batch[20];
    char membership[10];
    char regDate[11];
    char dob[11];
    char interest[10];
};

struct Student* students = NULL;
int studentCount = 0;
int capacity = 10;

void loadDatabase(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Starting new database\n");
        return;
    }
    
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    studentCount = size / sizeof(struct Student);
    capacity = studentCount + 10;
    students = (struct Student*)malloc(capacity * sizeof(struct Student));
    
    fread(students, sizeof(struct Student), studentCount, file);
    fclose(file);
    
    printf("Loaded %d students\n", studentCount);
}

void saveDatabase(const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Error saving\n");
        return;
    }
    fwrite(students, sizeof(struct Student), studentCount, file);
    fclose(file);
}

void addStudent(struct Student s, const char *filename) {
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].studentID == s.studentID) {
            printf("ID already exists\n");
            return;
        }
    }
    
    if (studentCount >= capacity) {
        capacity = capacity * 2;
        students = (struct Student*)realloc(students, capacity * sizeof(struct Student));
    }
    
    students[studentCount] = s;
    studentCount++;
    
    saveDatabase(filename);
    printf("Student added\n");
}

void updateStudent(int id) {
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].studentID == id) {
            printf("New batch: ");
            scanf("%s", students[i].batch);
            printf("New membership: ");
            scanf("%s", students[i].membership);
            printf("Updated\n");
            return;
        }
    }
    printf("Not found\n");
}

void deleteStudent(int id, const char *filename) {
    int i, j;
    for (i = 0; i < studentCount; i++) {
        if (students[i].studentID == id) {
            for (j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            saveDatabase(filename);
            printf("Deleted\n");
            return;
        }
    }
    printf("Not found\n");
}

void displayAll() {
    int i;
    printf("\nAll Students (%d)\n", studentCount);
    for (i = 0; i < studentCount; i++) {
        printf("ID: %d, Name: %s, Batch: %s, Membership: %s\n",students[i].studentID, students[i].name,students[i].batch, students[i].membership);
    }
}

void batchReport() {
    char batch[20];
    int i;
    printf("Enter batch: ");
    scanf("%s", batch);
    
    printf("\n%s Batch\n", batch);
    for (i = 0; i < studentCount; i++) {
        if (strcmp(students[i].batch, batch) == 0) {
            printf("ID: %d, Name: %s, Membership: %s\n",students[i].studentID, students[i].name,students[i].membership);
        }
    }
}

int main() {
    char filename[] = "members.dat";
    int choice;
    struct Student s;
    int id;
    
    students = (struct Student*)malloc(capacity * sizeof(struct Student));
    
    loadDatabase(filename);
    
    do {
        printf("\n1. Add student\n");
        printf("2. Update student\n");
        printf("3. Delete student\n");
        printf("4. View all\n");
        printf("5. Batch report\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("ID: ");
                scanf("%d", &s.studentID);
                printf("Name: ");
                scanf(" %[^\n]", s.name);
                printf("Batch: ");
                scanf("%s", s.batch);
                printf("Membership: ");
                scanf("%s", s.membership);
                printf("Reg date: ");
                scanf("%s", s.regDate);
                printf("DOB: ");
                scanf("%s", s.dob);
                printf("Interest: ");
                scanf("%s", s.interest);
                addStudent(s, filename);
                break;
                
            case 2:
                printf("ID to update: ");
                scanf("%d", &id);
                updateStudent(id);
                saveDatabase(filename);
                break;
                
            case 3:
                printf("ID to delete: ");
                scanf("%d", &id);
                deleteStudent(id, filename);
                break;
                
            case 4:
                displayAll();
                break;
                
            case 5:
                batchReport();
                break;
                
            case 6:
                saveDatabase(filename);
                printf("Goodbye\n");
                break;
                
            default:
                printf("Invalid\n");
        }
    } while(choice != 6);
    
    free(students);
    return 0;
}