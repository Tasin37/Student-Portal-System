// Student Portal System with Role-Based Registration and Login
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX 100

char currentUser[MAX];

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause() {
    printf("\nPress Enter to continue...");
    while (getchar() != '\n');
    getchar();
}

void SignUp() {
    clearScreen();
    printf("\n------ Sign Up ------\n");
    printf("Select Role:\n1. Student\n2. Teacher\n3. Admin\nChoice: ");
    int role;
    scanf("%d", &role);
    getchar();

    char name[MAX], id[MAX], password[MAX];
    printf("Enter Name: ");
    fgets(name, MAX, stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter ID: ");
    fgets(id, MAX, stdin);
    id[strcspn(id, "\n")] = 0;

    printf("Enter Password: ");
    fgets(password, MAX, stdin);
    password[strcspn(password, "\n")] = 0;

    char *filename;
    if (role == 1) filename = "StudentPortal.txt";
    else if (role == 2) filename = "TeacherPortal.txt";
    else if (role == 3) filename = "AdminPortal.txt";
    else {
        printf("Invalid role selected.\n");
        pause();
        return;
    }

    FILE *file = fopen(filename, "a");
    if (!file) {
        perror("Error opening file");
        return;
    }
    fprintf(file, "%s,%s,%s\n", name, id, password);
    fclose(file);
    printf("Registration successful!\n");
    pause();
}

bool authenticate(const char *filename, const char *id, const char *pass) {
    FILE *file = fopen(filename, "r");
    if (!file) return false;
    char line[MAX];
    while (fgets(line, sizeof(line), file)) {
        char *tokens[3];
        int i = 0;
        char *token = strtok(line, ",\n");
        while (token && i < 3) {
            tokens[i++] = token;
            token = strtok(NULL, ",\n");
        }
        if (i == 3 && strcmp(tokens[1], id) == 0 && strcmp(tokens[2], pass) == 0) {
            strcpy(currentUser, id);
            fclose(file);
            return true;
        }
    }
    fclose(file);
    return false;
}

void changePassword(const char *filename) {
    char newPass[MAX];
    printf("Enter new password: ");
    fgets(newPass, MAX, stdin);
    newPass[strcspn(newPass, "\n")] = 0;

    FILE *file = fopen(filename, "r");
    FILE *temp = fopen("temp.txt", "w");
    if (!file || !temp) {
        perror("Error updating password");
        return;
    }
    char line[MAX];
    while (fgets(line, sizeof(line), file)) {
        char *tokens[3];
        char tempLine[MAX];
        strcpy(tempLine, line);
        int i = 0;
        char *token = strtok(tempLine, ",\n");
        while (token && i < 3) {
            tokens[i++] = token;
            token = strtok(NULL, ",\n");
        }
        if (i == 3 && strcmp(tokens[1], currentUser) == 0) {
            fprintf(temp, "%s,%s,%s\n", tokens[0], tokens[1], newPass);
        } else {
            fputs(line, temp);
        }
    }
    fclose(file);
    fclose(temp);
    remove(filename);
    rename("temp.txt", filename);
    printf("Password updated successfully!\n");
    pause();
}

void inputResults() {
    char studentId[MAX], subject[MAX], grade[MAX];
    clearScreen();
    printf("\n--- Input Student Result ---\n");

    printf("Enter Student ID: ");
    fgets(studentId, MAX, stdin);
    studentId[strcspn(studentId, "\n")] = 0;

    printf("Enter Subject: ");
    fgets(subject, MAX, stdin);
    subject[strcspn(subject, "\n")] = 0;

    printf("Enter Grade: ");
    fgets(grade, MAX, stdin);
    grade[strcspn(grade, "\n")] = 0;

    FILE *file = fopen("Results.txt", "a");
    if (!file) {
        perror("Error saving result");
        pause();
        return;
    }
    fprintf(file, "%s,%s,%s\n", studentId, subject, grade);
    fclose(file);
    printf("Result recorded successfully!\n");
    pause();
}

void postAnnouncement() {
    char announcement[MAX];
    clearScreen();
    printf("\n--- Post Announcement ---\n");
    printf("Enter announcement: ");
    fgets(announcement, MAX, stdin);
    announcement[strcspn(announcement, "\n")] = 0;

    FILE *file = fopen("Announcements.txt", "a");
    if (!file) {
        perror("Error posting announcement");
        pause();
        return;
    }
    fprintf(file, "%s: %s\n", currentUser, announcement);
    fclose(file);
    printf("Announcement posted successfully!\n");
    pause();
}

void seeAnnouncements() {
    clearScreen();
    printf("\n--- Announcements ---\n");
    FILE *file = fopen("Announcements.txt", "r");
    if (!file) {
        printf("No announcements available.\n");
    } else {
        char line[MAX];
        while (fgets(line, sizeof(line), file)) {
            printf("%s", line);
        }
        fclose(file);
    }
    pause();
}

void viewResults() {
    clearScreen();
    printf("\n--- View Results ---\n");
    FILE *file = fopen("Results.txt", "r");
    if (!file) {
        printf("No results available.\n");
        pause();
        return;
    }
    char line[MAX];
    bool found = false;
    while (fgets(line, sizeof(line), file)) {
        char *tokens[3];
        int i = 0;
        char *token = strtok(line, ",\n");
        while (token && i < 3) {
            tokens[i++] = token;
            token = strtok(NULL, ",\n");
        }
        if (i == 3 && strcmp(tokens[0], currentUser) == 0) {
            printf("Subject: %s | Grade: %s\n", tokens[1], tokens[2]);
            found = true;
        }
    }
    fclose(file);
    if (!found) printf("No results found for your ID.\n");
    pause();
}

void viewAllUsers() {
    const char *files[] = {"StudentPortal.txt", "TeacherPortal.txt", "AdminPortal.txt"};
    const char *roles[] = {"Student", "Teacher", "Admin"};

    clearScreen();
    printf("\n--- All Registered Users ---\n");
    for (int i = 0; i < 3; ++i) {
        FILE *file = fopen(files[i], "r");
        if (file) {
            char line[MAX];
            printf("\n%s List:\n", roles[i]);
            while (fgets(line, sizeof(line), file)) {
                char *tokens[3];
                int j = 0;
                char *token = strtok(line, ",\n");
                while (token && j < 3) {
                    tokens[j++] = token;
                    token = strtok(NULL, ",\n");
                }
                if (j == 3) {
                    printf("Name: %s | ID: %s\n", tokens[0], tokens[1]);
                }
            }
            fclose(file);
        } else {
            printf("\nError reading %s data.\n", roles[i]);
        }
    }
    pause();
}

void addExamSchedule() {
    clearScreen();
    char subjectCode[MAX], date[MAX], time[MAX], room[MAX];
    printf("Enter Subject Code: ");
    fgets(subjectCode, MAX, stdin); subjectCode[strcspn(subjectCode, "\n")] = 0;

    printf("Enter Date (DD-MM-YYYY): ");
    fgets(date, MAX, stdin); date[strcspn(date, "\n")] = 0;

    printf("Enter Time (HH:MM): ");
    fgets(time, MAX, stdin); time[strcspn(time, "\n")] = 0;

    printf("Enter Room Number: ");
    fgets(room, MAX, stdin); room[strcspn(room, "\n")] = 0;

    FILE *file = fopen("ExamSchedule.txt", "a");
    if (!file) {
        printf("Failed to open schedule file.\n");
    } else {
        fprintf(file, "%s | %s | %s | Room: %s\n", subjectCode, date, time, room);
        fclose(file);
        printf("Exam schedule added successfully.\n");
    }
    pause();
}

void viewExamSchedule() {
    clearScreen();
    printf("\n--- Exam Schedule ---\n");
    FILE *file = fopen("ExamSchedule.txt", "r");
    if (!file) {
        printf("No schedule available.\n");
    } else {
        char line[MAX];
        while (fgets(line, sizeof(line), file)) {
            printf("%s", line);
        }
        fclose(file);
    }
    pause();
}

void studentMenu() {
    int choice;
    do {
        clearScreen();
        printf("\n--- Student Menu ---\n");
        printf("1. View Results\n2. Change Password\n3. See Announcements\n4. View Exam Schedule\n5. Back\nChoice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1:
                viewResults();
                break;
            case 2:
                changePassword("StudentPortal.txt");
                break;
            case 3:
                seeAnnouncements();
                break;
            case 4:
                viewExamSchedule();
                break;
        }
    } while (choice != 5);
}

void teacherMenu() {
    int choice;
    do {
        clearScreen();
        printf("\n--- Teacher Menu ---\n");
        printf("1. Input Results\n2. Change Password\n3. Post Announcement\n4. Add Exam Schedule\n5. Back\nChoice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1:
                inputResults();
                break;
            case 2:
                changePassword("TeacherPortal.txt");
                break;
            case 3:
                postAnnouncement();
                break;
            case 4:
                addExamSchedule();
                break;
        }
    } while (choice != 5);
}

void adminMenu() {
    int choice;
    do {
        clearScreen();
        printf("\n--- Admin Menu ---\n");
        printf("1. View All Users\n2. Change Password\n3. Add Exam Schedule\n4. Back\nChoice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1:
                viewAllUsers();
                break;
            case 2:
                changePassword("AdminPortal.txt");
                break;
            case 3:
                addExamSchedule();
                break;
        }
    } while (choice != 4);
}

void Login() {
    clearScreen();
    printf("\n------ Login ------\n");
    printf("Select Role:\n1. Student\n2. Teacher\n3. Admin\nChoice: ");
    int role;
    scanf("%d", &role);
    getchar();

    char id[MAX], pass[MAX];
    printf("Enter ID: ");
    fgets(id, MAX, stdin);
    id[strcspn(id, "\n")] = 0;

    printf("Enter Password: ");
    fgets(pass, MAX, stdin);
    pass[strcspn(pass, "\n")] = 0;

    bool success = false;
    if (role == 1)
        success = authenticate("StudentPortal.txt", id, pass);
    else if (role == 2)
        success = authenticate("TeacherPortal.txt", id, pass);
    else if (role == 3)
        success = authenticate("AdminPortal.txt", id, pass);
    else {
        printf("Invalid role.\n");
        pause();
        return;
    }

    if (success) {
        if (role == 1) studentMenu();
        else if (role == 2) teacherMenu();
        else adminMenu();
    } else {
        printf("Login failed.\n");
        pause();
    }
}

void entertainmentMode() {
    int choice;
    clearScreen();
    printf("\n------ ENTERTAINMENT MODE ------\n");
    printf("\t1] Notepad\n\t2] Paint\n\t3] Calculator\n\t4] Back to Main Menu\n\tEnter your choice: ");
    scanf("%d", &choice);
    while (getchar() != '\n');

    switch (choice) {
        case 1: system("notepad"); break;
        case 2: system("mspaint"); break;
        case 3: system("calc"); break;
        case 4: return;
        default: printf("Invalid choice. Try again.\n");
    }
}

int main() {
    int choice;
    do {
        clearScreen();
        printf("\n==== Student Portal System ====\n"
               "1. Sign Up\n2. Login\n3. Entertainment Mode\n4. Exit\nChoice: ");
        scanf("%d", &choice);
        getchar();
        switch (choice) {
            case 1:
                SignUp();
                break;
            case 2:
                Login();
                break;
            case 3:
                entertainmentMode();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
                pause();
        }
    } while (choice != 4);
    return 0;
}
