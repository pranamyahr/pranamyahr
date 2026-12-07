#include <stdio.h>
#include <stdlib.h>

struct node {
    int info;
    struct node *link;
};

typedef struct node *NODE;

// Fixed: Now returns NODE so changes reflect in main
NODE insert_front(int value, NODE first) {
    NODE newnode = (NODE)malloc(sizeof(struct node));
    if (newnode == NULL) {
        printf("Memory allocation failed\n");
        return first;
    }
    newnode->info = value;
    newnode->link = first;
    return newnode;
}

NODE insert_rear(int item, NODE first) {
    NODE temp, cur;
    temp = (NODE)malloc(sizeof(struct node));
    if (temp == NULL) {
        printf("Memory allocation failed\n");
        return first;
    }
    temp->info = item;
    temp->link = NULL;

    if (first == NULL) {
        return temp;
    }

    cur = first;
    while (cur->link != NULL) {
        cur = cur->link;
    }
    cur->link = temp;
    return first;
}

// Fixed: Added NODE parameter, fixed undefined 'head' and '.next' variables
NODE insertPosition(int value, int pos, NODE first) {
    NODE newnode, temp;
    int i;

    if (pos < 1) {
        printf("Invalid position\n");
        return first;
    }

    if (pos == 1) {
        return insert_front(value, first);
    }

    temp = first;
    for (i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->link;
    }

    if (temp == NULL) {
        printf("Invalid position\n");
        return first;
    }

    newnode = (NODE)malloc(sizeof(struct node));
    if (newnode == NULL) {
        printf("Memory allocation failed\n");
        return first;
    }
    newnode->info = value;
    newnode->link = temp->link;
    temp->link = newnode;

    return first;
}

void display(NODE first) {
    NODE temp;
    if (first == NULL) {
        printf("List is empty\n");
        return;
    }
    temp = first;
    while (temp != NULL) {
        printf("%d -> ", temp->info);
        temp = temp->link;
    }
    printf("NULL\n");
}

NODE delete_front(NODE first) {
    NODE temp;
    if (first == NULL) {
        printf("List is empty\n");
        return first;
    }
    temp = first;
    printf("Deleted element is %d\n", first->info);
    first = first->link;
    free(temp);
    return first;
}

NODE delete_rear(NODE first) {
    NODE cur, prev;
    if (first == NULL) {
        printf("List is empty\n");
        return first;
    }
    if (first->link == NULL) {
        printf("Deleted element is %d\n", first->info);
        free(first);
        return NULL;
    }
    prev = NULL;
    cur = first;
    while (cur->link != NULL) {
        prev = cur;
        cur = cur->link;
    }
    printf("Deleted element is %d\n", cur->info);
    prev->link = NULL;
    free(cur);
    return first;
}

// Fixed: Added missing semicolon, now returns NODE to handle structural changes cleanly
NODE deletepos(NODE first, int position) {
    if (first == NULL) {
        printf("List is empty. Nothing to delete.\n");
        return NULL;
    }

    NODE temp = first; // Fixed missing semicolon

    if (position == 1) {
        first = temp->link;
        printf("Deleted element is %d\n", temp->info);
        free(temp);
        return first;
    }

    for (int i = 1; temp != NULL && i < position - 1; i++) {
        temp = temp->link;
    }

    if (temp == NULL || temp->link == NULL) {
        printf("Position %d is out of bounds.\n", position);
        return first;
    }

    NODE targetNode = temp->link;
    NODE nextNode = targetNode->link;
    printf("Deleted element is %d\n", targetNode->info);
    free(targetNode);
    temp->link = nextNode;

    return first;
}

int main() {
    NODE first = NULL;
    int choice, item, pos;

    while (1) {
        printf("\n--- SINGLY LINKED LIST ---\n");
        printf("1. Insert at rear\n");
        printf("2. Insert at front\n");
        printf("3. Insert at position\n");
        printf("4. Delete from front\n");
        printf("5. Delete from rear\n");
        printf("6. Delete from position\n");
        printf("7. Display\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter item: ");
                scanf("%d", &item);
                first = insert_rear(item, first);
                break;
            case 2:
                printf("Enter item: ");
                scanf("%d", &item);
                first = insert_front(item, first); // Fixed call mapping
                break;
            case 3:
                printf("Enter item and position: ");
                scanf("%d %d", &item, &pos);
                first = insertPosition(item, pos, first);
                break;
            case 4:
                first = delete_front(first);
                break;
            case 5:
                first = delete_rear(first);
                break;
            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                first = deletepos(first, pos);
                break;
            case 7:
                display(first);
                break;
            case 8:
                // Clean up remaining memory before exiting
                while(first != NULL) {
                    first = delete_front(first);
                }
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
}
