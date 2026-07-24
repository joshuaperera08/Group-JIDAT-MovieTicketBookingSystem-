#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <ctype.h>

#define SHOWS 6
#define ROWS 5
#define COLS 10
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define RESET   "\x1b[0m"

void viewShowtimes();
void viewSeatMap(int show);
void bookSeat();
void cancelSeat();
void searchBooking();
void revenueReport();
float finalPrice(int row, int discount, int isGroup);
float basePrice(int row);
int selectOption();
int selector;


int selectOption(){
    scanf("%d", &selector);
    return selector;
}

char movieNames[SHOWS][30] = {
    "Inception 3PM", "Inception 6PM",
    "Interstellar 3PM", "Interstellar 6PM",
    "The Matrix 3PM", "The Matrix 6PM"
};


int booked[SHOWS][ROWS][COLS];

char names[SHOWS][ROWS][COLS][30];

float prices[SHOWS][ROWS][COLS];




float basePrice(int row) {
    if(row<=1)
        return 500;
    else if(row<=3)
        return 750;
    else
        return 1000;
}

float finalPrice(int row, int discount, int isGroup) {
    float base = basePrice(row);
    float price = base;

    if(discount == 1)
        price = price - base * 0.10;
    else if(discount == 2)
        price = price - base * 0.20;

    if (isGroup == 1)
        price = price - base * 0.10;
    return price;
}


void viewShowtimes() {

    printf(GREEN "\nThe following shows are available for screening\n\n"   RESET);
    for (int i = 0; i < SHOWS; i++)
        {printf("%d. %s\n", i+1, movieNames[i]);}


}

void viewSeatMap(int show) {

    int r, c;

    printf("\n%s\n\n", movieNames[show]);

    printf("     ");
    for (c = 0; c < COLS; c++)
        printf("%3d", c + 1);
    printf("\n");

    for (r = 0; r < ROWS; r++)
    {
        printf("  %c  ", 'A' + r);

        for (c = 0; c < COLS; c++)
            printf("  %c", booked[show][r][c] ? 'X' : '.');

        if (r <= 1)
            printf("   Regular (Rs 500)");
        else if (r <= 3)
            printf("   Premium (Rs 750)");
        else
            printf("   VIP     (Rs 1000)");

        printf("\n");
    }

    printf("\n  . = free    X = booked\n");
}

void bookSeat() {
    int show, numSeats, row, col;
    int discount;
    int isGroup = 0;
    int i;
    char name[30];

    viewShowtimes();

    printf(YELLOW "\nChoose Show: " RESET);
    if (scanf("%d", &show) != 1) {
        while (getchar() != '\n');
        printf("Invalid input.\n");
        return;
    }

    show--;

    if (show < 0 || show >= SHOWS) {
        printf("Invalid show.\n");
        return;
    }

    viewSeatMap(show);

    printf("\nHow many seats to book? ");
    if (scanf("%d", &numSeats) != 1 || numSeats <= 0) {
        while (getchar() != '\n');
        printf("Invalid number of seats.\n");
        return;
    }

    if (numSeats >= 4) {
        isGroup = 1;
    }

    printf("Customer Name : ");
    scanf(" %29[^\n]", name);

    printf("Discount Category:\n");
    printf("0 - Regular (None)\n");
    printf("1 - Student (10%% off)\n");
    printf("2 - Senior Citizen (20%% off)\n");
    printf("Choice: ");

    if (scanf("%d", &discount) != 1 || discount < 0 || discount > 2) {
        while (getchar() != '\n');
        printf("Invalid discount type.\n");
        return;
    }

    if (isGroup) {
        printf(GREEN "Group booking detected (4+ seats)! 10%% Group Discount applied.\n" RESET);
    }

    float totalTransactionCost = 0.0f;
    int seatsBooked = 0;

    for (int k = 0; k < numSeats; k++) {
        printf("\n--- Seat %d of %d ---\n", k + 1, numSeats);
        printf("Row (1-5, or 0 to stop booking): ");

        if (scanf("%d", &row) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Try again.\n");
            k--;
            continue;
        }

        if (row == 0) {
            printf("Stopping booking.\n");
            break;
        }

        printf("Seat (1-10): ");
        if (scanf("%d", &col) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Try again.\n");
            k--;
            continue;
        }

        row--;
        col--;

        if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
            printf("Invalid seat position. Try again.\n");
            k--;
            continue;
        }

        if (booked[show][row][col] == 1) {
            printf("Seat already booked. Try another seat.\n");
            k--;
            continue;
        }

        booked[show][row][col] = 1;

        for (i = 0; name[i] != '\0'; i++) {
            names[show][row][col][i] = name[i];
        }
        names[show][row][col][i] = '\0';

        prices[show][row][col] = finalPrice(row, discount, isGroup);
        totalTransactionCost += prices[show][row][col];
        seatsBooked++;

        printf("Booked %c%d - Price: Rs %.2f\n", 'A' + row, col + 1, prices[show][row][col]);
    }

    if (seatsBooked == 0) {
        printf("\nNo seats were booked.\n");
        return;
    }

    printf("\nBooking Successful!\n");
    printf("Movie        : %s\n", movieNames[show]);
    printf("Seats booked : %d\n", seatsBooked);
    printf("Total Price  : Rs %.2f\n", totalTransactionCost);
}
void cancelSeat()
 {
    int show,row,col;
    float revenue[SHOWS] = {0};

    viewShowtimes();

    printf("Choose show : ");
    scanf("%d",&show);

    show--;

    printf("Row (1-5): ");
    scanf("%d",&row);

    printf("Seat (1-10): ");
    scanf("%d",&col);

    row--;
    col--;

    if(show<0 || show>=SHOWS ||
       row<0 || row>=ROWS ||
       col<0 || col>=COLS)
    {
        printf("Invalid Seat.\n");
        return;
    }

    if(booked[show][row][col]==0)
    {
        printf("Seat is not booked.\n");
        return;
    }
    printf("Cancelling booking for %s\n", names[show][row][col]);

    revenue[show]-= prices[show][row][col];

    prices[show][row][col]=0;

    booked[show][row][col]=0;

    names[show][row][col][0]='\0';

    printf("Booking cancelled Successfully.\n");
}



