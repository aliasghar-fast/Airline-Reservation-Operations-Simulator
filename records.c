#include "shared.h"
#include <errno.h>
int loadData(void) {
    FILE *file = fopen("airline.txt", "r");
    if (file == NULL) return errno == ENOENT;
    int date;
    char extra;
    int ok = fscanf(file, "Airline 1 Date %8d", &date) == 1 &&
             date >= 20261111 && date <= 20271231 &&
             loadRecords(file) && loadBaggage(file) &&
             fscanf(file, " %c", &extra) == EOF && !ferror(file);
    fclose(file);
    if (ok) departureDate = date;
    return ok;
}
void saveData(void) {
    FILE *file = fopen("airline.tmp", "w");
    if (file == NULL) {
        puts("Could not open the save file.");
        return;
    }
    fprintf(file, "Airline 1\nDate %d\n", departureDate);
    writeRecords(file);
    writeBaggage(file);
    int failed = ferror(file);
    if (fclose(file) != 0 || failed) {
        puts("Records could not be written.");
        return;
    }
    /* Windows requires moving the old file before replacing it. */
    if (remove("airline.bak") != 0 && errno != ENOENT) {
        puts("Could not replace the previous backup.");
        return;
    }
    int backedUp = rename("airline.txt", "airline.bak") == 0;
    if (!backedUp && errno != ENOENT) {
        puts("Could not back up airline.txt.");
        return;
    }
    if (rename("airline.tmp", "airline.txt") != 0) {
        if (backedUp) rename("airline.bak", "airline.txt");
        puts("Could not finish saving airline.txt.");
    }
}
