#include <stdio.h>

void main()
{
    int age=26;
    int* p=&age;

    printf("%p\n",&age);
    printf("%d\n",age);
    printf("%p\n",p);
    (*p)++;
    printf("%p\n",p);
    printf("%d\n",age);



}