void searchBooking() {
    char search[30];
    char seatLabel[10];
    int found;
    int s, r, c;

    while (getchar() != '\n');

    while (1) {
        found = 0;

        printf("\nEnter customer name or seat (e.g. C4), or type 'exit' to quit: ");
        fgets(search, sizeof(search), stdin);
        search[strcspn(search, "\n")] = '\0';

        if (strcasecmp(search, "exit") == 0) {
            printf("Exiting search.\n");
            break;
        }

        if (isalpha((unsigned char)search[0]) && isdigit((unsigned char)search[1])) {
            /* looks like a seat label: letter followed by number */
            r = toupper((unsigned char)search[0]) - 'A';
            c = atoi(search + 1) - 1;

            if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
                printf("Seat out of range.\n");
                continue;
            }

            for (s = 0; s < SHOWS; s++) {
                if (booked[s][r][c]) {
                    printf("Found! Seat %c%d in %s is booked by %s. Price paid: Rs %.2f\n",
                           'A' + r, c + 1, movieNames[s],
                           names[s][r][c], prices[s][r][c]);
                    found = 1;
                }
            }
        } else {
            /* search by customer name across every show and seat */
            for (s = 0; s < SHOWS; s++) {
                for (r = 0; r < ROWS; r++) {
                    for (c = 0; c < COLS; c++) {
                        if (booked[s][r][c] &&
                            strcasecmp(names[s][r][c], search) == 0) {
                            sprintf(seatLabel, "%c%d", 'A' + r, c + 1);
                            printf("Found! %s has seat %s in %s. Price paid: Rs %.2f\n",
                                   names[s][r][c], seatLabel, movieNames[s],
                                   prices[s][r][c]);
                            found = 1;
                        }
                    }
                }
            }
        }

        if (!found)
            printf("Booking not found.\n");
    }
}

void revenueReport() {
    int s, r, c;
    int tickets;
    int grandTickets = 0;
    float showTotal;
    float grandTotal = 0;

    printf("\n===== REVENUE REPORT =====\n\n");

    for (s = 0; s < SHOWS; s++)
    {
        tickets = 0;
        showTotal = 0;

        for (r = 0; r < ROWS; r++)
        {
            for (c = 0; c < COLS; c++)
            {
                if (booked[s][r][c] == 1)
                {
                    tickets++;
                    showTotal += prices[s][r][c];
                }
            }
        }

        printf("%-20s  Tickets sold: %2d   Revenue: Rs %.2f\n",
               movieNames[s], tickets, showTotal);

        grandTickets += tickets;
        grandTotal += showTotal;
    }

    printf("\n--------------------------------------------------\n");
    printf("TOTAL                 Tickets sold: %2d   Revenue: Rs %.2f\n",
           grandTickets, grandTotal);
}

int main() {
    int choice;
    int s, r, c;

    for (s = 0; s < SHOWS; s++)
        for (r = 0; r < ROWS; r++)
            for (c = 0; c < COLS; c++)
                booked[s][r][c] = 0;

    do {
        printf(YELLOW "\n===== MOVIE BOOKING SYSTEM =====\n" RESET);
        printf("1. View Showtimes\n");
        printf("2. View Seat Map\n");
        printf("3. Book a Seat\n");
        printf("4. Cancel a Booking\n");
        printf("5. Search Booking\n");
        printf("6. Revenue Report\n");
        printf("7. Exit\n");
        printf(YELLOW "\nEnter choice: " RESET);

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Please enter a number.\n");
            continue;
        }

        if (choice == 1) {
            viewShowtimes();
            printf("\n\n1. Go to main menu\n");
            printf("2. Exit\n");

            selectOption();

            if (selector == 1){
                continue;
            } else if (selector == 2){
                break;
            } else {
                printf("Invalid character, going back to main menu");
            }

        } else if (choice == 2) {
            int show;
            viewShowtimes();
            printf("\nChoose showtime (1-%d): ", SHOWS);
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
