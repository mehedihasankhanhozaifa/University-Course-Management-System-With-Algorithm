
#include <stdio.h>
#include <string.h>

#include "stack.h"


void showStudentHistory(int student_id) {

    FILE *fp = fopen("history.txt", "r");

    if (fp == NULL) {

        printf("No History Available!\n");

        return;
    }

    char history[100][220];

    char line[220];

    char key[40];

    int top = -1;

    snprintf(key, sizeof(key),
        "Student %d |", student_id);

    while (fgets(line, sizeof(line), fp) != NULL) {

        if (strncmp(line, key, strlen(key)) == 0) {

            if (top < 99) {

                top++;

                strcpy(history[top], line);
            }
        }
    }

    fclose(fp);

    printf("\n========== REGISTRATION HISTORY ==========\n");

    if (top == -1) {

        printf("No History Found!\n");

        return;
    }

    // STACK: LAST IN FIRST OUT
    while (top >= 0) {

        printf("%s", history[top]);

        top--;
    }
}
