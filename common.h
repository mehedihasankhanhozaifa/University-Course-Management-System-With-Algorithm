
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Console Colors
#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN    "\033[1;36m"
#define WHITE   "\033[1;37m"

// Interface Styles
#define BOLD    "\033[1m"
#define DIM     "\033[2m"

// Project Limits
#define MAX_COURSES 100
#define MAX_STUDENTS 100
#define MAX_REG 30
#define MAX_TEXT 120

typedef struct {
    int id;
    int credits;
    int prerequisite_id;
    int active;
    int score;

    char name[60];
    char keywords[MAX_TEXT];

} Course;

typedef struct {
    int id;

    char name[60];
    char password[40];
    char interests[MAX_TEXT];

    int marks[12];
    int mark_count;

    int registered[MAX_REG];
    int reg_count;

} Student;

// Global variables
extern Course courses[MAX_COURSES];
extern Student students[MAX_STUDENTS];

extern int course_count;
extern int student_count;

#endif
