
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "algorithms.h"
#include "course.h"


// ==========================================
// 1. LINEAR SEARCH
// Search Course by Name
// ==========================================

void linearCourseSearch(void) {

    char search[80];

    printf("\nEnter Course Name: ");

    fgets(search, sizeof(search), stdin);

    search[strcspn(search, "\n")] = '\0';

    int found = 0;

    for (int i = 0; i < course_count; i++) {

        if (!courses[i].active) continue;

        char temp[60];

        strcpy(temp, courses[i].name);

        for (int j = 0; temp[j]; j++) {
            temp[j] = tolower((unsigned char)temp[j]);
        }

        for (int j = 0; search[j]; j++) {
            search[j] = tolower((unsigned char)search[j]);
        }

        if (strstr(temp, search) != NULL) {

            printf("\nCourse Found!\n");

            printf("ID: %d\n", courses[i].id);
            printf("Name: %s\n", courses[i].name);
            printf("Credits: %d\n", courses[i].credits);

            found = 1;
        }
    }

    if (!found) {
        printf("\nCourse Not Found!\n");
    }
}


// ==========================================
// 2. BINARY SEARCH
// Search Course by ID
// ==========================================

void binaryCourseSearch(void) {

    Course temp[MAX_COURSES];

    int n = 0;
    int id;

    // Copy active courses
    for (int i = 0; i < course_count; i++) {

        if (courses[i].active) {
            temp[n++] = courses[i];
        }
    }

    // Sort by Course ID using Insertion Sort
    for (int i = 1; i < n; i++) {

        Course key = temp[i];

        int j = i - 1;

        while (j >= 0 && temp[j].id > key.id) {

            temp[j + 1] = temp[j];

            j--;
        }

        temp[j + 1] = key;
    }

    printf("\nEnter Course ID: ");

    if (scanf("%d", &id) != 1) {
        while (getchar() != '\n');
        puts("Invalid ID.");
        return;
    }
    getchar();

    int left = 0;
    int right = n - 1;

    while (left <= right) {

        int mid = left + (right - left) / 2;

        if (temp[mid].id == id) {

            printf("\nCourse Found!\n");

            printf("ID: %d\n", temp[mid].id);
            printf("Name: %s\n", temp[mid].name);
            printf("Credits: %d\n", temp[mid].credits);

            return;
        }

        else if (temp[mid].id < id) {

            left = mid + 1;
        }

        else {

            right = mid - 1;
        }
    }

    printf("\nCourse Not Found!\n");
}


// ==========================================
// 3. MERGE SORT
// Sort by Recommendation Score
// ==========================================

