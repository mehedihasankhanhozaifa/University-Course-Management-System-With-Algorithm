
#ifndef COURSE_H
#define COURSE_H

#include "common.h"

void loadDefaultCourses(void);

void listCourses(void);

void addCourse(void);

void updateCourse(void);

void deleteCourse(void);

int findCourseIndex(int id);

void courseAdminMenu(void);

#endif
