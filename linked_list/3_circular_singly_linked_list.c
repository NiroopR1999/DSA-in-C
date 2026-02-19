#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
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
    newNode->next = newNode;
    return newNode;
}

/* Helper: Get Last Node */
struct Node* getLastNode()
{
    if (head == NULL)
        return NULL;

    struct Node* temp = head;
    while (temp->next != head)
        temp = temp->next;

    return temp;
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
    do
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != head);

    printf("(head)\n");
}

/* 3. Insert at Beginning */
void insertAtBeginning(int value)
{
    struct Node* newNode = createNode(value);

    if (head == NULL)
    {
        head = newNode;
        return;
    }

    struct Node* last = getLastNode();
    newNode->next = head;
    last->next = newNode;
    head = newNode;
}

/* 4. Insert at End */
void insertAtEnd(int value)
{
    if (head == NULL)
    {
        insertAtBeginning(value);
        return;
    }

    struct Node* newNode = createNode(value);
    struct Node* last = getLastNode();

    last->next = newNode;
    newNode->next = head;
}

/* 5. Insert at Position */
void insertAtPosition(int value, int position)
{
    if (position == 1)
    {
        insertAtBeginning(value);
        return;
    }

    struct Node* temp = head;

    for (int i = 1; i < position - 1 && temp->next != head; i++)
        temp = temp->next;

    if (temp->next == head && position > countNodes() + 1)
    {
        printf("Invalid position!\n");
        return;
    }

    struct Node* newNode = createNode(value);
    newNode->next = temp->next;
    temp->next = newNode;
}

/* 6. Delete from Beginning */
void deleteFromBeginning()
{
    if (head == NULL)
        return;

    if (head->next == head)
    {
        free(head);
        head = NULL;
        return;
    }

    struct Node* last = getLastNode();
    struct Node* temp = head;

    head = head->next;
    last->next = head;

    free(temp);
}

/* 7. Delete from End */
void deleteFromEnd()
{
    if (head == NULL)
        return;

    if (head->next == head)
    {
        free(head);
        head = NULL;
        return;
    }

    struct Node* temp = head;

    while (temp->next->next != head)
        temp = temp->next;

    struct Node* last = temp->next;
    temp->next = head;

    free(last);
}

/* 8. Delete by Value */
void deleteByValue(int value)
{
    if (head == NULL)
        return;

    struct Node* temp = head;
    struct Node* prev = NULL;

    do
    {
        if (temp->data == value)
        {
            if (temp->next == head && prev == NULL)
            {
                free(head);
                head = NULL;
                return;
            }

            if (temp == head)
            {
                deleteFromBeginning();
                return;
            }

            prev->next = temp->next;
            free(temp);
            return;
        }

        prev = temp;
        temp = temp->next;

    } while (temp != head);

    printf("Value not found.\n");
}

/* 9. Delete at Position */
void deleteAtPosition(int position)
{
    if (head == NULL)
        return;

    if (position == 1)
    {
        deleteFromBeginning();
        return;
    }

    struct Node* temp = head;
    struct Node* prev = NULL;

    for (int i = 1; i < position && temp->next != head; i++)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp->next == head && position > countNodes())
    {
        printf("Invalid position.\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
}

/* 10. Search */
void search(int value)
{
    if (head == NULL)
        return;

    struct Node* temp = head;
    int position = 1;

    do
    {
        if (temp->data == value)
        {
            printf("Found at position %d\n", position);
            return;
        }
        temp = temp->next;
        position++;
    } while (temp != head);

    printf("Value not found.\n");
}

/* 11. Count Nodes */
int countNodes()
{
    if (head == NULL)
        return 0;

    int count = 0;
    struct Node* temp = head;

    do
    {
        count++;
        temp = temp->next;
    } while (temp != head);

    return count;
}

/* 12. Update Node Value */
void updateValue(int oldValue, int newValue)
{
    if (head == NULL)
        return;

    struct Node* temp = head;

    do
    {
        if (temp->data == oldValue)
        {
            temp->data = newValue;
            printf("Updated successfully.\n");
            return;
        }
        temp = temp->next;
    } while (temp != head);

    printf("Value not found.\n");
}

/* 13. Reverse List */
void reverseList()
{
    if (head == NULL || head->next == head)
        return;

    struct Node* prev = NULL;
    struct Node* current = head;
    struct Node* nextNode;

    struct Node* last = getLastNode();

    do
    {
        nextNode = current->next;
        current->next = prev;
        prev = current;
        current = nextNode;
    } while (current != head);

    head->next = prev;
    head = prev;
}

/* 14. Find Middle */
void findMiddle()
{
    if (head == NULL)
        return;

    struct Node* slow = head;
    struct Node* fast = head;

    while (fast->next != head && fast->next->next != head)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    printf("Middle element: %d\n", slow->data);
}

/* 15. Detect Loop */
void detectLoop()
{
    if (head == NULL)
    {
        printf("No loop detected.\n");
        return;
    }

    printf("Loop detected (Circular structure).\n");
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
    struct Node* last = getLastNode();
    if (last != NULL)
        printf("Last element: %d\n", last->data);
}

/* 19. Clear Entire List */
void clearList()
{
    if (head == NULL)
        return;

    struct Node* temp = head->next;

    while (temp != head)
    {
        struct Node* next = temp->next;
        free(temp);
        temp = next;
    }

    free(head);
    head = NULL;

    printf("List cleared.\n");
}

/* Main for Testing */
int main()
{
    insertAtEnd(10);
    insertAtEnd(20);
    insertAtEnd(30);
    display();

    insertAtBeginning(5);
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
