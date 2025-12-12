// roll no:<2510110355>
// name:<Ranbir Dalip Singh>

#include <stdio.h>

int main()
{
    int x, y;

    printf("Enter x coordinate:");
    scanf("%d", &x);

    printf("Enter y coordinate:");
    scanf("%d", &y);

    if (x == 0 && y == 0)
    {
        printf("Point lies on the origin\n");
    }
    else if (x == 0)
    {
        printf("Point lies on y axis\n");
    }
    else if (y == 0)
    {
        printf("Point lies on x axis\n");
    }
    else if (x > 0 && y > 0)
    {
        printf("Point lies in quadrant 1\n ");
    }
    else if (x > 0 && y < 0)
    {
        printf("Point lies in quadrant 2\n");
    }
    else if (x < 0 && y < 0)
    {
        printf("Point lies in quadrant 3\n");
    }
    else if (x < 0 && y > 0)
    {
        printf("Point lies in quadrant 4\n");
    }

    return 0;
}