#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INIT_CAP 5
#define NAME_LEN 50
#define BATCH_LEN 20
#define MEMBERSHIP_LEN 20

typedef struct {
    int id;
    char name[NAME_LEN];
    char batch[BATCH_LEN];
    char membership[MEMBERSHIP_LEN];
} Student;

typedef struct {
    Student *list;
    size_t count;
    size_t capacity;
} StudentDB;


void memError(const char *msg) {
    fprintf(stderr, "Memory allocation failed: %s\n", msg);
    exit(EXIT_FAILURE);
}


void initDB(StudentDB *db) {
    db->count = 0;
    db->capacity = INIT_CAP;
    db->list = malloc(db->capacity * sizeof(Student));
    if (!db->list) memError("initDB");
}


void expandDB(StudentDB *db) {
    if (db->count < db->capacity) return;
    db->capacity *= 2;
    Student *tmp = realloc(db->list, db->capacity * sizeof(Student));
    if (!tmp) memError("expandDB");
    db->list = tmp;
}


int findStudentByID(StudentDB *db, int id) {
    for (size_t i = 0; i < db->count; ++i) {
        if (db->list[i].id == id) return (int)i;
    }
    return -1;
}


void loadDB(StudentDB *db, const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return; 

    Student s;
    while (fread(&s, sizeof(Student), 1, f)) {
        expandDB(db);
        db->list[db->count++] = s;
    }
    fclose(f);
}


void saveDB(StudentDB *db, const char *filename) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        printf("Error opening file for writing.\n");
        return;
    }
    fwrite(db->list, sizeof(Student), db->count, f);
    fclose(f);
}

void addStudent(StudentDB *db, const char *filename) {
    Student s;
    printf("Enter student ID: ");
    scanf("%d", &s.id);

    if (findStudentByID(db, s.id) != -1) {
        printf("Student ID already exists.\n");
        return;
    }

    printf("Enter name: ");
    scanf(" %[^\n]s", s.name);
    printf("Enter batch: ");
    scanf(" %[^\n]s", s.batch);
    printf("Enter membership: ");
    scanf(" %[^\n]s", s.membership);

    expandDB(db);
    db->list[db->count++] = s;

    FILE *f = fopen(filename, "ab");
    if (f) {
        fwrite(&s, sizeof(Student), 1, f);
        fclose(f);
    }
    printf("Student added successfully.\n");
}


void updateStudent(StudentDB *db, const char *filename) {
    int id;
    printf("Enter student ID to update: ");
    scanf("%d", &id);
    int idx = findStudentByID(db, id);
    if (idx == -1) { printf("Student not found.\n"); return; }

    printf("Enter new batch (current: %s): ", db->list[idx].batch);
    scanf(" %[^\n]s", db->list[idx].batch);
    printf("Enter new membership (current: %s): ", db->list[idx].membership);
    scanf(" %[^\n]s", db->list[idx].membership);

    saveDB(db, filename);
    printf("Student updated successfully.\n");
}


void deleteStudent(StudentDB *db, const char *filename) {
    int id;
    printf("Enter student ID to delete: ");
    scanf("%d", &id);
    int idx = findStudentByID(db, id);
    if (idx == -1) { printf("Student not found.\n"); return; }

    for (size_t i = idx; i < db->count - 1; ++i) {
        db->list[i] = db->list[i + 1];
    }
    db->count--;

    saveDB(db, filename);
    printf("Student deleted successfully.\n");
}


void displayAll(StudentDB *db) {
    if (db->count == 0) { printf("No student records found.\n"); return; }
    printf("\nID\tName\tBatch\tMembership\n");
    printf("----------------------------------------\n");
    for (size_t i = 0; i < db->count; ++i) {
        printf("%d\t%s\t%s\t%s\n",
               db->list[i].id,
               db->list[i].name,
               db->list[i].batch,
               db->list[i].membership);
    }
}


void displayByBatch(StudentDB *db) {
    char batch[BATCH_LEN];
    printf("Enter batch: ");
    scanf(" %[^\n]s", batch);
    printf("\nStudents in batch %s:\n", batch);
    printf("ID\tName\tMembership\n");
    printf("----------------------------\n");
    for (size_t i = 0; i < db->count; ++i) {
        if (strcmp(db->list[i].batch, batch) == 0) {
            printf("%d\t%s\t%s\n",
                   db->list[i].id,
                   db->list[i].name,
                   db->list[i].membership);
        }
    }
}


void menu(StudentDB *db, const char *filename) {
    int choice;
    do {
        printf("\n--- Student Database ---\n");
        printf("1. Add student\n");
        printf("2. Update student\n");
        printf("3. Delete student\n");
        printf("4. View all students\n");
        printf("5. View batch report\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(db, filename); break;
            case 2: updateStudent(db, filename); break;
            case 3: deleteStudent(db, filename); break;
            case 4: displayAll(db); break;
            case 5: displayByBatch(db); break;
            case 6: saveDB(db, filename); printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 6);
}

int main() {
    StudentDB db;
    const char *filename = "students.bin";
    initDB(&db);
    loadDB(&db, filename);
    menu(&db, filename);
    free(db.list);
    return 0;
}