#include <stdio.h>
#include <string.h>

#define SHOWS 6
#define ROWS 5
#define COLS 10

void viewShowtimes();
void viewViewSeatMaps(int show);
void bookseat();
void cancelSeat();
void searchBookings();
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


void searchBooking() {

}

void revenueReport() {

}

int main() {
    int choice;
    int s, r, c;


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
            searchBooking();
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
