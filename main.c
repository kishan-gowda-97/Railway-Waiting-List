/*
 * main.c  -  Menu loop, input validation, PNR generation, search, cleanup
 * Team : Kishan Gowda M (1DS25AI048) | K Varun Kumar
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "railway.h"

#define PNR_MAX 999999
#define AGE_MAX 120

static int nextPNR = PNR_START;   /* counter only goes UP, so a PNR is never reused */

/* ------------------------- input helpers ------------------------- */

/*
 * Read one full line safely. fgets never overflows the buffer, and if the
 * line was longer than the buffer we throw away the leftover characters,
 * so they cannot leak into the next prompt (this prevents infinite loops).
 * Returns 0 on end-of-input (Ctrl+D / Ctrl+Z), 1 otherwise.
 */
static int readLine(char *buf, int size)
{
    if (fgets(buf, size, stdin) == NULL) return 0;
    char *nl = strchr(buf, '\n');
    if (nl != NULL) {
        *nl = '\0';                          /* strip the newline */
    } else {
        int c;                               /* line too long: discard rest */
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    return 1;
}

/*
 * Ask until the user types a whole number within [min, max].
 * Letters, symbols, blanks, decimals and out-of-range values are rejected
 * with a message. Returns 1 on success, 0 if input ended (EOF).
 */
static int readInt(const char *prompt, int min, int max, int *out)
{
    char line[64];
    while (1) {
        printf("%s", prompt);
        if (!readLine(line, sizeof line)) return 0;

        char *end;
        long v = strtol(line, &end, 10);     /* end = first unparsed char  */
        while (isspace((unsigned char)*end)) end++;   /* allow trailing space */

        if (end == line || *end != '\0')     /* nothing parsed / junk after */
            printf("  [INVALID] Please enter a number (digits only).\n");
        else if (v < min || v > max)
            printf("  [INVALID] Value must be between %d and %d.\n", min, max);
        else {
            *out = (int)v;
            return 1;
        }
    }
}

/* Ask for a name: letters, spaces and '.' only, not blank. */
static int readName(char *name)
{
    while (1) {
        printf("Enter passenger name: ");
        if (!readLine(name, NAME_LEN)) return 0;

        int ok = 0;                          /* becomes 1 if >=1 letter    */
        int valid = 1;
        for (char *p = name; *p; p++) {
            if (isalpha((unsigned char)*p)) ok = 1;
            else if (*p != ' ' && *p != '.') valid = 0;
        }
        if (ok && valid) return 1;
        printf("  [INVALID] Name must contain letters only (spaces and '.' allowed).\n");
    }
}

/* ------------------------- helpers ------------------------- */

static int namesEqual(const char *a, const char *b)   /* case-insensitive */
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == *b;                         /* both must end together */
}

static int pnrInUse(int pnr)                 /* checks BOTH structures */
{
    return cl_search(pnr) != NULL || wl_position(pnr) != 0;
}

/* Duplicate-booking check: same name AND same age already holds a ticket. */
static int passengerExists(const char *name, int age)
{
    for (Passenger *c = confirmedHead; c != NULL; c = c->next)
        if (c->age == age && namesEqual(c->name, name)) return 1;
    for (Passenger *w = wlFront; w != NULL; w = w->next)
        if (w->age == age && namesEqual(w->name, name)) return 1;
    return 0;
}

/* Issue the next PNR, skipping any that is somehow already in use. */
static int generatePNR(void)
{
    while (pnrInUse(nextPNR)) nextPNR++;     /* duplicate-PNR guard */
    return nextPNR++;
}

/* ------------------------- menu actions ------------------------- */

static void bookTicket(void)
{
    if (cl_isFull() && wl_isFull()) {        /* EDGE: both full */
        printf("\n[FULL] Train is fully booked: %d/%d confirmed and %d/%d waiting. "
               "Booking rejected.\n", confirmedCount, MAX_CONFIRMED, wlCount, MAX_WL);
        return;
    }

    char name[NAME_LEN];
    int age;
    if (!readName(name)) return;
    if (!readInt("Enter age (1-120): ", 1, AGE_MAX, &age)) return;

    if (passengerExists(name, age)) {        /* EDGE: duplicate */
        printf("\n[DUPLICATE] %s (age %d) already holds a ticket. Booking rejected.\n",
               name, age);
        return;
    }

    int pnr = generatePNR();

    if (!cl_isFull()) {                      /* seat available -> confirmed */
        int seat = cl_findFreeSeat();
        Passenger *node = cl_createNode(pnr, name, age, seat);
        if (node == NULL) { printf("[ERROR] Out of memory.\n"); return; }
        cl_insertSorted(node);
        printf("\n[CONFIRMED] PNR %d | %s | Seat %d\n", pnr, name, seat);
    } else {                                 /* no seat -> waiting list */
        Passenger *node = wl_createNode(pnr, name, age);
        if (node == NULL) { printf("[ERROR] Out of memory.\n"); return; }
        int pos = wl_enqueue(node);
        printf("\n[WAITING LIST] PNR %d | %s | Status WL/%d\n", pnr, name, pos);
    }
}

