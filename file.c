
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file.h"

Course courses[MAX_COURSES];
Student students[MAX_STUDENTS];

int course_count = 0;
int student_count = 0;


// SAVE COURSES
void saveCourses(void) {

    FILE *fp = fopen("courses.txt", "w");

    if (fp == NULL) {
        printf("Cannot save courses!\n");
        return;
    }

    for (int i = 0; i < course_count; i++) {

        fprintf(fp, "%d|%d|%d|%d|%s|%s\n",
            courses[i].id,
            courses[i].credits,
            courses[i].prerequisite_id,
            courses[i].active,
            courses[i].name,
            courses[i].keywords
        );
    }

    fclose(fp);
}


// SAVE STUDENTS
void saveStudents(void) {

    FILE *fp = fopen("students.txt", "w");

    if (fp == NULL) {
        printf("Cannot save students!\n");
        return;
    }

    for (int i = 0; i < student_count; i++) {

        Student *s = &students[i];

        fprintf(fp, "%d|%s|%s|%s|%d",
            s->id,
            s->name,
            s->password,
            s->interests,
            s->mark_count
        );

        for (int j = 0; j < s->mark_count; j++) {
            fprintf(fp, "|%d", s->marks[j]);
        }

        fprintf(fp, "|%d", s->reg_count);

        for (int j = 0; j < s->reg_count; j++) {
            fprintf(fp, "|%d", s->registered[j]);
        }

        fprintf(fp, "\n");
    }

    fclose(fp);
}


// LOAD ALL DATA
void loadAllData(void) {

    FILE *fp = fopen("courses.txt", "r");

    if (fp != NULL) {

        char line[500];

        while (
            fgets(line, sizeof(line), fp) &&
            course_count < MAX_COURSES
        ) {

            Course c = {0};

            char *token = strtok(line, "|\n");

            if (!token) continue;
            c.id = atoi(token);

            token = strtok(NULL, "|\n");
            if (!token) continue;
            c.credits = atoi(token);

            token = strtok(NULL, "|\n");
            if (!token) continue;
            c.prerequisite_id = atoi(token);

            token = strtok(NULL, "|\n");
            if (!token) continue;
            c.active = atoi(token);

            token = strtok(NULL, "|\n");
            if (!token) continue;
            snprintf(c.name, sizeof(c.name), "%s", token);

            token = strtok(NULL, "|\n");
            if (token) {
                snprintf(c.keywords, sizeof(c.keywords), "%s", token);
            }

            courses[course_count++] = c;
        }

        fclose(fp);
    }


    // LOAD STUDENTS
    fp = fopen("students.txt", "r");

    if (fp != NULL) {

        char line[1000];

        while (
            fgets(line, sizeof(line), fp) &&
            student_count < MAX_STUDENTS
        ) {

            Student s = {0};

            char *token = strtok(line, "|\n");

            if (!token) continue;
            s.id = atoi(token);

            token = strtok(NULL, "|\n");
            if (!token) continue;
            snprintf(s.name, sizeof(s.name), "%s", token);

            token = strtok(NULL, "|\n");
            if (!token) continue;
            snprintf(s.password, sizeof(s.password), "%s", token);

            token = strtok(NULL, "|\n");
            if (!token) continue;
            snprintf(s.interests, sizeof(s.interests), "%s", token);

            token = strtok(NULL, "|\n");
            if (!token) continue;
            s.mark_count = atoi(token);

            if (s.mark_count < 0) s.mark_count = 0;
            if (s.mark_count > 12) s.mark_count = 12;

            for (int j = 0; j < s.mark_count; j++) {

                token = strtok(NULL, "|\n");

                if (!token) {
                    s.mark_count = j;
                    break;
                }

                s.marks[j] = atoi(token);
            }

            token = strtok(NULL, "|\n");

            if (token) {
                s.reg_count = atoi(token);
            }

            if (s.reg_count < 0) s.reg_count = 0;
            if (s.reg_count > MAX_REG) s.reg_count = MAX_REG;

            for (int j = 0; j < s.reg_count; j++) {

                token = strtok(NULL, "|\n");

                if (!token) {
                    s.reg_count = j;
                    break;
                }

                s.registered[j] = atoi(token);
            }

            students[student_count++] = s;
        }

        fclose(fp);
    }
}


// APPEND REGISTRATION HISTORY
void appendHistory(
    int student_id,
    const char *action,
    int course_id
) {

    FILE *fp = fopen("history.txt", "a");

    if (fp == NULL) return;

    fprintf(fp,
        "Student %d | %s | Course %d\n",
        student_id,
        action,
        course_id
    );

    fclose(fp);
}
