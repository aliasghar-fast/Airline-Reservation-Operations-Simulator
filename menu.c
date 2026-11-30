#include <stdio.h>
#include "shared.h"
int main(void){
    int choice = 0;
    if (!loadData()) {
        puts("Could not read airline.txt. Check the file before restarting.");
        return 1;
    }
    while (choice != 6){
    printf("\n====================================\n");
    printf("      AIRLINE RESERVATION SYSTEM\n");
    printf("====================================\n");
    printf("1. View Flights\n");
    printf("2. Register Passenger\n");
    printf("3. Book Flight\n");
    printf("4. Cancel Booking\n");
    printf("5. Check-In\n");
    printf("6. Exit\n");
    puts("7. Find PNR   8. Find passenger   9. List passengers");
    puts("10. Baggage   11. Reports   12. Change departure date");
    printf("Departure date: %d\n", departureDate);
        choice = readInt("Choice: ", 1, 12);
        switch (choice){
            case 1:
                flightMenu();
                break;
            case 2:
                registerPassenger();
                break;
            case 3:
                createBooking();
                break;
            case 4:
                cancelBooking();
                break;
            case 5:
                checkIn();
                break;
            case 6:
                break;
            case 7: searchBookingMenu(); break;
            case 8: searchPassengerMenu(); break;
            case 9: displayAllPassengers(); break;
            case 10: baggageMenu(); break;
            case 11: reportMenu(); break;
            case 12: chooseDate(); break;
            default:
                printf("invalid choice\n");
                break;

        }
    }
    return 0;
}
