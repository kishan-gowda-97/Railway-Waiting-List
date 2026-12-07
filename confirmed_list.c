/*
 * confirmed_list.c  -  Singly linked list of CONFIRMED bookings
 * Owner : Kishan Gowda M (1DS25AI048)
 *
 * The list is kept SORTED by seat number (seat 1 at head).
 * Invariant: every seat number in the list is unique.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "railway.h"

Passenger *confirmedHead = NULL;   /* empty list: head points to NULL */
int        confirmedCount = 0;

/* Allocate and fill a new node. Returns NULL if malloc fails. */
Passenger *cl_createNode(int pnr, const char *name, int age, int seat)
{
    Passenger *node = (Passenger *)malloc(sizeof(Passenger));
    if (node == NULL) return NULL;          /* out of memory */
    node->pnr  = pnr;
    node->age  = age;
    node->seat = seat;
    strncpy(node->name, name, NAME_LEN - 1);
    node->name[NAME_LEN - 1] = '\0';        /* guarantee termination */
    node->next = NULL;                      /* new node points to nothing */
    return node;
}

int cl_isEmpty(void) { return confirmedHead == NULL; }
int cl_isFull(void)  { return confirmedCount >= MAX_CONFIRMED; }

/*
 * Find the lowest unused seat number.
 * Since the list is sorted by seat, walk it with expected = 1,2,3...
 * The first node whose seat != expected means 'expected' is a gap.
 */
int cl_findFreeSeat(void)
{
    int expected = 1;
    Passenger *cur = confirmedHead;
    while (cur != NULL && cur->seat == expected) {
        expected++;                 /* this seat is taken, check the next */
        cur = cur->next;
    }
    return (expected <= MAX_CONFIRMED) ? expected : 0;  /* 0 = no seat */
}

/* Insert a node in seat order (works at head, middle and tail). */
void cl_insertSorted(Passenger *node)
{
    if (confirmedHead == NULL || node->seat < confirmedHead->seat) {
        /* Case 1: empty list OR new node belongs before the head */
        node->next = confirmedHead;   /* new node links to old head      */
        confirmedHead = node;         /* head now points to new node     */
    } else {
        /* Case 2: find the node AFTER which the new node must go */
        Passenger *cur = confirmedHead;
        while (cur->next != NULL && cur->next->seat < node->seat)
            cur = cur->next;
        node->next = cur->next;       /* new node links to the successor */
        cur->next  = node;            /* predecessor links to new node   */
    }
    confirmedCount++;
}

/* Linear search by PNR. Returns the node, or NULL if not found. */
Passenger *cl_search(int pnr)
{
    Passenger *cur = confirmedHead;
    while (cur != NULL) {
        if (cur->pnr == pnr) return cur;
        cur = cur->next;
    }
    return NULL;
}

/*
 * Delete the node with this PNR from ANY position.
 * Returns the seat number that became free, or 0 if PNR not found.
 */
int cl_deleteByPnr(int pnr)
{
    Passenger *prev = NULL;           /* trails one node behind cur */
    Passenger *cur  = confirmedHead;

    while (cur != NULL && cur->pnr != pnr) {
        prev = cur;                   /* move both pointers forward */
        cur  = cur->next;
    }
    if (cur == NULL) return 0;        /* reached end: PNR not in list */

    if (prev == NULL)
        confirmedHead = cur->next;    /* deleting the HEAD: head skips it */
    else
        prev->next = cur->next;       /* middle/tail: predecessor skips it */

    int freedSeat = cur->seat;        /* save before the node disappears */
    free(cur);                        /* release the node's memory */
    confirmedCount--;
    return freedSeat;
}

void cl_display(void)
{
    if (cl_isEmpty()) {
        printf("\n[EMPTY] No confirmed bookings at the moment.\n");
        return;
    }
    printf("\n=========== CONFIRMED LIST (%d/%d seats) ===========\n",
           confirmedCount, MAX_CONFIRMED);
    printf("%-6s %-6s %-22s %s\n", "Seat", "PNR", "Name", "Age");
    printf("----------------------------------------------\n");
    for (Passenger *cur = confirmedHead; cur != NULL; cur = cur->next)
        printf("%-6d %-6d %-22s %d\n", cur->seat, cur->pnr, cur->name, cur->age);
}

/* Free every node (used on Exit). Returns how many nodes were freed. */
int cl_freeAll(void)
{
    int freed = 0;
    while (confirmedHead != NULL) {
        Passenger *temp = confirmedHead;     /* remember current head     */
        confirmedHead = confirmedHead->next; /* advance BEFORE freeing    */
        free(temp);
        freed++;
    }
    confirmedCount = 0;
    return freed;
}
