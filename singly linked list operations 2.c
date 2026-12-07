
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *createNode(int value)
{
    struct node *newNode;

    newNode = (struct node *)malloc(sizeof(struct node));

    newNode->data = value;
    newNode->next = NULL;

    return newNode;
}

struct node *insert(struct node *head, int value)
{
    struct node *newNode = createNode(value);
    struct node *temp;

    if(head == NULL)
        return newNode;

    temp = head;

    while(temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;

    return head;
}

void display(struct node *head)
{
    struct node *temp = head;

    if(head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

struct node *sortList(struct node *head)
{
    struct node *i, *j;
    int temp;

    for(i = head; i != NULL; i = i->next)
    {
        for(j = i->next; j != NULL; j = j->next)
        {
            if(i->data > j->data)
            {
                temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }

    return head;
}

struct node *reverse(struct node *head)
{
    struct node *prev = NULL;
    struct node *current = head;
    struct node *next = NULL;

    while(current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    return prev;
}

struct node *concatenate(struct node *head1,
                         struct node *head2)
{
    struct node *temp;

    if(head1 == NULL)
        return head2;

    temp = head1;

    while(temp->next != NULL)
        temp = temp->next;

    temp->next = head2;

    return head1;
}

int main()
{
    struct node *head1 = NULL;
    struct node *head2 = NULL;

    int n, i, value, choice;

    printf("Enter number of nodes in List 1: ");
    scanf("%d", &n);

    printf("Enter elements of List 1:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &value);
        head1 = insert(head1, value);
    }

    printf("\nEnter number of nodes in List 2: ");
    scanf("%d", &n);

    printf("Enter elements of List 2:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &value);
        head2 = insert(head2, value);
    }

    do
    {
        printf("\n--- LINKED LIST OPERATIONS ---\n");
        printf("1. Display Lists\n");
        printf("2. Sort List 1\n");
        printf("3. Reverse List 1\n");
        printf("4. Concatenate Lists\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("List 1: ");
                display(head1);

                printf("List 2: ");
                display(head2);
                break;

            case 2:
                head1 = sortList(head1);
                printf("Sorted List 1: ");
                display(head1);
                break;

            case 3:
                head1 = reverse(head1);
                printf("Reversed List 1: ");
                display(head1);
                break;

            case 4:
                head1 = concatenate(head1, head2);
                head2 = NULL;

                printf("Concatenated List: ");
                display(head1);
                break;

            case 5:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 5);

    return 0;
}
