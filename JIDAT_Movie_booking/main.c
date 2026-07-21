#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define SHOWS 6
#define ROWS 5
#define COLS 10

void viewShowtimes();
void viewViewSeatMaps(int show);
void bookseat();
void cancelSeat();
void searchBooking(char names[][30], int seats[], float prices[]);
void revenueReport();
float finalPrice(int row,int discount,int isGroup);
float basePrice(int row);








char movieNames[SHOWS][30] = {
    "Inception 3PM", "Inception 6PM",
    "Interstellar 3PM", "Interstellar 6PM",
    "The Matrix 3PM", "The Matrix 6PM"
};


int booked[SHOWS][ROWS][COLS];

char names[SHOWS][ROWS][COLS][30];

float prices[SHOWS][ROWS][COLS];




float basePrice(int row) {

    return 0;
}

float finalPrice(int row, int discount, int isGroup) {

    return 0;
}


void viewShowtimes() {

}

void viewSeatMap(int show) {

}


void bookSeat() {

}

void cancelSeat() {

}


void searchBooking(char names[][30], int seats[], float prices[]) {
    char search[30];
    int found;
    int seatQuery;

    while (1) {
        found = 0;

        printf("Enter name or seat number to search (or type 'exit' to quit): ");
        fgets(search, sizeof(search), stdin);
        search[strcspn(search, "\n")] = '\0';

        if (strcasecmp(search, "exit") == 0) {
            printf("Exiting search.\n");
            break;
        } else if (isdigit((unsigned char)search[0])) {
            // search by seat number
            seatQuery = atoi(search);
            for (int i = 0; i < 5; i++) {
                if (seats[i] == seatQuery) {
                    printf("Found! Seat %d is booked by %s. Price paid: %.2f\n",
                           seats[i], names[i], prices[i]);
                    found = 1;
                    break;
                }
            }
        } else {
            // search by name
            for (int i = 0; i < 5; i++) {
                if (strcasecmp(names[i], search) == 0) {
                    printf("Found! %s is at seat number %d. Price paid: %.2f\n",
                           names[i], seats[i], prices[i]);
                    found = 1;
                    break;
                }
            }
        }

        if (!found && strcasecmp(search, "exit") != 0)
            printf("Booking not found.\n");
    }
}

void revenueReport() {

}

int main() {
    int choice;
    int s, r, c;
    char names[5][30] = {"Alice", "Bob", "Charlie Brown", "David Miller", "Emma"};
    int seats[5] = {1, 2, 3, 4, 5};
    float prices[5] = {500.00, 450.50, 600.00, 550.75, 500.00};

    for (s = 0; s < SHOWS; s++)
        for (r = 0; r < ROWS; r++)
            for (c = 0; c < COLS; c++)
                booked[s][r][c] = 0;

    do {
        printf("\n===== MOVIE BOOKING SYSTEM =====\n");
        printf("1. View Showtimes\n");
        printf("2. View Seat Map\n");
        printf("3. Book a Seat\n");
        printf("4. Cancel a Booking\n");
        printf("5. Search Booking\n");
        printf("6. Revenue Report\n");
        printf("7. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Please enter a number.\n");
            continue;
        }

        if (choice == 1) {
            viewShowtimes();
        } else if (choice == 2) {
            int show;
            viewShowtimes();
            printf("Choose showtime (1-%d): ", SHOWS);
            if (scanf("%d", &show) != 1) {
                while (getchar() != '\n');
                printf("Invalid input.\n");
                continue;
            }
            show = show - 1;   /* user types 1-6, array is 0-5 */
            if (show < 0 || show >= SHOWS)
                printf("No such showtime.\n");
            else
                viewSeatMap(show);
        } else if (choice == 3) {
            bookSeat();
        } else if (choice == 4) {
            cancelSeat();
        } else if (choice == 5) {
            searchBooking(names, seats, prices);
        } else if (choice == 6) {
            revenueReport();
        } else if (choice == 7) {
            printf("Goodbye!\n");
        } else {
            printf("Invalid choice.\n");
        }

    } while (choice != 7);

    return 0;
}

