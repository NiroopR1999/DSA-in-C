#include <stdio.h>

// pointer = A variable that stores the memory address of another variable.
// Benefit: They help avoid wasting memory by allowing you to pass
// address of a large data structure instead of copying the entire data.
int pass_by_value(int age)
{
    age++;
}
int pass_by_reference(int *age)
{
    (*age)++;
}
void main()
{
    int age = 25;
    printf("%d\n", age);
    pass_by_value(age);
    printf("%d\n", age);
    pass_by_reference(&age);
    printf("%d\n", age);
    int *p = &age;
    pass_by_reference(p);
    printf("%d\n", age);
}