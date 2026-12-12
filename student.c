
#include <stdio.h>
#include <string.h>

#include "student.h"
#include "course.h"
#include "algorithms.h"
#include "file.h"
#include "stack.h"
#include "queue.h"


// CHECK REGISTRATION
static int alreadyRegistered(Student *s, int id) {

    for (int i = 0; i < s->reg_count; i++) {

        if (s->registered[i] == id) {
            return 1;
        }
    }

    return 0;
}


// REGISTER COURSE
static void registerCourse(Student *s) {

    int id;

    printf("\nEnter Course ID: ");

    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        puts("Invalid ID.");
        return;
    }

    getchar();

    int index = findCourseIndex(id);

    if (index == -1) {

        printf("Course Not Found!\n");

        return;
    }

    if (alreadyRegistered(s, id)) {

        printf("Already Registered!\n");

        return;
    }

    if (s->reg_count >= MAX_REG) {

        printf("Registration Limit Reached!\n");

        return;
    }

    // CHECK PREREQUISITE
    int prerequisite = courses[index].prerequisite_id;

    if (prerequisite != 0 &&
        !alreadyRegistered(s, prerequisite)) {

        printf(
            "You must register prerequisite course %d first!\n",
            prerequisite
        );

        return;
    }

    // CALCULATE TOTAL CREDITS
    int totalCredits = 0;

    for (int i = 0; i < s->reg_count; i++) {

        int k = findCourseIndex(s->registered[i]);

        if (k != -1) {

            totalCredits += courses[k].credits;
        }
    }

    // CREDIT LIMIT CHECK
    if (totalCredits + courses[index].credits > 18) {

        printf("\nCredit Limit Exceeded!\n");

        addToWaitingQueue(s->id, id);

        return;
    }

    s->registered[s->reg_count++] = id;

    saveStudents();

    appendHistory(s->id, "REGISTERED", id);

    printf("\nCourse Registration Successful!\n");
}


// DROP COURSE
static void dropCourse(Student *s) {

    int id;

    printf("\nEnter Course ID to Drop: ");

    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        puts("Invalid ID.");
        return;
    }

    getchar();

    for (int i = 0; i < s->reg_count; i++) {

        if (s->registered[i] == id) {

            // SHIFT ARRAY ELEMENTS
            for (int j = i; j < s->reg_count - 1; j++) {

                s->registered[j] = s->registered[j + 1];
            }

            s->reg_count--;

            saveStudents();

            appendHistory(s->id, "DROPPED", id);

            printf("Course Dropped Successfully!\n");

            return;
        }
    }

    printf("Course Not Registered!\n");
}


// VIEW REGISTERED COURSES
static void myCourses(Student *s) {

    int total = 0;

    printf("\n========== MY REGISTERED COURSES ==========\n");

    for (int i = 0; i < s->reg_count; i++) {

        int k = findCourseIndex(s->registered[i]);

        if (k != -1) {

            printf("%d | %s | %d Credits\n",
                courses[k].id,
                courses[k].name,
                courses[k].credits
            );

            total += courses[k].credits;
        }
    }

    printf("\nTotal Registered Credits: %d\n", total);
}


// UPDATE SEMESTER MARKS
static void updateMarks(Student *s) {

    int n;

    printf("\nHow Many Semester Results? (1-12): ");

    if (scanf("%d", &n) != 1) {
        while (getchar() != '\n');
        puts("Invalid input.");
        return;
    }

    if (n < 1 || n > 12) {

        getchar();

        printf("Invalid Number!\n");

        return;
    }

    s->mark_count = 0;

    for (int i = 0; i < n; i++) {

        int mark;

        printf("Semester %d Mark: ", i + 1);

        if (scanf("%d", &mark) != 1) {

            while (getchar() != '\n');

            printf("Invalid input. Marks not saved.\n");

            s->mark_count = 0;

            return;
        }

        if (mark < 0 || mark > 100) {

            printf("Marks must be between 0 and 100!\n");

            s->mark_count = 0;

            getchar();

            return;
        }

        s->marks[i] = mark;

        s->mark_count++;
    }

    getchar();

    saveStudents();

    printf("\nAcademic Marks Updated Successfully!\n");
}


