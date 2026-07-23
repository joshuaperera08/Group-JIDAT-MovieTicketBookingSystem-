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

void bookSeat()
{
    int show,row,col;
    int discount;
    int group;
    int i;
    char name[30];
    float revenue[SHOWS]={0};

    viewShowtimes();

    printf("Choose show : ");
    scanf("%d",&show);

    show--;

    if(show<0 || show>=SHOWS)
    {
        printf("Invalid show.\n");
        return;
    }

    printf("Row (1-5): ");
    scanf("%d",&row);

    printf("Seat (1-10): ");
    scanf("%d",&col);

    row--;
    col--;

    if(row<0 || row>=ROWS ||  col<0 || col>=COLS)
    {
        printf("Invalid seat.\n");
        return;
    }

    if(booked[show][row][col]==1)
    {
        printf("Seat already booked.\n");
        return;
    }

    printf("Customer Name : ");
    scanf(" %[^\n]",name);

    printf("Discount\n");
    printf("0-Regular\n");
    printf("1-Student\n");
    printf("2-Senior\n");

    scanf("%d",&discount);
    if(discount<0 || discount>2)
    {
    printf("Invalid discount type.\n");
    return;
    }

    printf("Group booking? (1=Yes 0=No): ");
    scanf("%d",&group);
    if(group!=0 && group!=1)
    {
    printf("Invalid choice.\n");
    return;
    }

    booked[show][row][col]=1;

    for(i=0;name[i]!='\0';i++)
        names[show][row][col][i]=name[i];

    names[show][row][col][i]='\0';

    prices[show][row][col]=finalPrice(row,discount,group);

    revenue[show]+=prices[show][row][col];

    printf("\nBooking Successful\n");

    printf("Movie : %s\n",movieNames[show]);

    printf("Seat : %c%d\n",'A'+row,col+1);

    printf("Amount : Rs %.2f\n",prices[show][row][col]);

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

