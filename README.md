# Railway Waiting List (WL) Management System

**Course:** 1BAI303 · Data Structures and Applications · III Semester · 2026–27
**Assessment:** Capstone AAT — Code a Data Structure into a Real-Life Application (CO5)
**Instructor:** Prof. Aman Kumar
**Language:** C (C11), menu-driven console program
**Core structures:** Singly Linked List (confirmed bookings) + Linked-List Queue (waiting list)

> Every node, pointer and operation is written from scratch. No STL, no library collections.

---

## 1. Problem Statement

When someone books a train ticket, one of two things happens:

1. A seat is free, so the ticket is **confirmed** and a seat number is assigned.
2. The train is full, so the passenger joins the **waiting list** as WL/1, WL/2, WL/3 and so on.

The hard part begins when someone **cancels**. A cancellation can come from *any* position (the middle seat, not just the last one), and the freed seat must go **immediately** to the passenger who has waited longest. Waiting-list passengers can also cancel, from the front, the middle or the rear. At every step the system must:

- never issue the same PNR twice,
- never lose or corrupt a booking when records are removed from the middle,
- keep waiting-list numbers fair and correct (WL/2 becomes WL/1 when WL/1 leaves),
- survive bad input such as letters where numbers are expected, negative ages and empty lists.

This project models that booking, cancellation, auto-promotion and PNR enquiry workflow using two hand-built linked structures.

---

## 2. Data Structure Used and Why

### 2.1 The design

| Part of the problem | Structure | Ordering rule |
|---|---|---|
| Confirmed bookings | **Singly linked list**, sorted by seat number | Seat 1 at the head. Insert and delete at any position. |
| Waiting list | **Queue built on a singly linked list** (`wlFront` and `wlRear` pointers) | FIFO. The oldest waiting passenger is WL/1. |

Both structures use **one shared node type** (`Passenger`). Confirmed nodes have `seat = 1..MAX_CONFIRMED`, and waiting nodes have `seat = 0`. This is what makes promotion cheap: the same node is detached from the queue and re-linked into the list, with no copying and no new allocation.

```
confirmedHead
     |
     v
[seat 1 | PNR 1001 | Kishan] -> [seat 2 | PNR 1004 | Ravi] -> [seat 3 | PNR 1003 | Meera] -> NULL


wlFront                                         wlRear
   |                                               |
   v                                               v
[PNR 1005 | Sneha] ---------------------> [PNR 1006 | Arjun] -> NULL
   (WL/1)                                       (WL/2)
```

**Auto-promotion** happens when a confirmed seat is freed:

```
1. cl_deleteByPnr()   unlink the cancelled node from the list, free it, return its seat number
2. wl_dequeue()       detach the node at wlFront (WL/1); if the queue is now empty, wlRear = NULL
3. p->seat = freedSeat
4. cl_insertSorted(p) re-link the SAME node into the confirmed list at that exact seat
```

### 2.2 Why a linked list for confirmed bookings

A cancellation can hit any seat. In a linked list, removing a node means finding it and then changing **one pointer** (`prev->next = cur->next`) before freeing it. No other passenger record is touched or moved. The list is sorted by seat, so a freed seat is found in one walk (`cl_findFreeSeat`) and a promoted passenger is inserted at exactly the right place.

### 2.3 Why a queue for the waiting list

Railway waiting lists are first come, first served. A queue gives this naturally: `wl_enqueue` adds at the rear and `wl_dequeue` removes from the front, **both in O(1)** because we keep a `wlRear` pointer. The WL number of a passenger is simply their position from the front.

### 2.4 Why NOT a plain array

| Problem with an array | What happens in this application |
|---|---|
| **Shifting on mid-list cancellation** | If the confirmed bookings sit in a gap-free, ordered array, cancelling the middle booking forces every later record to shift one place left. Each shift copies a whole record (PNR, name, age, seat). That is O(n) data movement for every cancellation. A linked list does it with one pointer change. |
| **Shifting on every promotion and WL cancel** | Removing the front of an array-based waiting list shifts the *entire* remaining list. Cancelling from the middle of the WL does the same. |
| **Fixed capacity, wasted space** | An array reserves all slots even when the train is nearly empty. Linked nodes are allocated only when a passenger actually books and returned with `free()` on cancellation. |
| **Records are moved, so identity is lost** | A promoted passenger would have to be *copied* from the WL array into the confirmed array. In our design the same node simply changes lists. |

