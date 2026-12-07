#include <stdio.h>
#define MAX 5

int queue[MAX];
int front = -1, rear = -1;


void insert()
{
    int item;
    if(front == (rear + 1) % MAX)
    {
        printf("Queue Overflow\n");
    }
    else
    {
        printf("Enter element: ");
        scanf("%d", &item);

        if(front == -1)
        {
            front = 0;
            rear = 0;
        }
        else
        {
            rear = (rear + 1) % MAX;
        }

        queue[rear] = item;
        printf("Element inserted successfully\n");
    }
}


void delete()
{
    if(front == -1)
    {
        printf("Queue Underflow\n");
    }
    else
    {
        printf("Deleted element = %d\n", queue[front]);

        if(front == rear)
        {
            front = -1;
            rear = -1;
        }
        else
        {
            front = (front + 1) % MAX;
        }
    }
}


void display()
{
    int i;
    if(front == -1)
    {
        printf("Queue is Empty\n");
    }
    else
    {
        printf("Queue elements are:\n");

        i = front;

        while(1)
        {
            printf("%d ", queue[i]);
            if(i == rear)
                break;

            i = (i + 1) % MAX;
        }
        printf("\n");
    }
}


int main()
{
    int choice;

    while(1)
    {
        printf("\n1. Insert");
        printf("\n2. Delete");
        printf("\n3. Display");
        printf("\n4. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                insert();
                break;

            case 2:
                delete();
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid Choice\n");
        }
    }
    return 0;
}
