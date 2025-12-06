#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define CREDENTIAL_FILE "credentials.txt"
#define TEMP_FILE "temp.txt"

char currentUserRole[32];
char currentUser[64];
char currentUserPass[64]; // keep entered password for display (assignment style)

// forward declarations
int loginSystem(void);
void mainmenu(void);
void adminMenu(void);
void staffMenu(void);
void guestMenu(void);

void addStudent(void);
void viewStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

static void strip_newline(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n-1] == '\n') s[n-1] = '\0';
}

int main(void) {
    if (loginSystem()) {
        mainmenu();
    } else {
        printf("Login failed. Exiting program.\n");
    }
    return 0;
}

/*
Expected credentials.txt lines format:
username password ROLE
example:
admin admin123 ADMIN
staff staff123 STAFF
guest guest123 GUEST
*/
int loginSystem(void) {
    char username[64];
    char password[64];

    printf("===== Login =====\n");
    printf("Enter username: ");
    if (scanf("%63s", username) != 1) return 0;
    printf("Enter password: ");
    if (scanf("%63s", password) != 1) return 0;

    // Save entered values for display
    strncpy(currentUser, username, sizeof(currentUser)-1);
    currentUser[sizeof(currentUser)-1] = '\0';
    strncpy(currentUserPass, password, sizeof(currentUserPass)-1);
    currentUserPass[sizeof(currentUserPass)-1] = '\0';

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) {
        printf("Error: %s not found. Create credentials file with one user per line.\n", CREDENTIAL_FILE);
        return 0;
    }

    char line[256];
    int ok = 0;
    while (fgets(line, sizeof(line), fp)) {
        strip_newline(line);
        if (line[0] == '\0') continue;
        // parse: username password ROLE
        char fileuser[64], filepass[64], filerole[32];
        int scanned = sscanf(line, "%63s %63s %31s", fileuser, filepass, filerole);
        if (scanned == 3) {
            if (strcmp(username, fileuser) == 0 && strcmp(password, filepass) == 0) {
                strncpy(currentUserRole, filerole, sizeof(currentUserRole)-1);
                currentUserRole[sizeof(currentUserRole)-1] = '\0';
                ok = 1;
                break;
            }
        }
    }
    fclose(fp);

    if (ok) {
        // Print header like the image (assignment style)
        printf("\n===== Login =====\n");
        printf("Username: %s\n", currentUser);
        printf("Password: %s\n", currentUserPass);
        printf("\n===== %s MENU =====\n", strcmp(currentUserRole, "") ? currentUserRole : "USER");
        return 1;
    }
    return 0;
}

void mainmenu(void) {
    if (strcmp(currentUserRole, "ADMIN") == 0) {
        adminMenu();
    } else if (strcmp(currentUserRole, "STAFF") == 0) {
        staffMenu();
    } else {
        guestMenu();
    }
}

void staffMenu(void) {
    int ch;
    do {
        printf("1. View Students\n2. Search Student\n3. Logout\nEnter choice: ");
        if (scanf("%d", &ch) != 1) { while (getchar()!='\n'); continue; }
        switch (ch) {
            case 1: viewStudents(); break;
            case 2: searchStudent(); break;
            case 3: printf("Logging out...\n"); return;
            default: printf("Invalid choice.\n");
        }
    } while (1);
}

void guestMenu(void) {
    printf("Guest Menu: read-only access\n");
    viewStudents();
    printf("Returning...\n");
}

/* ADMIN MENU - full CRUD */
void adminMenu(void) {
    int choice;
    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) { while (getchar()!='\n'); continue; }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Logging out...\n"); return;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (1);
}

/* Student file format: one record per line:
   roll|name|marks
   example:
   101|Shashank Kumar|85.50
*/

void addStudent(void) {
    int roll;
    char name[128];
    float marks;

    printf("\nEnter Roll No: ");
    if (scanf("%d", &roll) != 1) { while (getchar()!='\n'); printf("Invalid roll.\n"); return; }

    // consume newline before fgets
    while (getchar() != '\n');

    printf("Enter Name: ");
    if (!fgets(name, sizeof(name), stdin)) return;
    strip_newline(name);
    if (strlen(name) == 0) { printf("Name cannot be empty.\n"); return; }

    printf("Enter Marks: ");
    if (scanf("%f", &marks) != 1) { while (getchar()!='\n'); printf("Invalid marks.\n"); return; }

    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) {
        printf("Error opening %s for append.\n", STUDENT_FILE);
        return;
    }
    fprintf(fp, "%d|%s|%.2f\n", roll, name, marks);
    fclose(fp);
    printf("Student added successfully.\n");
}

