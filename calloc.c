#include <stdio.h>
#include <stdlib.h>

 // calloc() = Contiguous Allocation.
    //                  Allocates memory dynamically and sets all allocated bytes to 0.
    //                  malloc() is faster, but calloc() leads to less bugs
    //                  calloc(#, size)


int main()
{
    int number;

    printf("Enter the number of players: \n");
    scanf("%d",&number);

    int *scores= calloc(number,sizeof(int));

    if(scores==NULL)
    {
        printf("Memory alocation failed!!");
    }

    for(int i=0;i<number;i++)
    {
        printf("Current score in the memory for player #%d is %d\n",i+1, scores[i]);

    }

    for (int i=0;i<number;i++)
    {
        printf("Enter the score for player #%d: \n",i+1);
        scanf("%d",&scores[i]);
    }

    for(int i=0;i<number;i++)
    {
        printf("Current score of player #%d in the memory is %d\n",i+1,scores[i]);
    }

    free(scores);
    // scores=NULL;
      if(scores==NULL)
    {
        printf("Memory alocation failed!!");
    }
    return 1;
}