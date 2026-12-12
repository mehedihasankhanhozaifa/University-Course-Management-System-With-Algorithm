
#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "common.h"

// Searching
void linearCourseSearch(void);
void binaryCourseSearch(void);

// Sorting
void mergeSortCourses(
    Course a[],
    int left,
    int right
);

void quickSortCourses(
    Course a[],
    int low,
    int high
);

// Dynamic Programming
int lcsLength(const char *a, const char *b);

void recommendCourses(Student *s);

void analyzeLIS(Student *s);

// Greedy
void greedyPlan(Student *s, int credit_limit);

// Graph Algorithms
void showPrerequisiteBFS(int start_id);

void showPrerequisiteDFS(int start_id);

#endif
