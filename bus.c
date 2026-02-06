#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUSES 3
#define SEATS 10

// ---------------- STRUCTURE ----------------
struct BST {
    int reservationNo;
    char name[50];
    int busNo;
    int seatNo;
    struct BST *left, *right;
};

struct BST *root = NULL;

// Seat matrix
int busSeat[MAX_BUSES][SEATS] = {0};

// ---------------- FUNCTION DECLARATIONS ----------------
struct BST* insert(struct BST *node, int rno, char name[], int bus, int seat);
struct BST* search(struct BST *node, int rno);
struct BST* deleteNode(struct BST *root, int rno);

void bookTicket();
void cancelTicket();
void reservationInfo();
void displaySeats();
void busList();

// ---------------- INSERT INTO BST ----------------
struct BST* insert(struct BST *node, int rno, char name[], int bus, int seat) {
    if (node == NULL) {
        struct BST *temp = (struct BST*)malloc(sizeof(struct BST));
        temp->reservationNo = rno;
        strcpy(temp->name, name);
        temp->busNo = bus;
        temp->seatNo = seat;
        temp->left = temp->right = NULL;
        return temp;
    }

    if (rno < node->reservationNo)
        node->left = insert(node->left, rno, name, bus, seat);
    else
        node->right = insert(node->right, rno, name, bus, seat);

    return node;
}

// ---------------- SEARCH ----------------
struct BST* search(struct BST *node, int rno) {
    if (node == NULL || node->reservationNo == rno)
        return node;

    if (rno < node->reservationNo)
        return search(node->left, rno);
    else
        return search(node->right, rno);
}

// ---------------- BUS LIST ----------------
void busList() {
    printf("\nAvailable Buses:\n");
    printf("1. Bus 1 -> Delhi\n");
    printf("2. Bus 2 -> Jaipur\n");
    printf("3. Bus 3 -> Agra\n");
}

// ---------------- DISPLAY SEATS ----------------
void displaySeats() {
    int bus;
    printf("\nEnter Bus Number (1-3): ");
    scanf("%d", &bus);

    if (bus < 1 || bus > 3) {
        printf("Invalid bus number\n");
        return;
    }

    printf("\nSeat Status (0 = Available, 1 = Booked)\n");
    for (int i = 0; i < SEATS; i++) {
        printf("Seat %d : %d\n", i + 1, busSeat[bus - 1][i]);
    }
}

// ---------------- BOOK TICKET ----------------
void bookTicket() {
    int bus, seat, rno;
    char name[50];

    busList();

    printf("\nEnter Bus Number: ");
    scanf("%d", &bus);

    printf("Enter Seat Number (1-10): ");
    scanf("%d", &seat);

    if (busSeat[bus - 1][seat - 1] == 1) {
        printf("Seat already booked!\n");
        return;
    }

    printf("Enter Reservation Number: ");
    scanf("%d", &rno);

    printf("Enter Passenger Name: ");
    scanf(" %[^\n]", name);

    busSeat[bus - 1][seat - 1] = 1;
    root = insert(root, rno, name, bus, seat);

    printf("\nTicket Booked Successfully!\n");
}

// ---------------- CANCEL TICKET ----------------
void cancelTicket() {
    int rno;
    printf("\nEnter Reservation Number to Cancel: ");
    scanf("%d", &rno);

    struct BST *temp = search(root, rno);
    if (temp == NULL) {
        printf("Reservation not found!\n");
        return;
    }

    busSeat[temp->busNo - 1][temp->seatNo - 1] = 0;
    root = deleteNode(root, rno);

    printf("Ticket Cancelled Successfully!\n");
}

// ---------------- DELETE NODE ----------------
struct BST* minValueNode(struct BST* node) {
    struct BST* current = node;
    while (current && current->left != NULL)
        current = current->left;
    return current;
}

struct BST* deleteNode(struct BST* root, int rno) {
    if (root == NULL) return root;

    if (rno < root->reservationNo)
        root->left = deleteNode(root->left, rno);
    else if (rno > root->reservationNo)
        root->right = deleteNode(root->right, rno);
    else {
        if (root->left == NULL) {
            struct BST* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct BST* temp = root->left;
            free(root);
            return temp;
        }

        struct BST* temp = minValueNode(root->right);
        root->reservationNo = temp->reservationNo;
        strcpy(root->name, temp->name);
        root->busNo = temp->busNo;
        root->seatNo = temp->seatNo;
        root->right = deleteNode(root->right, temp->reservationNo);
    }
    return root;
}

// ---------------- RESERVATION INFO ----------------
void reservationInfo() {
    int rno;
    printf("\nEnter Reservation Number: ");
    scanf("%d", &rno);

    struct BST *temp = search(root, rno);
    if (temp == NULL) {
        printf("Reservation not found!\n");
        return;
    }

    printf("\nPassenger Name : %s", temp->name);
    printf("\nBus Number     : %d", temp->busNo);
    printf("\nSeat Number    : %d\n", temp->seatNo);
}

// ---------------- MAIN ----------------
int main() {
    int choice;

    do {
        printf("\n===== BUS RESERVATION SYSTEM =====\n");
        printf("1. View Bus List\n");
        printf("2. Book Ticket\n");
        printf("3. Cancel Ticket\n");
        printf("4. Seat Status\n");
        printf("5. Reservation Info\n");
        printf("0. Exit\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: busList(); break;
            case 2: bookTicket(); break;
            case 3: cancelTicket(); break;
            case 4: displaySeats(); break;
            case 5: reservationInfo(); break;
            case 0: printf("Thank You!\n"); break;
            default: printf("Invalid Choice!\n");
        }
    } while (choice != 0);

    return 0;
}