void viewStudents(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student file found (%s). Add students first.\n", STUDENT_FILE);
        return;
    }
    char line[512];
    printf("\n=== Student Records ===\n");
    printf("Roll\tName\t\tMarks\n");
    printf("----\t----\t\t-----\n");
    while (fgets(line, sizeof(line), fp)) {
        strip_newline(line);
        if (line[0] == '\0') continue;
        char *token;
        int roll;
        char name[256];
        float marks;

        // parse: roll|name|marks
        token = strtok(line, "|");
        if (!token) continue;
        roll = atoi(token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(name, token, sizeof(name)-1);
        name[sizeof(name)-1] = '\0';

        token = strtok(NULL, "|");
        if (!token) continue;
        marks = atof(token);

        printf("%d\t%-16s\t%.2f\n", roll, name, marks);
    }
    fclose(fp);
}

void searchStudent(void) {
    int rollToFind;
    printf("\nEnter Roll No to search: ");
    if (scanf("%d", &rollToFind) != 1) { while (getchar()!='\n'); printf("Invalid roll.\n"); return; }

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) {
        printf("No student file found.\n");
        return;
    }
    char line[512];
    int found = 0;
    while (fgets(line, sizeof(line), fp)) {
        strip_newline(line);
        if (line[0] == '\0') continue;
        char *token = strtok(line, "|");
        if (!token) continue;
        int roll = atoi(token);
        if (roll != rollToFind) continue;
        token = strtok(NULL, "|");
        if (!token) continue;
        char name[256]; strncpy(name, token, sizeof(name)-1); name[sizeof(name)-1]='\0';
        token = strtok(NULL, "|");
        float marks = token ? atof(token) : 0.0f;
        printf("Student Found: %d | %s | %.2f\n", roll, name, marks);
        found = 1;
        break;
    }
    fclose(fp);
    if (!found) printf("Student with Roll No %d not found.\n", rollToFind);
}

void updateStudent(void) {
    int rollToUpdate;
    printf("\nEnter Roll No to update: ");
    if (scanf("%d", &rollToUpdate) != 1) { while (getchar()!='\n'); printf("Invalid roll.\n"); return; }

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) { printf("No student file found.\n"); return; }
    FILE *tmp = fopen(TEMP_FILE, "w");
    if (!tmp) { fclose(fp); printf("Error creating temp file.\n"); return; }

    char line[512];
    int found = 0;
    while (fgets(line, sizeof(line), fp)) {
        strip_newline(line);
        if (line[0] == '\0') continue;
        char copy[512];
        strncpy(copy, line, sizeof(copy)-1); copy[sizeof(copy)-1]=0;
        char *token = strtok(copy, "|");
        if (!token) continue;
        int roll = atoi(token);

        if (roll == rollToUpdate) {
            // show current and ask for new
            char *nameTok = strtok(NULL, "|");
            char *marksTok = strtok(NULL, "|");
            printf("Current Record: %d | %s | %s\n", roll, nameTok ? nameTok : "", marksTok ? marksTok : "");
            // read new name and marks
            while (getchar() != '\n'); // flush
            char newName[256];
            printf("Enter New Name: ");
            if (!fgets(newName, sizeof(newName), stdin)) { strcpy(newName, ""); }
            strip_newline(newName);
            if (strlen(newName) == 0) strncpy(newName, nameTok ? nameTok : "", sizeof(newName)-1);

            float newMarks;
            printf("Enter New Marks: ");
            if (scanf("%f", &newMarks) != 1) { newMarks = marksTok ? atof(marksTok) : 0.0f; while (getchar()!='\n'); }

            fprintf(tmp, "%d|%s|%.2f\n", roll, newName, newMarks);
            found = 1;
        } else {
            fprintf(tmp, "%s\n", line);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (!found) {
        remove(TEMP_FILE);
        printf("Student with Roll No %d not found.\n", rollToUpdate);
        return;
    }

    remove(STUDENT_FILE);
    rename(TEMP_FILE, STUDENT_FILE);
    printf("Student updated successfully.\n");
}

void deleteStudent(void) {
    int rollToDelete;
    printf("\nEnter Roll No to delete: ");
    if (scanf("%d", &rollToDelete) != 1) { while (getchar()!='\n'); printf("Invalid roll.\n"); return; }

    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) { printf("No student file found.\n"); return; }
    FILE *tmp = fopen(TEMP_FILE, "w");
    if (!tmp) { fclose(fp); printf("Error creating temp file.\n"); return; }

    char line[512];
    int found = 0;
    while (fgets(line, sizeof(line), fp)) {
        strip_newline(line);
        if (line[0] == '\0') continue;
        char copy[512];
        strncpy(copy, line, sizeof(copy)-1); copy[sizeof(copy)-1]=0;
        char *token = strtok(copy, "|");
        if (!token) continue;
        int roll = atoi(token);
        if (roll == rollToDelete) {
            // skip (delete)
            found = 1;
            printf("Student Deleted: %s\n", line); // line still original form
        } else {
            fprintf(tmp, "%s\n", line);
        }
    }

    fclose(fp);
    fclose(tmp);

    if (!found) {
        remove(TEMP_FILE);
        printf("Student with Roll No %d not found.\n", rollToDelete);
        return;
    }

    remove(STUDENT_FILE);
    rename(TEMP_FILE, STUDENT_FILE);
    printf("Student deleted successfully.\n");
}
