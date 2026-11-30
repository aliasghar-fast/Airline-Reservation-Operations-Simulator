#include "shared.h"
const Flight flights[FLIGHTS] = {
 {"MA101","KHI","LHE","08:00","09:45","A320neo",26,3,18000},
 {"MA102","LHE","KHI","11:00","12:45","A320neo",26,3,18000},
 {"MA201","KHI","ISB","09:00","11:00","A320neo",26,3,22000},
 {"MA202","ISB","KHI","13:00","15:00","A320neo",26,3,22000},
 {"MA301","KHI","UET","07:00","08:20","A319neo",22,2,14000},
 {"MA302","UET","KHI","10:00","11:20","A319neo",22,2,14000},
 {"MA401","KHI","MUX","16:00","17:30","A319neo",22,2,16000},
 {"MA402","MUX","KHI","19:00","20:30","A319neo",22,2,16000}
};
int departureDate = 20261122;
void chooseDate(void) {
    int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    int date = readInt("Departure date (YYYYMMDD): ", 20261111, 20271231);
    int month = date / 100 % 100;
    int day = date % 100;
    if (month < 1 || month > 12 || day < 1 || day > days[month]) {
        puts("Invalid date.");
        return;
    }
    departureDate = date;
    saveData();
}
int flightIndex(char flightno[]) {
    for (int i = 0; i < FLIGHTS; i++) {
        if (strcmp(flights[i].id, flightno) == 0) return i;
    }
    return -1;
}
int flightExists(char flightno[]) {
    return flightIndex(flightno) >= 0;
}
int isSeatAvailable(char flightno[], int row, int column) {
    int i = flightIndex(flightno);
    if (i < 0 || row < 0 || row >= flights[i].rows || column < 0 || column >= 6) return 0;
    return !seatIsBooked(flightno, row, column);
}
int seatMatchesClass(char flightno[], int row, int column, int travelClass) {
    int i = flightIndex(flightno);
    if (!isSeatAvailable(flightno, row, column)) return 0;
    if (row < flights[i].business_rows) return travelClass == 2;
    return travelClass == 1;
}
void flightMenu(void) {
    char from[10] = "", to[10] = "", id[10];
    int choice = readInt("1. All flights  2. Search route  3. Seat map: ", 1, 3);
    if (choice == 3) {
        readFlightNo("Flight ID: ", id);
        int i = flightIndex(id);
        if (i < 0) {
            puts("Flight not found.");
            return;
        }
        char seats[26][6];
        puts("X = booked. Rows start at 1. Seats are A to F.");
        for (int row = 0; row < flights[i].rows; row++) {
            printf("%2d ", row + 1);
            for (int col = 0; col < 6; col++) {
                seats[row][col] = 'A' + col;
                if (seatIsBooked(id,row,col)) seats[row][col] = 'X';
                printf("%c ", seats[row][col]);
            }
            puts("");
        }
        return;
    }
    if (choice == 2) {
        readFlightNo("From (airport code): ", from);
        readFlightNo("To (airport code): ", to);
    }
    int found = 0;
    for (int i = 0; i < FLIGHTS; i++) {
        if (choice == 1 || (strcmp(from,flights[i].from)==0 && strcmp(to,flights[i].to)==0)) {
            printf("%s  %s-%s  %s-%s  %s  %d rows (%d business)  Rs. %d base\n",
                flights[i].id, flights[i].from, flights[i].to, flights[i].departure,
                flights[i].arrival, flights[i].model, flights[i].rows, flights[i].business_rows, flights[i].base);
            found++;
        }
    }
    if (found == 0) puts("No flights on this route.");
}
