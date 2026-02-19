#include <stdio.h>
#include <stdlib.h>

int main()
{
    int number;

    printf("Enter the number of players: ");
    scanf("%d", &number);

    if (number <= 0)
        return 1;

    int *scores = malloc(number * sizeof(int));
    if (scores == NULL)
        return 1;

    for (int i = 0; i < number; i++)
    {
        printf("Enter score for player #%d: ", i + 1);
        scanf("%d", &scores[i]);
    }

    int newNumber;
    printf("Enter the updated number of players: ");
    scanf("%d", &newNumber);

    if (newNumber <= 0)
    {
        free(scores);
        return 1;
    }

    int *temp = realloc(scores, newNumber * sizeof(int));
    if (temp == NULL)
    {
        free(scores);
        return 1;
    }

    scores = temp;
    // NOTE:temp and scores now point to the same memory block.
    // you must NOT free temp after scores = temp;
    // temp is not taking extra heap space.
    // It is only taking a tiny amount of stack space (just one pointer).
    // temp is :
    // Just a pointer variable
    // Stored on the stack
    // Usually 8 bytes (on 64-bit system)
    // That’s it.
    // It does NOT allocate new heap memory by itself.
    temp = NULL;
    if (newNumber > number)
    {
        for (int i = number; i < newNumber; i++)
        {
            printf("Enter score for player #%d: ", i + 1);
            scanf("%d", &scores[i]);
        }
    }

    number = newNumber;

    printf("\nUpdated scores:\n");
    for (int i = 0; i < number; i++)
    {
        printf("Player #%d: %d\n", i + 1, scores[i]);
    }

    free(scores);
    return 0;
}
