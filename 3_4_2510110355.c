// roll no:<2510110355>
// name:<Ranbir Dalip Singh>

#include <stdio.h>

int main()
{
    int a, b, c, d, e, f;

    // Input coefficients
    printf("Enter coefficient of x^0: ");
    scanf("%d", &f);

    printf("Enter coefficient of x^1: ");
    scanf("%d", &e);

    printf("Enter coefficient of x^2: ");
    scanf("%d", &d);

    printf("Enter coefficient of x^3: ");
    scanf("%d", &c);

    printf("Enter coefficient of x^4: ");
    scanf("%d", &b);

    printf("Enter coefficient of x^5: ");
    scanf("%d", &a);

    // Display Polynomial
    printf("\nPolynomial: %d*x^5 + %d*x^4 + %d*x^3 + %d*x^2 + %d*x + %d\n", a, b, c, d, e, f);

    // Compute and display derivative
    printf("Derivative: %d*x^4 + %d*x^3 + %d*x^2 + %d*x + %d\n", 5 * a, 4 * b, 3 * c, 2 * d, e);

    return 0;
}