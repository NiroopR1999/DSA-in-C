#include <stdio.h>
#include <stdlib.h>

int main()
{
    int number;

    printf("Enter the number of players: ");
    scanf("%d", &number);

    int *scores= malloc(number*sizeof(int));

    if(scores==NULL)
    {   
        printf("Memory allocation failed!!");
        return 1;
    }

    for(int i=0;i<number;i++)
    {
        printf("Current scores in the memory for player #%d is %d: \n",i+1, scores[i]);
    }

    for(int i=0;i<number;i++)
    {
        printf("Enter the score for player #%d: ",i+1);
        scanf("%d",&scores[i]);
    }

     for(int i=0;i<number;i++)
    {
        printf("Current scores in the memory for player #%d is %d\n",i+1, scores[i]);
    }

    free(scores);
    scores=NULL;
    return 1;
}