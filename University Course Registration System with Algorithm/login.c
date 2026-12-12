
#include <stdio.h>
#include <string.h>

#include "login.h"
#include "file.h"


// ADMIN LOGIN
int adminLogin(void) {

    char username[40];
    char password[40];

    printf("\n========== ADMIN LOGIN ==========\n");

    printf("Username: ");
    scanf("%39s", username);

    printf("Password: ");
    scanf("%39s", password);

    getchar();

    if (strcmp(username, "admin") == 0 &&
        strcmp(password, "admin123") == 0) {

        printf("\nAdmin Login Successful!\n");

        return 1;
    }

    printf("\nInvalid Username or Password!\n");

    return 0;
}


// STUDENT REGISTRATION
int studentRegister(void) {

    if (student_count >= MAX_STUDENTS) {

        printf("Student Storage Full!\n");

        return 0;
    }

    Student s = {0};

    printf("\n========== STUDENT REGISTRATION ==========\n");

    printf("Enter Student ID: ");

    if (scanf("%d", &s.id) != 1) {
        while (getchar() != '\n');
        puts("Invalid ID.");
        return 0;
    }

    getchar();

    for (int i = 0; i < student_count; i++) {

        if (students[i].id == s.id) {

            printf("Student ID Already Exists!\n");

            return 0;
        }
    }

    printf("Enter Full Name: ");

    fgets(s.name, sizeof(s.name), stdin);

    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Create Password: ");

    scanf("%39s", s.password);

    getchar();

    printf("Enter Your Interests: ");

    fgets(s.interests, sizeof(s.interests), stdin);

    s.interests[strcspn(s.interests, "\n")] = '\0';

    students[student_count++] = s;

    saveStudents();

    printf("\nRegistration Successful!\n");

    return 1;
}


// STUDENT LOGIN
int studentLogin(void) {

    int id;

    char password[40];

    printf("\n========== STUDENT LOGIN ==========\n");

    printf("Student ID: ");

    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        puts("Invalid ID.");
        return -1;
    }

    printf("Password: ");

    scanf("%39s", password);

    getchar();

    for (int i = 0; i < student_count; i++) {

        if (students[i].id == id &&
            strcmp(students[i].password, password) == 0) {

            printf("\nWelcome, %s!\n",
                students[i].name);

            return i;
        }
    }

    printf("\nInvalid Student ID or Password!\n");

    return -1;
}