// VIEW STUDENT PROFILE
static void viewProfile(Student *s) {

    printf("\n========== STUDENT PROFILE ==========\n");

    printf("Student ID: %d\n", s->id);

    printf("Name: %s\n", s->name);

    printf("Interests: %s\n", s->interests);

    printf("Registered Courses: %d\n", s->reg_count);

}


// STUDENT MAIN PANEL
void studentPanel(int index) {

    int choice;

    Student *s = &students[index];

    do {

        printf("\n");
        printf("============================================\n");

        printf("          STUDENT DASHBOARD\n");

        printf("============================================\n");

        printf("Welcome, %s!\n\n", s->name);

        printf("1. View Student Profile\n");

        printf("2. View Available Courses\n");

        printf("3. Linear Search - Course Name\n");

        printf("4. Binary Search - Course ID\n");

        printf("5. Course Recommendation - LCS + Merge Sort\n");

        printf("6. Quick Sort - Course Credits\n");

        printf("7. Register for Course\n");

        printf("8. Drop Course\n");

        printf("9. View My Courses and Total Credits\n");

        printf("10. Update Academic Marks\n");

        printf("11. Academic Analysis - LIS\n");

        printf("12. Greedy Course Selection\n");

        printf("13. BFS - Prerequisite Graph\n");

        printf("14. DFS - Prerequisite Graph\n");

        printf("15. Registration History - Stack\n");

        printf("0. Logout\n");

        printf("--------------------------------------------\n");

        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1) {

            while (getchar() != '\n');

            printf("Invalid Input!\n");

            continue;
        }

        getchar();

        switch (choice) {

            case 1:

                viewProfile(s);

                break;

            case 2:

                listCourses();

                break;

            case 3:

                linearCourseSearch();

                break;

            case 4:

                binaryCourseSearch();

                break;

            case 5:

                recommendCourses(s);

                break;

            case 6: {

                Course temp[MAX_COURSES];

                int n = 0;

                for (int i = 0; i < course_count; i++) {

                    if (courses[i].active) {

                        temp[n++] = courses[i];
                    }
                }

                quickSortCourses(temp, 0, n - 1);

                printf("\n========== COURSES SORTED BY CREDITS ==========\n");

                for (int i = 0; i < n; i++) {

                    printf("%d | %-27s | %d Credits\n",
                        temp[i].id,
                        temp[i].name,
                        temp[i].credits
                    );
                }

                break;
            }

            case 7:

                registerCourse(s);

                break;

            case 8:

                dropCourse(s);

                break;

            case 9:

                myCourses(s);

                break;

            case 10:

                updateMarks(s);

                break;

            case 11:

                analyzeLIS(s);

                break;

            case 12: {

                int limit;

                printf("Enter Credit Limit: ");

                if (scanf("%d", &limit) != 1) {

                    while (getchar() != '\n');

                    puts("Invalid credit limit.");

                    break;
                }

                getchar();

                if (limit > 0 && limit <= 30) {

                    greedyPlan(s, limit);
                }

                else {

                    printf("Enter a limit between 1 and 30!\n");
                }

                break;
            }

            case 13: {

                int id;

                printf("Enter Starting Course ID: ");

                if (scanf("%d", &id) != 1) {
                    while (getchar() != '\n');
                    puts("Invalid ID.");
                    break;
                }

                getchar();

                showPrerequisiteBFS(id);

                break;
            }

            case 14: {

                int id;

                printf("Enter Starting Course ID: ");

                if (scanf("%d", &id) != 1) {
                    while (getchar() != '\n');
                    puts("Invalid ID.");
                    break;
                }

                getchar();

                showPrerequisiteDFS(id);

                break;
            }

            case 15:

                showStudentHistory(s->id);

                break;

            case 0:

                printf("\nStudent Logged Out Successfully!\n");

                break;

            default:

                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 0);
}
