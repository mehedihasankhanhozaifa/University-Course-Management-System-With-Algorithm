
#include <stdio.h>
#include <string.h>

#include "course.h"
#include "file.h"


// FIND COURSE
int findCourseIndex(int id) {

    for (int i = 0; i < course_count; i++) {

        if (courses[i].id == id && courses[i].active) {
            return i;
        }
    }

    return -1;
}


// DEFAULT COURSES
void loadDefaultCourses(void) {

    if (course_count > 0) return;

    Course sample[] = {

        {101,3,0,1,0,"Data Structures",
         "programming algorithms data structures"},

        {102,3,0,1,0,"Database Systems",
         "database sql data management"},

        {103,3,101,1,0,"Artificial Intelligence",
         "ai machine learning programming"},

        {104,3,0,1,0,"Computer Networks",
         "network communication security"},

        {105,3,104,1,0,"Cyber Security",
         "security network protection hacking"},

        {106,3,101,1,0,"Software Engineering",
         "software programming development"},

        {107,3,102,1,0,"Web Development",
         "web html css javascript programming"},

        {108,4,103,1,0,"Machine Learning",
         "machine learning ai data programming"},

        {109,3,101,1,0,"Operating Systems",
         "operating systems programming"},

        {110,3,0,1,0,"Computer Graphics",
         "graphics design visual programming"}
    };

    course_count = sizeof(sample) / sizeof(sample[0]);

    for (int i = 0; i < course_count; i++) {
        courses[i] = sample[i];
    }

    saveCourses();
}


// VIEW COURSES
void listCourses(void) {

    printf("\n========== AVAILABLE COURSES ==========\n");

    printf("%-8s %-27s %-8s %-12s\n",
        "ID", "COURSE NAME", "CREDITS", "PREREQUISITE");

    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < course_count; i++) {

        if (courses[i].active) {

            printf("%-8d %-27s %-8d %-12d\n",
                courses[i].id,
                courses[i].name,
                courses[i].credits,
                courses[i].prerequisite_id
            );
        }
    }
}


// ADD COURSE
void addCourse(void) {

    if (course_count >= MAX_COURSES) {
        printf("Course storage is full!\n");
        return;
    }

    Course c = {0};

    c.active = 1;

    printf("\nEnter Course ID: ");
    if (scanf("%d", &c.id) != 1) {
        while (getchar() != '\n');
        puts("Invalid ID.");
        return;
    }
    getchar();

    for (int i = 0; i < course_count; i++) {

        if (courses[i].id == c.id) {
            printf("Course ID already exists!\n");
            return;
        }
    }

    printf("Enter Course Name: ");
    fgets(c.name, sizeof(c.name), stdin);
    c.name[strcspn(c.name, "\n")] = '\0';

    printf("Enter Credits: ");

    if (scanf("%d", &c.credits) != 1) {
        while (getchar() != '\n');
        puts("Invalid credits.");
        return;
    }
    getchar();

    if (c.credits < 1 || c.credits > 6) {
        printf("Credits must be between 1 and 6.\n");
        return;
    }

    printf("Enter Course Keywords: ");
    fgets(c.keywords, sizeof(c.keywords), stdin);
    c.keywords[strcspn(c.keywords, "\n")] = '\0';

    printf("Enter Prerequisite Course ID (0 if none): ");

    if (scanf("%d", &c.prerequisite_id) != 1) {
        while (getchar() != '\n');
        puts("Invalid prerequisite.");
        return;
    }
    getchar();

    if (c.prerequisite_id != 0 &&
        findCourseIndex(c.prerequisite_id) < 0) {

        printf("Prerequisite course does not exist!\n");
        return;
    }

    courses[course_count++] = c;

    saveCourses();

    printf("\nCourse Added Successfully!\n");
}


// UPDATE COURSE
void updateCourse(void) {

    int id;

    printf("Enter Course ID to update: ");

    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        puts("Invalid ID.");
        return;
    }
    getchar();

    int i = findCourseIndex(id);

    if (i == -1) {
        printf("Course not found!\n");
        return;
    }

    printf("Enter New Course Name: ");

    fgets(courses[i].name, sizeof(courses[i].name), stdin);

    courses[i].name[strcspn(courses[i].name, "\n")] = '\0';

    printf("Enter New Credits: ");

    if (scanf("%d", &courses[i].credits) != 1) {
        while (getchar() != '\n');
        puts("Invalid credits.");
        return;
    }
    getchar();

    if (courses[i].credits < 1 || courses[i].credits > 6) {
        printf("Credits must be between 1 and 6.\n");
        return;
    }

    printf("Enter New Keywords: ");

    fgets(courses[i].keywords, sizeof(courses[i].keywords), stdin);

    courses[i].keywords[strcspn(courses[i].keywords, "\n")] = '\0';

    saveCourses();

    printf("Course Updated Successfully!\n");
}


// DELETE COURSE
void deleteCourse(void) {

    int id;

    printf("Enter Course ID to delete: ");

    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        puts("Invalid ID.");
        return;
    }
    getchar();

    int i = findCourseIndex(id);

    if (i == -1) {
        printf("Course not found!\n");
        return;
    }

    courses[i].active = 0;

    saveCourses();

    printf("Course Deleted Successfully!\n");
}


// COURSE MANAGEMENT MENU
void courseAdminMenu(void) {

    int choice;

    do {

        printf("\n========== COURSE MANAGEMENT ==========\n");

        printf("1. View Courses\n");
        printf("2. Add Course\n");
        printf("3. Update Course\n");
        printf("4. Delete Course\n");
        printf("0. Back\n");

        printf("Enter Choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            puts("Invalid input.");
            continue;
        }
        getchar();

        switch (choice) {

            case 1:
                listCourses();
                break;

            case 2:
                addCourse();
                break;

            case 3:
                updateCourse();
                break;

            case 4:
                deleteCourse();
                break;

            case 0:
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 0);
}