> Finding a PNR is O(n) in both an array and a linked list. The advantage of the linked list is that **removal and insertion need no data movement**, and promotion reuses the node.

### 2.5 Why NOT a stack

A stack is **LIFO**: the last passenger to join the waiting list would be the first to get a freed seat. That breaks fairness. The person who waited longest would be served last, and WL/1 would be the *newest* booking instead of the oldest. A stack also only allows access at the top, so cancelling a specific waiting-list PNR from the middle would mean popping and re-pushing everyone above it.

### 2.6 Why a singly linked queue and not a circular-array queue

A circular array queue also has O(1) enqueue and dequeue. But our WL must support **cancel by PNR from any position**, which in an array means shifting elements to close the gap. In the linked queue, closing the gap is one pointer update, plus a `wlRear = prev` correction when the removed node was the rear.

---

## 3. Project Structure

```
railway-wl/
├── railway.h            Structs, constants (MAX_CONFIRMED, MAX_WL, PNR_START), prototypes
├── confirmed_list.c     Confirmed singly linked list operations
├── waiting_queue.c      Waiting-list queue operations + auto-promotion logic
├── main.c               Menu loop, input validation, PNR generation, search, cleanup
├── test_input.txt       Scripted demo input (run with:  ./railway < test_input.txt)
├── screenshots/         booking.png, promotion.png, edge_cases.png
├── README.md
└── AI_LOG.md
```

**Easily changeable constants** (top of `railway.h`):

```c
#define MAX_CONFIRMED 3     /* confirmed seats in the train */
#define MAX_WL        3     /* waiting-list slots           */
#define PNR_START     1001  /* first PNR issued             */
```

---

## 4. Menu Operations

| # | Menu option | What it does |
|---|---|---|
| 1 | Book Ticket | Confirmed if a seat is free, otherwise joins the WL queue. Generates a unique PNR starting at 1001. |
| 2 | Cancel Confirmed Ticket | Deletes the node from any position, frees it, then promotes WL/1 into that exact seat. |
| 3 | Cancel Waiting List Ticket | Removes a PNR from any position in the queue and fixes `wlFront` and `wlRear`. |
| 4 | Check PNR Status | Searches the confirmed list for the seat, then the WL queue for WL/1, WL/2 and so on. |
| 5 | Display Confirmed List | Prints all confirmed passengers in seat order. |
| 6 | Display Waiting List | Prints the queue from WL/1 onwards. |
| 7 | Exit | Frees every node of both structures, then quits. |

---

## 5. Time Complexity of Every Operation

**Notation:** `n` = nodes in the confirmed list (at most `MAX_CONFIRMED`), `m` = nodes in the waiting queue (at most `MAX_WL`), `L` = length of the input line typed by the user. Extra (auxiliary) space is **O(1)** for every function. The structures themselves hold O(n + m) nodes.

### 5.1 Confirmed list: `confirmed_list.c` (Kishan)

| Function | What it does | Time |
|---|---|---|
| `cl_createNode` | Allocates and fills one node | O(1) |
| `cl_isEmpty` | Checks `confirmedHead == NULL` | O(1) |
| `cl_isFull` | Checks `confirmedCount >= MAX_CONFIRMED` | O(1) |
| `cl_findFreeSeat` | Walks the sorted list to the first gap in seat numbers | O(n) |
| `cl_insertSorted` | Inserts a node in seat order (head, middle or tail) | O(n) |
| `cl_search` | Linear search by PNR | O(n) |
| `cl_deleteByPnr` | Searches with a trailing pointer, unlinks and frees the node | O(n) |
| `cl_display` | Traverses and prints the list | O(n) |
| `cl_freeAll` | Frees every node | O(n) |

### 5.2 Waiting queue: `waiting_queue.c` (Varun)

