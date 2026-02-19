#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *head = NULL;

// Create Node
struct Node *createNode(int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
        // exit(1); immediately terminates the entire program.
        // Convention:
        // exit(0); → Success (normal termination)
        // exit(1); → Error / abnormal termination
        // Any non-zero value → Indicates failure
        // Why Not Just Use return?
        // Because:
        // return only exits the current function.
        // exit() stops the entire program, no matter where it is called.
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

// Display
void display()
{
    struct Node *temp = head;

    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    while (temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

//////////////// INSERT //////////////////

// Insert at Beginning
void insertAtBeginning(int value)
{
    struct Node *newNode = createNode(value);
    newNode->next = head;
    head = newNode;
}

// Insert at End
void insertAtEnd(int value)
{
    struct Node *newNode = createNode(value);

    if (head == NULL)
    {
        head = newNode;
        return;
    }

    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

// Insert at Position
void insertAtPosition(int value, int pos)
{
    if (pos <= 0)
    {
        printf("Invalid position\n");
        return;
    }

    if (pos == 1)
    {
        insertAtBeginning(value);
        return;
    }

    struct Node *newNode = createNode(value);
    struct Node *temp = head;

    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Invalid position\n");
        free(newNode);
        return;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

//////////////// DELETE //////////////////

// Delete from Beginning
void deleteFromBeginning()
{
    if (head == NULL)
        return;

    struct Node *temp = head;
    head = head->next;
    free(temp);
}

// Delete from End
void deleteFromEnd()
{
    if (head == NULL)
        return;

    if (head->next == NULL)
    {
        free(head);
        head = NULL;
        return;
    }

    struct Node *temp = head;
    while (temp->next->next != NULL)
        temp = temp->next;

    free(temp->next);
    temp->next = NULL;
}

// Delete by Value
void deleteByValue(int value)
{
    if (head == NULL)
        return;

    struct Node *temp = head;
    struct Node *prev = NULL;

    if (temp->data == value)
    {
        head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->data != value)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Value not found\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
}

// Delete at Position
void deleteAtPosition(int pos)
{
    if (head == NULL || pos <= 0)
        return;

    if (pos == 1)
    {
        deleteFromBeginning();
        return;
    }

    struct Node *temp = head;
    struct Node *prev = NULL;

    for (int i = 1; i < pos && temp != NULL; i++)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Invalid position\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
}

//////////////// SEARCH //////////////////

void search(int value)
{
    struct Node *temp = head;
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

    printf("Not found\n");
}

int countNodes()
{
    int count = 0;
    struct Node *temp = head;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

void update(int oldValue, int newValue)
{
    struct Node *temp = head;

    while (temp != NULL)
    {
        if (temp->data == oldValue)
        {
            temp->data = newValue;
            return;
        }
        temp = temp->next;
    }

    printf("Value not found\n");
}

//////////////// EXTRA //////////////////

// Reverse List
void reverse()
{
    struct Node *prev = NULL;
    struct Node *current = head;
    struct Node *next = NULL;

    while (current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    head = prev;
}

// Find Middle
void findMiddle()
{
    if (head == NULL)
        return;

    struct Node *slow = head;
    struct Node *fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    printf("Middle element: %d\n", slow->data);
}

// Detect Loop
int detectLoop()
{
    struct Node *slow = head;
    struct Node *fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
            return 1;
    }
    return 0;
}

// Check Empty
int isEmpty()
{
    return head == NULL;
}

// Get First
int getFirst()
{
    if (head == NULL)
        return -1;
    return head->data;
}

// Get Last
int getLast()
{
    if (head == NULL)
        return -1;

    struct Node *temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    return temp->data;
}

// Clear Entire List
void clearList()
{
    struct Node *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

//////////////// MAIN //////////////////

int main()
{

    insertAtEnd(10);
    insertAtEnd(20);
    insertAtEnd(30);
    insertAtBeginning(5);
    insertAtPosition(15, 3);

    printf("List: ");
    display();

    deleteAtPosition(2);
    deleteByValue(30);

    printf("After Deletions: ");
    display();

    search(15);
    printf("Total Nodes: %d\n", countNodes());

    update(15, 100);
    printf("After Update: ");
    display();

    findMiddle();

    reverse();
    printf("After Reverse: ");
    display();

    printf("First: %d\n", getFirst());
    printf("Last: %d\n", getLast());

    printf("Loop Detected? %s\n", detectLoop() ? "Yes" : "No");

    clearList();
    printf("After Clearing: ");
    display();

    return 0;
}

// RUN THESE CMDS
//  gcc linked_list/1_singly_linked_list.c -o linked_list/1_singly_linked_list
// ./linked_list/1_singly_linked_list

//////////////
// EXTRA NOTES
/////////////

// * `return`
// * `exit()`
// * `_exit()`
// * `abort()`


// # 1️⃣ `return`

// ### What it does:

// Exits the **current function only**.

// If used inside `main()`, it ends the program.

// ### Example:

// ```c
// int main() {
//     return 0;   // Ends program
// }
// ```

// But inside another function:

// ```c
// void test() {
//     return;     // Only exits test()
// }
// ```

// ### Key Point:

// * It does NOT stop the whole program (unless in `main`)
// * It just returns control to the caller

// ---

// # 2️⃣ `exit()`

// Declared in:

// ```c
// #include <stdlib.h>
// ```

// ### What it does:

// * Terminates the entire program immediately
// * Performs cleanup

// ### Cleanup Includes:

// * Flushes output buffers
// * Closes open files
// * Calls functions registered with `atexit()`

// Example:

// ```c
// exit(EXIT_FAILURE);
// ```

// ### Use when:

// * Fatal error
// * Cannot safely continue

// ---

// # 3️⃣ `_exit()`

// Declared in:

// ```c
// #include <unistd.h>
// ```

// ### What it does:

// * Terminates program immediately
// * NO cleanup
// * NO flushing of buffers
// * NO calling `atexit()` handlers

// It directly returns control to the OS.

// ### Why does this exist?

// Used in:

// * Low-level system programming
// * After `fork()` in Unix systems
// * When you want to avoid flushing shared buffers

// Example scenario:

// ```c
// if (fork() == 0) {
//     _exit(0);  // Child exits immediately
// }
// ```

// ---

// # 4️⃣ `abort()`

// Declared in:

// ```c
// #include <stdlib.h>
// ```

// ### What it does:

// * Immediately terminates program
// * Generates abnormal termination signal
// * Often produces core dump

// Example:

// ```c
// abort();
// ```

// ### Used for:

// * Serious internal logic errors
// * Debugging
// * Assertion failures

// ---

// # 🔥 Side-by-Side Comparison

// | Function  | Ends Program          | Cleans Up     | Flushes Buffers | Typical Use         |
// | --------- | --------------------- | ------------- | --------------- | ------------------- |
// | `return`  | Only current function | No            | No              | Normal control flow |
// | `exit()`  | Yes                   | Yes           | Yes             | Fatal errors        |
// | `_exit()` | Yes                   | No            | No              | System-level / fork |
// | `abort()` | Yes                   | No (abnormal) | No              | Crash intentionally |

// ---

// # 🧠 Important Real Difference

// Consider this:

// ```c
// printf("Hello");
// exit(0);
// ```

// Output will appear because `exit()` flushes buffer.

// But:

// ```c
// printf("Hello");
// _exit(0);
// ```

// You may NOT see "Hello" because buffer isn’t flushed.

// That’s a critical difference.

