// roll no:<2510110355>
// name:<Ranbir Dalip Singh>

#include <stdio.h>

int main()
{
    int roll1, roll2, roll3, roll4, roll5;
    int m11, m12, m13, m14, m15;
    int m21, m22, m23, m24, m25;
    int m31, m32, m33, m34, m35;
    int m41, m42, m43, m44, m45;
    int m51, m52, m53, m54, m55;

    float avg1, avg2, avg3, avg4, avg5;

    // Student 1
    printf("Enter roll number for student 1: ");
    scanf("%d", &roll1);
    printf("Enter 5 marks: ");
    scanf("%d %d %d %d %d", &m11, &m12, &m13, &m14, &m15);
    avg1 = (m11 + m12 + m13 + m14 + m15) / 5.0;

    // Student 2
    printf("Enter roll number for student 2: ");
    scanf("%d", &roll2);
    printf("Enter 5 marks: ");
    scanf("%d %d %d %d %d", &m21, &m22, &m23, &m24, &m25);
    avg2 = (m21 + m22 + m23 + m24 + m25) / 5.0;

    // Student 3
    printf("Enter roll number for student 3: ");
    scanf("%d", &roll3);
    printf("Enter 5 marks: ");
    scanf("%d %d %d %d %d", &m31, &m32, &m33, &m34, &m35);
    avg3 = (m31 + m32 + m33 + m34 + m35) / 5.0;

    // Student 4
    printf("Enter roll number for student 4: ");
    scanf("%d", &roll4);
    printf("Enter 5 marks: ");
    scanf("%d %d %d %d %d", &m41, &m42, &m43, &m44, &m45);
    avg4 = (m41 + m42 + m43 + m44 + m45) / 5.0;

    // Student 5
    printf("Enter roll number for student 5: ");
    scanf("%d", &roll5);
    printf("Enter 5 marks: ");
    scanf("%d %d %d %d %d", &m51, &m52, &m53, &m54, &m55);
    avg5 = (m51 + m52 + m53 + m54 + m55) / 5.0;

    // Display
    printf("\nTabular Display:\n");
    printf("Roll: %d   Marks: %d %d %d %d %d   Average= %.1f\n", roll1, m11, m12, m13, m14, m15, avg1);
    printf("Roll: %d   Marks: %d %d %d %d %d   Average= %.1f\n", roll2, m21, m22, m23, m24, m25, avg2);
    printf("Roll: %d   Marks: %d %d %d %d %d   Average= %.1f\n", roll3, m31, m32, m33, m34, m35, avg3);
    printf("Roll: %d   Marks: %d %d %d %d %d   Average= %.1f\n", roll4, m41, m42, m43, m44, m45, avg4);
    printf("Roll: %d   Marks: %d %d %d %d %d   Average= %.1f\n", roll5, m51, m52, m53, m54, m55, avg5);

    return 0;
}