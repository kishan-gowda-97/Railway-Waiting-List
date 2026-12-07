/*
 * railway.h  -  Shared structs, constants and function prototypes
 * Project : Railway Waiting List (WL) Management System
 * Course  : 1BAI303 Data Structures and Applications - Capstone AAT
 * Team    : Kishan Gowda M (1DS25AI048)  |  K Varun Kumar (USN: <Varun's USN>)
 */
#ifndef RAILWAY_H
#define RAILWAY_H

/* ---- Easily changeable constants (change these for a bigger demo) ---- */
#define MAX_CONFIRMED 3      /* total confirmed seats in the train        */
#define MAX_WL        3      /* total waiting-list slots                  */
#define PNR_START     1001   /* first PNR ever issued                     */
#define NAME_LEN      50     /* max passenger name length incl. '\0'      */

/*
 * One node type is used by BOTH structures:
 *  - Confirmed list : seat = 1..MAX_CONFIRMED
 *  - Waiting queue  : seat = 0 (no seat yet)
 * Because the node is the same, a promoted passenger's node can be
 * moved from the queue into the list without allocating a new one.
 */
typedef struct Passenger {
    int  pnr;                 /* unique ticket number                      */
    char name[NAME_LEN];      /* passenger name                            */
    int  age;                 /* passenger age                             */
    int  seat;                /* seat number (0 while on waiting list)     */
    struct Passenger *next;   /* link to the next node                     */
} Passenger;

/* ---- Confirmed list state (defined in confirmed_list.c) ---- */
extern Passenger *confirmedHead;   /* first node of the sorted list       */
extern int        confirmedCount;  /* number of nodes currently in list   */

/* ---- Waiting queue state (defined in waiting_queue.c) ---- */
extern Passenger *wlFront;         /* dequeue end (oldest booking)        */
extern Passenger *wlRear;          /* enqueue end (newest booking)        */
extern int        wlCount;         /* number of nodes currently in queue  */

/* ================= Confirmed list (Kishan) ================= */
Passenger *cl_createNode(int pnr, const char *name, int age, int seat);
int        cl_isEmpty(void);
int        cl_isFull(void);
int        cl_findFreeSeat(void);          /* lowest free seat, 0 if full  */
void       cl_insertSorted(Passenger *node);/* insert keeping seat order   */
Passenger *cl_search(int pnr);             /* node pointer or NULL         */
int        cl_deleteByPnr(int pnr);        /* returns freed seat, 0 = none */
void       cl_display(void);
int        cl_freeAll(void);               /* returns number of nodes freed*/

/* ================= Waiting queue (Varun) ================= */
Passenger *wl_createNode(int pnr, const char *name, int age);
int        wl_isEmpty(void);
int        wl_isFull(void);
int        wl_enqueue(Passenger *node);    /* returns WL position (1-based)*/
Passenger *wl_dequeue(void);               /* detached front node or NULL  */
int        wl_cancelByPnr(int pnr);        /* 1 = removed, 0 = not found   */
int        wl_position(int pnr);           /* 1-based position, 0 = absent */
void       wl_display(void);
int        wl_freeAll(void);               /* returns number of nodes freed*/

/* Promotion logic: moves WL front passenger into the freed seat.
 * Returns the promoted PNR, or 0 if the WL was empty. */
int        promoteFromWaitingList(int freedSeat);

#endif /* RAILWAY_H */
