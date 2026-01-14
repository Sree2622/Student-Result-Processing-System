#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>

//max no of students
//no of subjects

#define MAX 100
#define SUBJECTS 5
#define COMPONENTS 10 //each subject two type of marks so commponents = 10

// Structure used for marks
typedef struct {
    char grade;
    float minPercentage;
    float maxPercentage;
} Mark;

//validation functions 
int checkID(char *id);
int duplicate(char ids[][20], int count, char *id);
int nameValid(char *name);
int checkMarks(int m[], int n);

//grade and cgpa functions
char getGrade(float percentage);
float computeCGPA(char grade);

#endif
