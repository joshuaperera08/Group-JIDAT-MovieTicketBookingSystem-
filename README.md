[README.md](https://github.com/user-attachments/files/30347105/README.md)
# Movie Ticket Booking System

A command-line movie ticket booking system written in C for CSC 1031, by Team JIDAT.
The program manages seat bookings and ticket pricing for six movie showtimes,
entirely in memory.

## How to Compile

```bash
gcc main.c -o booking
```

## How to Run

```bash
./booking
```

On Windows (Command Prompt):

```
booking.exe
```

## Features

- **View Showtimes** – lists 3 movies with 2 showtimes each (6 showtimes total).
- **View Seat Map** – prints the 5×10 seat grid for a chosen showtime,
  with `.` for free seats, `X` for booked seats, and the pricing tier
  shown beside each row.
- **Book a Seat** – choose a showtime and seat, enter the customer name,
  select a discount category and whether it is a group booking; the system
  validates the seat, calculates the price and records the booking.
- **Cancel a Booking** – frees the seat and clears its stored price, so the
  refunded amount no longer counts towards revenue.
- **Search Booking** – find a booking by customer name or by seat label
  (e.g. `C4`), showing the price paid.
- **Revenue Report** – tickets sold and revenue for each showtime, plus
  overall totals.
- **Input validation** – booking a taken seat, out-of-range seats,
  cancelling an unbooked seat, and non-numeric input are all handled
  without crashing.

## Pricing

| Rows | Tier    | Base Price |
|------|---------|-----------|
| A–B  | Regular | Rs. 500   |
| C–D  | Premium | Rs. 750   |
| E    | VIP     | Rs. 1000  |

### Discounts

- **Student** – 10% off the base price.
- **Senior Citizen** – 20% off the base price.
- **Group** – a further 10% off the base price for group bookings.
- Student and Senior are mutually exclusive; the Group discount can be
  combined with either.

## Team JIDAT

| Member | Module |
|--------|--------|
| Kaluhettiarachchige Nishane Joshua Veranga Perera | Repository ownership, function prototypes, menu & input validation |
| Mohamed Vasim Ishaaq Ahmed | Initial setup, showtime listing, seat map display |
| Lindamulage Debra Viyon Lidy De Silva | Booking and cancellation |
| Mohomed Irfan Abdul Rahman | Pricing and discount calculation |
| Udage Arachchige Yasith Theshan Thathsara | Search and revenue report |
