
#ifndef FILE_H
#define FILE_H

#include "common.h"

void loadAllData(void);

void saveCourses(void);

void saveStudents(void);

void appendHistory(
    int student_id,
    const char *action,
    int course_id
);

#endif
