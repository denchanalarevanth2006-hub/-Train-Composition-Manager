#include <stdio.h>
#include <stdlib.h>

// Structure for a train compartment
struct Compartment {
    int number;
    struct Compartment* next;
};

// Function to create a new compartment
struct Compartment* createCompartment(int number) {
    struct Compartment* newCompartment = (struct Compartment*)malloc(sizeof(struct Compartment));
    newCompartment->number = number;
    newCompartment->next = NULL;
    return newCompartment;
}

// Add compartment at the front
void addFront(struct Compartment** head, int number) {
    struct Compartment* newCompartment = createCompartment(number);
    newCompartment->next = *head;
    *head = newCompartment;
    printf("Compartment %d added at the front.\n", number);
}

// Add compartment at the rear
void addRear(struct Compartment** head, int number) {
    struct Compartment* newCompartment = createCompartment(number);
    if (*head == NULL) {
        *head = newCompartment;
    } else {
        struct Compartment* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newCompartment;
    }
    printf("Compartment %d added at the rear.\n", number);
}

// Remove compartment from the front
void removeFront(struct Compartment** head) {
    if (*head == NULL) {
        printf("Train is empty. No compartments to remove.\n");
        return;
    }
    struct Compartment* temp = *head;
    *head = (*head)->next;
    printf("Compartment %d removed from the front.\n", temp->number);
    free(temp);
}

// Remove compartment from the rear
void removeRear(struct Compartment** head) {
    if (*head == NULL) {
        printf("Train is empty. No compartments to remove.\n");
        return;
    }
    if ((*head)->next == NULL) {
        printf("Compartment %d removed from the rear.\n", (*head)->number);
        free(*head);
        *head = NULL;
        return;
    }
    struct Compartment* temp = *head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    printf("Compartment %d removed from the rear.\n", temp->next->number);
    free(temp->next);
    temp->next = NULL;
}

// Display train composition
void displayTrain(struct Compartment* head) {
    if (head == NULL) {
        printf("Train is empty.\n");
        return;
    }
    printf("Current train composition: ");
    struct Compartment* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->number);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Main menu
int main() {
    struct Compartment* train = NULL;
    int choice, number;

    while (1) {
        printf("\n===== Train Composition Manager =====\n");
        printf("1. Add Compartment at Front\n");
        printf("2. Add Compartment at Rear\n");
        printf("3. Remove Compartment from Front\n");
        printf("4. Remove Compartment from Rear\n");
        printf("5. Display Train Composition\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter compartment number: ");
                scanf("%d", &number);
                addFront(&train, number);
                break;
            case 2:
                printf("Enter compartment number: ");
                scanf("%d", &number);
                addRear(&train, number);
                break;
            case 3:
                removeFront(&train);
                break;
            case 4:
                removeRear(&train);
                break;
            case 5:
                displayTrain(train);
                break;
            case 6:
                printf("Exiting Train Composition Manager. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter 1-6.\n");
        }
    }

    return 0;
}


