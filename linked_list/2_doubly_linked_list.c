#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node* prev;
    struct Node* next;
};

struct Node* head = NULL;

/* 1. Create Node */
struct Node* createNode(int value)
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;

    return newNode;
}

/* 2. Display */
void display()
{
    if (head == NULL)
    {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = head;
    while (temp != NULL)
    {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

/* 3. Insert at Beginning */
void insertAtBeginning(int value)
{
    struct Node* newNode = createNode(value);

    if (head != NULL)
        head->prev = newNode;

    newNode->next = head;
    head = newNode;
}

/* 4. Insert at End */
void insertAtEnd(int value)
{
    struct Node* newNode = createNode(value);

    if (head == NULL)
    {
        head = newNode;
        return;
    }

    struct Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}

/* 5. Insert at Position */
void insertAtPosition(int value, int position)
{
    if (position == 1)
    {
        insertAtBeginning(value);
        return;
    }

    struct Node* newNode = createNode(value);
    struct Node* temp = head;

    for (int i = 1; temp != NULL && i < position - 1; i++)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Invalid position!\n");
        return;
    }

    newNode->next = temp->next;
    newNode->prev = temp;

    if (temp->next != NULL)
        temp->next->prev = newNode;

    temp->next = newNode;
}

/* 6. Delete from Beginning */
void deleteFromBeginning()
{
    if (head == NULL)
        return;

    struct Node* temp = head;
    head = head->next;

    if (head != NULL)
        head->prev = NULL;

    free(temp);
}

/* 7. Delete from End */
void deleteFromEnd()
{
    if (head == NULL)
        return;

    struct Node* temp = head;

    while (temp->next != NULL)
        temp = temp->next;

    if (temp->prev != NULL)
        temp->prev->next = NULL;
    else
        head = NULL;

    free(temp);
}

/* 8. Delete by Value */
void deleteByValue(int value)
{
    struct Node* temp = head;

    while (temp != NULL && temp->data != value)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Value not found.\n");
        return;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    free(temp);
}

/* 9. Delete at Position */
void deleteAtPosition(int position)
{
    if (head == NULL)
        return;

    struct Node* temp = head;

    for (int i = 1; temp != NULL && i < position; i++)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Invalid position.\n");
        return;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    free(temp);
}

/* 10. Search */
void search(int value)
{
    struct Node* temp = head;
    int position = 1;

    while (temp != NULL)
    {
        if (temp->data == value)
        {
            printf("Found at position %d\n", position);
            return;
        }
        temp = temp->next;
        position++;
    }

    printf("Value not found.\n");
}

/* 11. Count Nodes */
int countNodes()
{
    int count = 0;
    struct Node* temp = head;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

/* 12. Update Node Value */
void updateValue(int oldValue, int newValue)
{
    struct Node* temp = head;

    while (temp != NULL)
    {
        if (temp->data == oldValue)
        {
            temp->data = newValue;
            printf("Updated successfully.\n");
            return;
        }
        temp = temp->next;
    }

    printf("Value not found.\n");
}

/* 13. Reverse List */
void reverseList()
{
    struct Node* temp = NULL;
    struct Node* current = head;

    while (current != NULL)
    {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }

    if (temp != NULL)
        head = temp->prev;
}

/* 14. Find Middle */
void findMiddle()
{
    if (head == NULL)
        return;

    struct Node* slow = head;
    struct Node* fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    printf("Middle element: %d\n", slow->data);
}

/* 15. Detect Loop */
void detectLoop()
{
    struct Node* slow = head;
    struct Node* fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            printf("Loop detected!\n");
            return;
        }
    }

    printf("No loop detected.\n");
}

/* 16. Check if Empty */
void isEmpty()
{
    if (head == NULL)
        printf("List is empty.\n");
    else
        printf("List is not empty.\n");
}

/* 17. Get First Element */
void getFirst()
{
    if (head != NULL)
        printf("First element: %d\n", head->data);
}

/* 18. Get Last Element */
void getLast()
{
    if (head == NULL)
        return;

    struct Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    printf("Last element: %d\n", temp->data);
}

/* 19. Clear Entire List */
void clearList()
{
    struct Node* temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }

    printf("List cleared.\n");
}

/* Main Function */
int main()
{
    insertAtEnd(10);
    insertAtEnd(20);
    insertAtEnd(30);
    display();

    insertAtBeginning(5);
    display();

    insertAtPosition(15, 3);
    display();

    deleteByValue(20);
    display();

    reverseList();
    display();

    findMiddle();
    printf("Total nodes: %d\n", countNodes());

    clearList();

    return 0;
}
