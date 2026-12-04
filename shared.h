#ifndef SHARED_H
#define SHARED_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 500
#define FIRST_PNR   1001
#define NAME_LEN    50
#define CONTACT_LEN 15
#define FLIGHT_LEN  10
#define FLIGHTS     8

struct Passenger {
    int  id;
    char name[NAME_LEN];
    int  age;
    char contact[CONTACT_LEN];
};

struct Booking {
    int   pnr;
    int   passengerID;
    char  flightno[FLIGHT_LEN];
    int   date;
    int   row;
    int   column;
    int   travelClass;
    float fare;
    int   active;
    int   checkedIn;
};

typedef struct {
    char id[FLIGHT_LEN];
    char from[10];
    char to[10];
    char departure[10];
    char arrival[10];
    char model[16];
    int  rows;
    int  business_rows;
    int  base;
} Flight;

extern const Flight flights[FLIGHTS];
extern int departureDate;

/* records.c */
int  loadData(void);
void saveData(void);

/* inputs.c */
int   readInt(char prompt[], int min, int max);
float readFloat(char prompt[], float min, float max);
void  readFlightNo(char prompt[], char flightno[]);
int   seatIsBooked(char flightno[], int row, int column);
void  registerPassenger(void);
void  displayPassenger(int index);
void  displayAllPassengers(void);
int   searchPassenger(int searchID);
void  searchPassengerMenu(void);
int   createBooking(void);
int   findBookingByPNR(int pnr);
void  displayBooking(int index);
void  searchBookingMenu(void);
int   cancelBooking(void);
struct Booking   *getBooking(int pnr);
struct Passenger *getPassenger(int id);
int               getBookingCount(void);
struct Booking   *getBookingAt(int index);
void writeRecords(FILE *file);
int  loadRecords(FILE *file);

/* flights.c */
void chooseDate(void);
int  flightIndex(char flightno[]);
int  flightExists(char flightno[]);
int  isSeatAvailable(char flightno[], int row, int column);
int  seatMatchesClass(char flightno[], int row, int column, int travelClass);
void flightMenu(void);

/* main.c */
float calculatebaggagecharge(float weight);
void  baggageMenu(void);
void  reportMenu(void);
float ticketFare(char flightno[], int travelClass, int age);
void  checkIn(void);
void  writeBaggage(FILE *file);
int   loadBaggage(FILE *file);

#endif