| Function | What it does | Time |
|---|---|---|
| `wl_createNode` | Allocates and fills one node (`seat = 0`) | O(1) |
| `wl_isEmpty` | Checks `wlFront == NULL` | O(1) |
| `wl_isFull` | Checks `wlCount >= MAX_WL` | O(1) |
| `wl_enqueue` | Adds a node at the rear using `wlRear` | **O(1)** |
| `wl_dequeue` | Removes the node at the front; resets `wlRear` if the queue empties | **O(1)** |
| `wl_cancelByPnr` | Searches, unlinks from any position, fixes front and rear | O(m) |
| `wl_position` | Returns the 1-based WL position of a PNR | O(m) |
| `wl_search` | Returns the node holding a PNR | O(m) |
| `wl_display` | Traverses and prints the queue | O(m) |
| `wl_freeAll` | Frees every node | O(m) |
| `promoteFromWaitingList` | `wl_dequeue` O(1) followed by `cl_insertSorted` O(n) | O(n) |

### 5.3 Menu, validation and search: `main.c` (shared)

| Function | What it does | Time |
|---|---|---|
| `readLine` | Reads one line safely and discards overflow and `\r` | O(L) |
| `readInt` | Reads and validates a whole number in a range | O(L) |
| `trim` | Removes leading and trailing spaces from a name | O(L) |
| `readName` | Reads and validates a passenger name | O(L) |
| `namesEqual` | Case-insensitive name comparison | O(L) |
| `pnrInUse` | Checks both structures for a PNR | O(n + m) |
| `passengerExists` | Duplicate-passenger check (same name and age) | O(n + m) |
| `generatePNR` | Issues the next PNR (the counter only increases, so the loop runs once) | O(n + m) |
| `printMenu` | Prints the menu | O(1) |

### 5.4 Complexity of each complete menu action

| Menu action | Time | Reason |
|---|---|---|
| 1. Book Ticket | O(n + m) | Duplicate check and PNR check scan both structures. Then `cl_findFreeSeat` and `cl_insertSorted` O(n), or `wl_enqueue` O(1). |
| 2. Cancel Confirmed | O(n) normal path, O(n + m) worst | Search, delete and promote are each O(n). A not-found PNR also checks the WL. |
| 3. Cancel WL | O(m) normal path, O(n + m) worst | `wl_cancelByPnr` is O(m). A not-found PNR also checks the confirmed list. |
| 4. Check PNR Status | O(n + m) | Confirmed list first, then WL. |
| 5. Display Confirmed | O(n) | One traversal. |
| 6. Display Waiting | O(m) | One traversal. |
| 7. Exit | O(n + m) | `cl_freeAll` and `wl_freeAll`. |

> Because `MAX_CONFIRMED` and `MAX_WL` are compile-time constants, the program is bounded for any fixed train. The analysis above is written in terms of `n` and `m` so it stays meaningful if the constants are raised to a real coach size.

---

## 6. Edge Cases Handled

| Edge case | Situation | Program behaviour |
|---|---|---|
| **Empty** | Cancel, check or display when there are no bookings | `[EMPTY]` message, nothing is touched |
| **Empty** | Promotion when the WL is empty | Seat stays vacant, with `[INFO] Waiting list is empty` |
| **Full** | Booking when confirmed (3/3) and WL (3/3) are both full | `[FULL]` message, booking rejected before any details are asked |
| **Not Found** | Searching or cancelling a PNR that does not exist | `[NOT FOUND]` message. If the PNR is on the *other* list, it says which menu option to use. |
| **Duplicate (PNR)** | Two tickets with the same PNR | Impossible by design. The counter only increases and `pnrInUse()` guards both lists. |
| **Duplicate (passenger)** | Same name (case-insensitive, spaces trimmed) and same age already holds a ticket | `[DUPLICATE]` message, booking rejected, no PNR consumed |
| **Invalid input** | Letters where a number is expected (`abc`) | `[INVALID] Please enter a number (digits only).` and re-prompt |
| **Invalid input** | Negative or zero age, age above 120, menu choice outside 1–7 | `[INVALID] Value must be between …` and re-prompt |
| **Invalid input** | Invalid name (digits or symbols) or name too long | `[INVALID]` message and re-prompt |
| **Invalid input** | Very long line, Ctrl+D (EOF), no final newline, Windows `\r\n` line endings | Handled. Leftover characters are discarded, and the program never loops forever. |
| **Memory** | `malloc` failure | `[ERROR] Out of memory.` and the booking is skipped without a crash |
| **Cleanup** | Exit | Every node in both structures is freed, with a count printed. |

**Pointer edge cases tested:** deleting the head, middle and tail of the confirmed list; removing the front, middle and rear of the WL; removing the *only* WL node (both `wlFront` and `wlRear` become `NULL`); re-using the queue after it empties.

