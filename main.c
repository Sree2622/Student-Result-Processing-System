#include "student.h"
#include <string.h>

int main() {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        printf("File not found\n");
        return 1;
    }

    char ids[MAX][20], names[MAX][50];
    int marks[MAX][SUBJECTS];
    int idCount = 0;

    char id[20], name[50];
    int stdscore[COMPONENTS];

    fscanf(fp, "%*[^\n]\n"); 
    while (fscanf(fp,
        "%[^,],%[^,],%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",
        id, name,
        &stdscore[0], &stdscore[1], &stdscore[2], &stdscore[3],
        &stdscore[4], &stdscore[5], &stdscore[6], &stdscore[7],
        &stdscore[8], &stdscore[9]) == 12) {

        int valid = 0;// valid 0 means no error

        if (!checkID(id) || duplicate(ids, idCount, id))
            valid = 1; // valid 1 means there is an error in ID
        else if (!nameValid(name))
            valid = 2; // valid 2 means there is an error in Name
        else if (!checkMarks(stdscore, COMPONENTS))
            valid = 3; // valid 3 means there is an error in Marks

        if (valid != 0) {
            printf("Error in record: %s, %s\n", id, name);
            continue;
        }

        int subjectMarks[SUBJECTS];
        for (int i = 0, j = 0; i < SUBJECTS; i++, j += 2)
            subjectMarks[i] = stdscore[j] + stdscore[j + 1];

        strcpy(ids[idCount], id);
        strcpy(names[idCount], name);
        for (int i = 0; i < SUBJECTS; i++)
            marks[idCount][i] = subjectMarks[i];

        idCount++;
    }
    fclose(fp);

    float percentages[MAX], cgpa[MAX];
    char grades[MAX];
    float sum = 0, high = 0, low = 100;
    int gradeCount[6] = {0};

    for (int i = 0; i < idCount; i++) {
        int total = 0;
        for (int j = 0; j < SUBJECTS; j++)
            total += marks[i][j];

        percentages[i] = (float)total / SUBJECTS;
        grades[i] = getGrade(percentages[i]);
        cgpa[i] = computeCGPA(grades[i]);

        sum += percentages[i];
        if (percentages[i] > high) high = percentages[i];
        if (percentages[i] < low) low = percentages[i];

        gradeCount[grades[i] - 'A']++;
    }

    printf("\nID        Name       Algo KRR OS  GT  DS  %%     Grade CGPA\n");
    for (int i = 0; i < idCount; i++) {
        printf("%-10s %-10s", ids[i], names[i]);
        for (int j = 0; j < SUBJECTS; j++)
            printf(" %-3d", marks[i][j]);
        printf(" %6.2f   %c    %.1f\n",
               percentages[i], grades[i], cgpa[i]);
    }

    printf("\nClass Avg: %.2f\nHighest: %.2f\nLowest: %.2f\n",
           sum / idCount, high, low);

    return 0;
}
