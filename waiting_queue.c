/*
 * waiting_queue.c  -  Linked-list QUEUE for the waiting list (FIFO)
 * Owner : K Varun Kumar
 *
 * Enqueue at REAR, dequeue from FRONT. The node at the front is WL/1.
 * Invariant: wlFront == NULL  <=>  wlRear == NULL  <=>  queue is empty.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "railway.h"

Passenger *wlFront = NULL;
Passenger *wlRear  = NULL;
int        wlCount = 0;

Passenger *wl_createNode(int pnr, const char *name, int age)
{
    Passenger *node = (Passenger *)malloc(sizeof(Passenger));
    if (node == NULL) return NULL;
    node->pnr  = pnr;
    node->age  = age;
    node->seat = 0;                         /* no seat while waiting */
    strncpy(node->name, name, NAME_LEN - 1);
    node->name[NAME_LEN - 1] = '\0';
    node->next = NULL;
    return node;
}

int wl_isEmpty(void) { return wlFront == NULL; }
int wl_isFull(void)  { return wlCount >= MAX_WL; }

/* Add a node at the REAR. Returns its WL position (1-based). */
int wl_enqueue(Passenger *node)
{
    node->next = NULL;              /* the rear node never has a successor */
    if (wlRear == NULL) {
        wlFront = node;             /* first node: front AND rear are it   */
        wlRear  = node;
    } else {
        wlRear->next = node;        /* old rear links to the new node      */
        wlRear = node;              /* rear moves to the new node          */
    }
    wlCount++;
    return wlCount;                 /* position == size after insertion    */
}

/* Remove and return the FRONT node (caller now owns it). NULL if empty. */
Passenger *wl_dequeue(void)
{
    if (wlFront == NULL) return NULL;
    Passenger *node = wlFront;      /* the node being removed              */
    wlFront = wlFront->next;        /* front moves to the second node      */
    if (wlFront == NULL)
        wlRear = NULL;              /* queue became empty: reset rear too  */
    node->next = NULL;              /* detach node from the old queue      */
    wlCount--;
    return node;
}

/*
 * Remove a specific PNR from ANY position in the queue.
 * Returns 1 if removed, 0 if PNR not found.
 */
int wl_cancelByPnr(int pnr)
{
    Passenger *prev = NULL;
    Passenger *cur  = wlFront;

    while (cur != NULL && cur->pnr != pnr) {
        prev = cur;
        cur  = cur->next;
    }
    if (cur == NULL) return 0;      /* not in the waiting list */

    if (prev == NULL)
        wlFront = cur->next;        /* removing the FRONT node             */
    else
        prev->next = cur->next;     /* predecessor skips the removed node  */

    if (cur == wlRear)
        wlRear = prev;              /* removed the REAR: rear steps back.
                                       prev is NULL if queue is now empty  */
    free(cur);
    wlCount--;
    return 1;
}

/* WL position of a PNR (1 = front). Returns 0 if not in the queue. */
int wl_position(int pnr)
{
    int pos = 1;
    for (Passenger *cur = wlFront; cur != NULL; cur = cur->next, pos++)
        if (cur->pnr == pnr) return pos;
    return 0;
}

void wl_display(void)
{
    if (wl_isEmpty()) {
        printf("\n[EMPTY] Waiting list is empty.\n");
        return;
    }
    printf("\n=========== WAITING LIST (%d/%d slots) ===========\n",
           wlCount, MAX_WL);
    printf("%-8s %-6s %-22s %s\n", "WL No.", "PNR", "Name", "Age");
    printf("----------------------------------------------\n");
    int pos = 1;
    for (Passenger *cur = wlFront; cur != NULL; cur = cur->next, pos++)
        printf("WL/%-5d %-6d %-22s %d\n", pos, cur->pnr, cur->name, cur->age);
}

int wl_freeAll(void)
{
    int freed = 0;
    while (wlFront != NULL) {
        Passenger *temp = wlFront;
        wlFront = wlFront->next;
        free(temp);
        freed++;
    }
    wlRear  = NULL;                 /* no dangling rear pointer */
    wlCount = 0;
    return freed;
}

/*
 * PROMOTION: called right after a confirmed seat is freed.
 * Takes the front of the WL queue and places it in the freed seat
 * (the SAME seat number, not just any free seat).
 * Returns the promoted PNR, or 0 if nobody was waiting.
 */
int promoteFromWaitingList(int freedSeat)
{
    Passenger *p = wl_dequeue();    /* detach the front passenger (WL/1)   */
    if (p == NULL) return 0;        /* WL empty: seat simply stays free    */

    p->seat = freedSeat;            /* give the passenger the freed seat   */
    cl_insertSorted(p);             /* re-link the same node into the list */
    return p->pnr;
}
