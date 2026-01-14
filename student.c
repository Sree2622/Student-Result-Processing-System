#include "student.h"
#include <string.h>
#include <ctype.h>

Mark gradeTable[] = {
    {'A', 90, 100},
    {'B', 80, 89},
    {'C', 70, 79},
    {'D', 60, 69},
    {'E', 50, 59},
    {'F', 0, 49}
};
//check if id string contains all char of same type
int checkID(char *id) {
    for (int i = 0; id[i]; i++)
        if (!isalnum(id[i]))
            return 0;
    return 1;
}

//returns 1 if any duplicate id is present
int duplicate(char ids[][20], int count, char *id) {
    for (int i = 0; i < count; i++)
        if (strcmp(ids[i], id) == 0)
            return 1;
    return 0;
}

//check if name string contains all alphabetic characters
int nameValid(char *name) {
    for (int i = 0; name[i]; i++)
        if (!isalpha(name[i]))
            return 0;
    return 1;
}

//check if marks is valid number or not
int checkMarks(int m[], int n) {
    for (int i = 0; i < n; i++)
        if (m[i] < 0 || m[i] > 100)
            return 0;
    return 1;
}

//check grade based on percentage
char getGrade(float percentage) {
    int size = sizeof(gradeTable) / sizeof(Mark);
    for (int i = 0; i < size; i++)
        if (percentage >= gradeTable[i].minPercentage &&
            percentage <= gradeTable[i].maxPercentage)
            return gradeTable[i].grade;
    return 'F';
}


//Grade percentage
float computeCGPA(char grade) {
    switch (grade) {
        case 'A': return 10.0;
        case 'B': return 9.0;
        case 'C': return 8.0;
        case 'D': return 7.0;
        case 'E': return 6.0;
        default:  return 0.0;
    }
}