static void merge(
    Course a[],
    int left,
    int mid,
    int right
) {

    Course temp[MAX_COURSES];

    int i = left;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= right) {

        if (a[i].score >= a[j].score) {

            temp[k++] = a[i++];
        }

        else {

            temp[k++] = a[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = a[i++];
    }

    while (j <= right) {
        temp[k++] = a[j++];
    }

    for (i = left, k = 0; i <= right; i++, k++) {

        a[i] = temp[k];
    }
}


void mergeSortCourses(
    Course a[],
    int left,
    int right
) {

    if (left < right) {

        int mid = left + (right - left) / 2;

        mergeSortCourses(a, left, mid);

        mergeSortCourses(a, mid + 1, right);

        merge(a, left, mid, right);
    }
}


// ==========================================
// 4. QUICK SORT
// Sort by Course Credits
// ==========================================

static void swapCourse(Course *a, Course *b) {

    Course temp = *a;

    *a = *b;

    *b = temp;
}


static int partition(
    Course a[],
    int low,
    int high
) {

    int pivot = a[high].credits;

    int i = low - 1;

    for (int j = low; j < high; j++) {

        if (a[j].credits <= pivot) {

            i++;

            swapCourse(&a[i], &a[j]);
        }
    }

    swapCourse(&a[i + 1], &a[high]);

    return i + 1;
}


void quickSortCourses(
    Course a[],
    int low,
    int high
) {

    if (low < high) {

        int p = partition(a, low, high);

        quickSortCourses(a, low, p - 1);

        quickSortCourses(a, p + 1, high);
    }
}


// ==========================================
// 5. LCS
// LONGEST COMMON SUBSEQUENCE
// ==========================================

int lcsLength(
    const char *a,
    const char *b
) {

    int m = strlen(a);
    int n = strlen(b);

    if (m > 120) m = 120;
    if (n > 120) n = 120;

    int dp[121][121] = {0};

    for (int i = 1; i <= m; i++) {

        for (int j = 1; j <= n; j++) {

            if (tolower((unsigned char)a[i - 1]) ==
                tolower((unsigned char)b[j - 1])) {

                dp[i][j] = dp[i - 1][j - 1] + 1;
            }

            else {

                int x = dp[i - 1][j];

                int y = dp[i][j - 1];

                dp[i][j] = (x > y) ? x : y;
            }
        }
    }

    return dp[m][n];
}


// ==========================================
// COURSE RECOMMENDATION
// LCS + MERGE SORT
// ==========================================

void recommendCourses(Student *s) {

    Course ranked[MAX_COURSES];

    int n = 0;

    for (int i = 0; i < course_count; i++) {

        if (courses[i].active) {

            ranked[n] = courses[i];

            ranked[n].score = lcsLength(
                s->interests,
                courses[i].keywords
            );

            n++;
        }
    }

    mergeSortCourses(ranked, 0, n - 1);

    printf("\n========== COURSE RECOMMENDATIONS ==========\n");

    printf("%-5s %-27s %-8s %-8s\n",
        "RANK", "COURSE", "CREDIT", "MATCH");

    for (int i = 0; i < n; i++) {

        printf("%-5d %-27s %-8d %-8d\n",
            i + 1,
            ranked[i].name,
            ranked[i].credits,
            ranked[i].score
        );
    }

    if (n > 0) {

        printf("\nTop Recommended Course: %s\n",
            ranked[0].name);
    }
}


// ==========================================
// 6. LIS
// LONGEST INCREASING SUBSEQUENCE
// ==========================================

void analyzeLIS(Student *s) {

    if (s->mark_count == 0) {

        printf("\nNo Academic Marks Available!\n");

        return;
    }

    int dp[12];

    int longest = 0;

    for (int i = 0; i < s->mark_count; i++) {

        dp[i] = 1;
    }

    for (int i = 1; i < s->mark_count; i++) {

        for (int j = 0; j < i; j++) {

            if (s->marks[i] > s->marks[j] &&
                dp[i] < dp[j] + 1) {

                dp[i] = dp[j] + 1;
            }
        }
    }

    for (int i = 0; i < s->mark_count; i++) {

        if (dp[i] > longest) {

            longest = dp[i];
        }
    }

    printf("\n========== ACADEMIC ANALYSIS ==========\n");

    printf("Semester Marks: ");

    for (int i = 0; i < s->mark_count; i++) {

        printf("%d ", s->marks[i]);
    }

    printf("\nLongest Increasing Subsequence: %d\n",
        longest);
}


// ==========================================
// 7. GREEDY ALGORITHM
// COURSE SELECTION BY CREDIT LIMIT
// ==========================================

void greedyPlan(Student *s, int credit_limit) {

    Course a[MAX_COURSES];

    int n = 0;

    int used[MAX_COURSES] = {0};

    int total = 0;

    for (int i = 0; i < course_count; i++) {

        if (courses[i].active) {

            a[n] = courses[i];

            a[n].score = lcsLength(
                s->interests,
                courses[i].keywords
            );

            n++;
        }
    }

    printf("\n========== GREEDY COURSE PLAN ==========\n");

    printf("Maximum Credit Limit: %d\n", credit_limit);

    while (1) {

        int best = -1;

        double bestRatio = -1;

        for (int i = 0; i < n; i++) {

            if (used[i]) continue;

            if (total + a[i].credits > credit_limit) {
                continue;
            }

            // Check prerequisite
            int prereqOK = (a[i].prerequisite_id == 0);

            for (int j = 0; j < s->reg_count; j++) {

                if (s->registered[j] ==
                    a[i].prerequisite_id) {

                    prereqOK = 1;
                }
            }

            if (!prereqOK) continue;

            double ratio =
                (double)a[i].score / a[i].credits;

            if (ratio > bestRatio) {

                bestRatio = ratio;

                best = i;
            }
        }

        if (best == -1) break;

        used[best] = 1;

        total += a[best].credits;

        printf("%s | Credits: %d | Match: %d\n",
            a[best].name,
            a[best].credits,
            a[best].score
        );
    }

    printf("\nTotal Selected Credits: %d\n", total);
}


// ==========================================
// GRAPH HELPER FUNCTIONS
// ==========================================

static int findActiveCourse(int id) {

    for (int i = 0; i < course_count; i++) {

        if (courses[i].id == id &&
            courses[i].active) {

            return i;
        }
    }

    return -1;
}


// ==========================================
// 8. BFS
// BREADTH FIRST SEARCH
// ==========================================

void showPrerequisiteBFS(int start_id) {

    int start = findActiveCourse(start_id);

    if (start == -1) {

        printf("Course Not Found!\n");

        return;
    }

    int visited[MAX_COURSES] = {0};

    int queue[MAX_COURSES];

    int front = 0;
    int rear = 0;

    queue[rear++] = start;

    visited[start] = 1;

    printf("\n========== BFS GRAPH TRAVERSAL ==========\n");

    while (front < rear) {

        int u = queue[front++];

        printf("%d | %s\n",
            courses[u].id,
            courses[u].name
        );

        for (int i = 0; i < course_count; i++) {

            if (courses[i].active &&
                courses[i].prerequisite_id == courses[u].id &&
                !visited[i]) {

                visited[i] = 1;

                queue[rear++] = i;
            }
        }
    }
}


// ==========================================
// 9. DFS
// DEPTH FIRST SEARCH
// ==========================================

static void dfsTraversal(
    int u,
    int visited[]
) {

    visited[u] = 1;

    printf("%d | %s\n",
        courses[u].id,
        courses[u].name
    );

    for (int i = 0; i < course_count; i++) {

        if (courses[i].active &&
            courses[i].prerequisite_id == courses[u].id &&
            !visited[i]) {

            dfsTraversal(i, visited);
        }
    }
}


void showPrerequisiteDFS(int start_id) {

    int start = findActiveCourse(start_id);

    if (start == -1) {

        printf("Course Not Found!\n");

        return;
    }

    int visited[MAX_COURSES] = {0};

    printf("\n========== DFS GRAPH TRAVERSAL ==========\n");

    dfsTraversal(start, visited);
}