static void cancelConfirmed(void)
{
    if (cl_isEmpty()) {                      /* EDGE: empty */
        printf("\n[EMPTY] No confirmed tickets to cancel.\n");
        return;
    }
    int pnr;
    if (!readInt("Enter PNR to cancel: ", 1, PNR_MAX, &pnr)) return;

    Passenger *p = cl_search(pnr);
    if (p == NULL) {                         /* EDGE: not found */
        if (wl_position(pnr) != 0)
            printf("\n[NOT FOUND] PNR %d is on the WAITING list. Use option 3.\n", pnr);
        else
            printf("\n[NOT FOUND] PNR %d does not exist.\n", pnr);
        return;
    }

    char name[NAME_LEN];
    strcpy(name, p->name);                   /* copy before node is freed */

    int freedSeat = cl_deleteByPnr(pnr);     /* unlink + free the node */
    printf("\n[CANCELLED] PNR %d (%s) released Seat %d.\n", pnr, name, freedSeat);

    int promoted = promoteFromWaitingList(freedSeat);
    if (promoted != 0) {
        Passenger *q = cl_search(promoted);
        printf("[AUTO-PROMOTED] WL PNR %d (%s) -> CONFIRMED Seat %d. "
               "Remaining WL moved up by one.\n", promoted, q->name, freedSeat);
    } else {
        printf("[INFO] Waiting list is empty, Seat %d stays vacant.\n", freedSeat);
    }
}

static void cancelWaiting(void)
{
    if (wl_isEmpty()) {                      /* EDGE: empty */
        printf("\n[EMPTY] Waiting list is empty, nothing to cancel.\n");
        return;
    }
    int pnr;
    if (!readInt("Enter WL PNR to cancel: ", 1, PNR_MAX, &pnr)) return;

    if (wl_cancelByPnr(pnr))
        printf("\n[CANCELLED] Waiting-list PNR %d removed. Queue updated.\n", pnr);
    else if (cl_search(pnr) != NULL)
        printf("\n[NOT FOUND] PNR %d is CONFIRMED, not waiting. Use option 2.\n", pnr);
    else                                     /* EDGE: not found */
        printf("\n[NOT FOUND] PNR %d does not exist.\n", pnr);
}

static void checkStatus(void)
{
    if (cl_isEmpty() && wl_isEmpty()) {      /* EDGE: empty */
        printf("\n[EMPTY] No bookings exist yet.\n");
        return;
    }
    int pnr;
    if (!readInt("Enter PNR to check: ", 1, PNR_MAX, &pnr)) return;

    Passenger *p = cl_search(pnr);           /* 1st: confirmed list */
    if (p != NULL) {
        printf("\n[CONFIRMED] PNR %d | %s | Age %d | Seat %d\n",
               p->pnr, p->name, p->age, p->seat);
        return;
    }
    int pos = wl_position(pnr);              /* 2nd: waiting queue */
    if (pos != 0) {
        for (p = wlFront; p->pnr != pnr; p = p->next) { }   /* fetch node */
        printf("\n[WAITING] PNR %d | %s | Age %d | Status WL/%d\n",
               p->pnr, p->name, p->age, pos);
        return;
    }
    printf("\n[NOT FOUND] PNR %d does not exist.\n", pnr);   /* EDGE */
}

static void printMenu(void)
{
    printf("\n====== RAILWAY WAITING LIST SYSTEM ======\n");
    printf(" 1. Book Ticket\n");
    printf(" 2. Cancel Confirmed Ticket\n");
    printf(" 3. Cancel Waiting List Ticket\n");
    printf(" 4. Check PNR Status\n");
    printf(" 5. Display Confirmed List\n");
    printf(" 6. Display Waiting List\n");
    printf(" 7. Exit\n");
    printf("=========================================\n");
}

int main(void)
{
    int choice;
    while (1) {
        printMenu();
        if (!readInt("Enter your choice (1-7): ", 1, 7, &choice)) break; /* EOF */

        switch (choice) {
            case 1: bookTicket();    break;
            case 2: cancelConfirmed(); break;
            case 3: cancelWaiting(); break;
            case 4: checkStatus();   break;
            case 5: cl_display();    break;
            case 6: wl_display();    break;
            case 7: goto done;
        }
    }
done:
    {   /* cleanup: free every node of both structures */
        int a = cl_freeAll();
        int b = wl_freeAll();
        printf("\nFreed %d confirmed node(s) and %d waiting node(s). Goodbye!\n", a, b);
    }
    return 0;
}
