#include <stdio.h>
#include <stdlib.h>

#define SIZE 10  


struct node {
    int key;
    struct node* next;
};


struct node* hashTable[SIZE];


void init() {
    for (int i = 0; i < SIZE; i++) {
        hashTable[i] = NULL;
    }
}


int hashFunction(int key) {
    return key % SIZE;
}


void insert(int key) {
    int index = hashFunction(key);

    struct node* newNode = (struct node*)malloc(sizeof(struct node));
    newNode->key = key;
    newNode->next = NULL;

    
    if (hashTable[index] == NULL) {
        hashTable[index] = newNode;
    } else {
        newNode->next = hashTable[index];
        hashTable[index] = newNode;
    }

    printf("Key %d inserted at index %d\n", key, index);
}


void search(int key) {
    int index = hashFunction(key);
    struct node* temp = hashTable[index];

    while (temp != NULL) {
        if (temp->key == key) {
            printf("Key %d found at index %d\n", key, index);
            return;
        }
        temp = temp->next;
    }

    printf("Key %d not found\n", key);
}


void display() {
    printf("\nHash Table:\n");

    for (int i = 0; i < SIZE; i++) {
        printf("[%d] -> ", i);

        struct node* temp = hashTable[i];
        while (temp != NULL) {
            printf("%d -> ", temp->key);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}


int main() {
    int choice, key;

    init();

    while (1) {
        printf("\n--- Hash Table Menu ---\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Display\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter key to insert: ");
                scanf("%d", &key);
                insert(key);
                break;

            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);
                search(key);
                break;

            case 3:
                display();
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}