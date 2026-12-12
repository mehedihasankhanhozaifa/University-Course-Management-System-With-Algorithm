
#include <stdio.h>

#include "queue.h"


// ADD TO WAITING QUEUE
void addToWaitingQueue(
    int student_id,
    int course_id
) {

    FILE *fp = fopen("waiting_queue.txt", "a");

    if (fp == NULL) {

        printf("Cannot Open Waiting Queue File!\n");

        return;
    }

    fprintf(fp,
        "Student %d | Course %d\n",
        student_id,
        course_id
    );

    fclose(fp);

    printf("\nAdded to Waiting Queue Successfully!\n");
}


// VIEW WAITING QUEUE
void viewWaitingQueue(void) {

    FILE *fp = fopen("waiting_queue.txt", "r");

    if (fp == NULL) {

        printf("Waiting Queue Is Empty!\n");

        return;
    }

    char line[160];

    printf("\n========== WAITING QUEUE ==========\n");

    while (fgets(line, sizeof(line), fp) != NULL) {

        printf("%s", line);
    }

    fclose(fp);
}
