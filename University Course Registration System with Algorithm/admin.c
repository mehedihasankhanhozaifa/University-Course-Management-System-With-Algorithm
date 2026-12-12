
#include <stdio.h>

#include "admin.h"
#include "course.h"
#include "file.h"
#include "queue.h"


void adminPanel(void) {

    int choice;

    do {

        printf("\n");
        printf("====================================\n");
        printf("             ADMIN PANEL\n");
        printf("====================================\n");

        printf("1. Manage Courses\n");
        printf("2. View All Students\n");
        printf("3. View Waiting Queue\n");
        printf("4. View System Statistics\n");
        printf("0. Logout\n");

        printf("Enter Choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            puts("Invalid input.");
            continue;
        }

        getchar();

        switch (choice) {

            case 1:

                courseAdminMenu();

                break;

            case 2:

                printf("\n========== STUDENT LIST ==========\n");

                for (int i = 0; i < student_count; i++) {

                    printf(
                        "ID: %d | Name: %s | Registered Courses: %d\n",
                        students[i].id,
                        students[i].name,
                        students[i].reg_count
                    );
                }

                break;

            case 3:

                viewWaitingQueue();

                break;

            case 4: {

                int active = 0;
                int credits = 0;

                for (int i = 0; i < course_count; i++) {

                    if (courses[i].active) {

                        active++;

                        credits += courses[i].credits;
                    }
                }

                printf("\n========== SYSTEM STATISTICS ==========\n");

                printf("Total Courses: %d\n", active);

                printf("Total Course Credits: %d\n", credits);

                printf("Total Students: %d\n", student_count);

                break;
            }

            case 0:

                printf("Admin Logged Out!\n");

                break;

            default:

                printf("Invalid Choice!\n");
        }

    } while (choice != 0);
}
