
#include <stdio.h>

#include "common.h"
#include "file.h"
#include "course.h"
#include "login.h"
#include "admin.h"
#include "student.h"


int main(void) {

    int choice;

    // LOAD SAVED DATA
    loadAllData();

    // LOAD DEFAULT COURSES IF DATABASE IS EMPTY
    loadDefaultCourses();


    printf("\n");

    printf("====================================================\n");

    printf("       SMART UNIVERSITY COURSE SYSTEM\n");

    printf("====================================================\n");

    printf("\nWelcome to Smart University Course Recommendation System!\n");


    do {

        printf("\n");
        printf("=============== MAIN MENU ===============\n");

        printf("1. Admin Login\n");

        printf("2. Student Registration\n");

        printf("3. Student Login\n");

        printf("0. Exit\n");

        printf("==========================================\n");

        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1) {

            int ch;

            while ((ch = getchar()) != '\n' && ch != EOF);

            printf("Please Enter a Valid Number!\n");

            choice = -1;

            continue;
        }

        getchar();


        switch (choice) {

            case 1:

                if (adminLogin()) {

                    adminPanel();
                }

                break;


            case 2:

                studentRegister();

                break;


            case 3: {

                int index = studentLogin();

                if (index >= 0) {

                    studentPanel(index);
                }

                break;
            }


            case 0:

                printf("\nThank You for Using Our System!\n");

                printf("Program Closed Successfully.\n");

                break;


            default:

                printf("\nInvalid Choice! Please Try Again.\n");
        }

    } while (choice != 0);


    return 0;
}