---

## 7. How to Compile and Run

```bash
gcc -Wall -Wextra -std=c11 -o railway main.c confirmed_list.c waiting_queue.c
./railway
```

On Windows (MinGW or an equivalent GCC install):

```bash
gcc -Wall -Wextra -std=c11 -o railway.exe main.c confirmed_list.c waiting_queue.c
railway.exe
```

**Run the scripted demo** (reproduces every scenario in Section 8):

```bash
./railway < test_input.txt
```

**Optional memory check** (Linux or macOS with GCC or Clang):

```bash
gcc -Wall -Wextra -std=c11 -fsanitize=address,undefined -g -o railway_asan main.c confirmed_list.c waiting_queue.c
./railway_asan < test_input.txt
```

To demonstrate a bigger train, change `MAX_CONFIRMED` and `MAX_WL` in `railway.h` and recompile.

---

## 8. Sample Run and Screenshots

### 8.1 Booking, confirmed seats, waiting list and "train full"

![Booking: confirmed seats, waiting list and full train](screenshots/booking.png)

*Capture: book Kishan, Varun and Meera (Seats 1–3), then Ravi, Sneha and Arjun (WL/1–WL/3), then try a 7th booking to show `[FULL]`.*

### 8.2 Cancelling a middle seat with auto-promotion

![Cancel PNR 1002: Ravi auto-promoted into Seat 2](screenshots/promotion.png)

*Capture: option 2 with PNR 1002, then options 5 and 6 to show the confirmed list and the shortened waiting list.*

### 8.3 Edge cases: not found, invalid input, WL cancellation

![Edge cases: not found and invalid input](screenshots/edge_cases.png)

*Capture: option 4 with PNR 9999, `abc` and `9` at the menu, `Hi5` as a name, and `-5` as an age.*

### 8.4 Sample text output (from the scripted demo)

```text
[CONFIRMED] PNR 1001 | Kishan | Seat 1
[CONFIRMED] PNR 1002 | Varun | Seat 2
[CONFIRMED] PNR 1003 | Meera | Seat 3
[WAITING LIST] PNR 1004 | Ravi | Status WL/1
[WAITING LIST] PNR 1005 | Sneha | Status WL/2
[WAITING LIST] PNR 1006 | Arjun | Status WL/3
[FULL] Train is fully booked: 3/3 confirmed and 3/3 waiting. Booking rejected.

Enter PNR to cancel: 1002
[CANCELLED] PNR 1002 (Varun) released Seat 2.
[AUTO-PROMOTED] WL PNR 1004 (Ravi) -> CONFIRMED Seat 2. Remaining WL moved up by one.

=========== CONFIRMED LIST (3/3 seats) ===========
Seat   PNR    Name                   Age
----------------------------------------------
1      1001   Kishan                 20
2      1004   Ravi                   23
3      1003   Meera                  22

=========== WAITING LIST (2/3 slots) ===========
WL No.   PNR    Name                   Age
----------------------------------------------
WL/1     1005   Sneha                  24
WL/2     1006   Arjun                  25

[NOT FOUND] PNR 9999 does not exist.
  [INVALID] Please enter a number (digits only).
  [INVALID] Value must be between 1 and 7.
```

---

## 9. Testing Summary

| Test | Result |
|---|---|
| Scripted 8-step demo (`test_input.txt`) | All steps behave as expected |
| Promoting the **only** remaining WL passenger, then re-using the queue | `wlFront` and `wlRear` reset cleanly, no crash |
| Invalid input (`abc`, negatives, oversized lines, EOF) | Re-prompts, no infinite loop |
| AddressSanitizer, UBSan and LeakSanitizer run | No memory errors, no leaks |
| 400 randomised input sessions (fuzz) | No crashes or hangs |

---

## 10. Team Members

| Name | USN | Role |
|---|---|---|
| **Kishan Gowda M** | 1DS25AI048 | Struct design, Confirmed Linked List module (`confirmed_list.c`), Search and Testing |
| **K Varun Kumar** | [Varun's USN] | Waiting List Queue module (`waiting_queue.c`), Auto-Promotion logic, Menu and Input Validation |

Both members have commits in this repository's history and can explain every line of every file.

**AI assistance:** see [`AI_LOG.md`](AI_LOG.md) for the tool used, our key prompts, and what we verified and fixed ourselves.
