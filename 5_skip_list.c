#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LEVEL 6      // Maximum levels
#define P 0.5            // Probability for random level

/* Node structure */
typedef struct Node {
    int key;
    struct Node** forward;
} Node;

/* Skip List structure */
typedef struct SkipList {
    int level;
    Node* header;
} SkipList;

/* Create node */
Node* createNode(int key, int level)
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = key;

    newNode->forward = (Node**)malloc(sizeof(Node*) * (level + 1));

    for (int i = 0; i <= level; i++)
        newNode->forward[i] = NULL;

    return newNode;
}

/* Create skip list */
SkipList* createSkipList()
{
    SkipList* list = (SkipList*)malloc(sizeof(SkipList));
    list->level = 0;

    list->header = createNode(-1, MAX_LEVEL);

    for (int i = 0; i <= MAX_LEVEL; i++)
        list->header->forward[i] = NULL;

    return list;
}

/* Random level generator */
int randomLevel()
{
    int level = 0;
    while ((rand() / (double)RAND_MAX) < P && level < MAX_LEVEL)
        level++;

    return level;
}

/* Insert */
void insert(SkipList* list, int key)
{
    Node* update[MAX_LEVEL + 1];
    Node* current = list->header;

    for (int i = list->level; i >= 0; i--)
    {
        while (current->forward[i] != NULL &&
               current->forward[i]->key < key)
            current = current->forward[i];

        update[i] = current;
    }

    current = current->forward[0];

    if (current == NULL || current->key != key)
    {
        int rlevel = randomLevel();

        if (rlevel > list->level)
        {
            for (int i = list->level + 1; i <= rlevel; i++)
                update[i] = list->header;

            list->level = rlevel;
        }

        Node* newNode = createNode(key, rlevel);

        for (int i = 0; i <= rlevel; i++)
        {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
    }
}

/* Search */
int search(SkipList* list, int key)
{
    Node* current = list->header;

    for (int i = list->level; i >= 0; i--)
    {
        while (current->forward[i] &&
               current->forward[i]->key < key)
            current = current->forward[i];
    }

    current = current->forward[0];

    if (current && current->key == key)
        return 1;

    return 0;
}

/* Delete */
void deleteKey(SkipList* list, int key)
{
    Node* update[MAX_LEVEL + 1];
    Node* current = list->header;

    for (int i = list->level; i >= 0; i--)
    {
        while (current->forward[i] &&
               current->forward[i]->key < key)
            current = current->forward[i];

        update[i] = current;
    }

    current = current->forward[0];

    if (current && current->key == key)
    {
        for (int i = 0; i <= list->level; i++)
        {
            if (update[i]->forward[i] != current)
                break;

            update[i]->forward[i] = current->forward[i];
        }

        free(current->forward);
        free(current);

        while (list->level > 0 &&
               list->header->forward[list->level] == NULL)
            list->level--;
    }
}

/* Display */
void display(SkipList* list)
{
    printf("\nSkip List:\n");

    for (int i = list->level; i >= 0; i--)
    {
        Node* node = list->header->forward[i];
        printf("Level %d: ", i);

        while (node != NULL)
        {
            printf("%d ", node->key);
            node = node->forward[i];
        }
        printf("\n");
    }
}

/* Main */
int main()
{
    srand(time(NULL));

    SkipList* list = createSkipList();

    insert(list, 3);
    insert(list, 6);
    insert(list, 7);
    insert(list, 9);
    insert(list, 12);
    insert(list, 19);

    display(list);

    printf("\nSearch 9: %s\n", search(list, 9) ? "Found" : "Not Found");

    deleteKey(list, 9);
    printf("\nAfter deleting 9:\n");
    display(list);

    return 0;
}
