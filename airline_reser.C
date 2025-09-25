#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store passenger details
struct Passenger {
    char passport[20];
    char name[50];
    char email[50];
    int seatNo;
    char destination[30];
    struct Passenger *next;
};

struct Passenger *head = NULL;
int seatCount = 1;

// Function to collect passenger details
struct Passenger* details() {
    struct Passenger *temp = (struct Passenger*)malloc(sizeof(struct Passenger));
    if (!temp) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    printf("Enter Passport Number: ");
    scanf("%s", temp->passport);
    printf("Enter Name: ");
    scanf("%s", temp->name);
    printf("Enter Email: ");
    scanf("%s", temp->email);
    printf("Enter Destination: ");
    scanf("%s", temp->destination);

    temp->seatNo = seatCount++;
    temp->next = NULL;

    printf("\nReservation successful! Seat No: %d\n", temp->seatNo);
    return temp;
}

// Reserve a seat
void reserve() {
    struct Passenger *newPassenger = details();
    if (head == NULL) {
        head = newPassenger;
    } else {
        struct Passenger *ptr = head;
        while (ptr->next != NULL)
            ptr = ptr->next;
        ptr->next = newPassenger;
    }
}

// Display passenger records
void display() {
    if (head == NULL) {
        printf("\nNo reservations yet!\n");
        return;
    }

    struct Passenger *ptr = head;
    printf("\n--- Passenger Records ---\n");
    while (ptr != NULL) {
        printf("Passport: %s | Name: %s | Email: %s | Seat: %d | Destination: %s\n",
               ptr->passport, ptr->name, ptr->email, ptr->seatNo, ptr->destination);
        ptr = ptr->next;
    }
}

// Cancel reservation
void cancel() {
    char passport[20];
    printf("Enter Passport Number to cancel reservation: ");
    scanf("%s", passport);

    struct Passenger *ptr = head, *prev = NULL;

    while (ptr != NULL && strcmp(ptr->passport, passport) != 0) {
        prev = ptr;
        ptr = ptr->next;
    }

    if (ptr == NULL) {
        printf("No record found with passport number %s!\n", passport);
        return;
    }

    if (prev == NULL) {
        head = ptr->next;
    } else {
        prev->next = ptr->next;
    }

    printf("Reservation with passport %s cancelled successfully!\n", passport);
    free(ptr);
}

// Save records to file
void savefile() {
    FILE *fp = fopen("mufti_records.txt", "w");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    struct Passenger *ptr = head;
    while (ptr != NULL) {
        fprintf(fp, "%s %s %s %d %s\n",
                ptr->passport, ptr->name, ptr->email,
                ptr->seatNo, ptr->destination);
        ptr = ptr->next;
    }

    fclose(fp);
    printf("Records saved to mufti_records.txt\n");
}

// Main menu
int main() {
    int choice;

    while (1) {
        printf("\n--- Airline Reservation System ---\n");
        printf("1. Reserve Ticket\n");
        printf("2. Cancel Reservation\n");
        printf("3. Display Records\n");
        printf("4. Save Records\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: reserve(); break;
            case 2: cancel(); break;
            case 3: display(); break;
            case 4: savefile(); break;
            case 5: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}
