# AI Usage Log

**Project:** Railway Waiting List (WL) Management System
**Course:** 1BAI303 · Data Structures and Applications · III Semester · 2026–27
**Instructor:** Prof. Aman Kumar
**Team:** Kishan Gowda M (1DS25AI048) · K Varun Kumar ([Varun's USN])

> **How to use this file:** every `[FILL IN]` marker is a place where only *you two* know the truth: the exact bug you found, the line you changed, or what you checked yourselves. Replace each marker with specifics (file, function, what was wrong, what you did) before you push. Delete the italic hints once you have filled a cell.

---

## 1. Tool Used

| Item | Details |
|---|---|
| **Tool Used** | Claude (Anthropic), claude.ai chat interface (Claude Sonnet 5.5) |
| **Role of the tool** | Pair programmer: code generation, adversarial code review, test-script design, documentation drafts |
| **Other AI tools used** | None. *[FILL IN: list any other tool you used, or confirm "None"]* |
| **Language and compiler** | C (C11), `gcc -Wall -Wextra -std=c11` |

---

## 2. Usage Log

| Stage | Key Prompt Summary | What AI Generated | What We Manually Verified / Fixed |
|---|---|---|---|
| **1. Requirements and design** | Asked the AI to act as a pair programmer for the 1BAI303 capstone: Railway WL system using a singly linked list (confirmed) plus a linked-list queue (waiting list). Pure C or C++, nothing from the STL. `MAX_CONFIRMED = 3` and `MAX_WL = 3` as constants. Eight operations, the 5 edge cases, a 4-file split, and inline pointer comments. | Module split (`railway.h`, `confirmed_list.c`, `waiting_queue.c`, `main.c`). One shared `Passenger` node used by both structures. Confirmed list kept **sorted by seat**. Design of the auto-promotion flow. | *[FILL IN: did you question the shared-node design or the sorted-list idea? Which parts of the design did you re-draw by hand for the PPT?]* |
| **2. Code generation** | Same prompt as Stage 1, asking for complete code and the exact compile command. | Complete C source for all four files: `cl_*` list functions, `wl_*` queue functions, `promoteFromWaitingList`, menu loop, `readLine` and `readInt` helpers, PNR generator, search and exit cleanup. | *[FILL IN: how you compiled it yourselves; any compiler warning or error you hit; which functions you traced line by line on paper, e.g. `cl_deleteByPnr`, `wl_cancelByPnr`, `wl_dequeue`]* |
| **3. AI self-testing** | (Part of the Stage 2 work.) | AI compiled the code with AddressSanitizer and UBSan and ran scripted sessions covering booking, fill, WL, full, promotion, WL cancel, duplicate and invalid input. | *[FILL IN: did you re-run the tests on your own machine? What output did you see?]* |
| **4. Adversarial code review** | Asked the AI to act as an adversarial reviewer: look for memory leaks, dangling pointers (especially promoting the only WL passenger so front and rear both become NULL), and input-buffer infinite loops on `abc`. Also asked for an 8-step test script and exact fixes. | Confirmed the pointer logic held (only-WL promotion, rear removal, `abc` input, 5000-character lines, EOF). Reported **2 verified bugs and 3 weak spots**. Bugs: (1) duplicate check bypassed by extra spaces such as `"Alice "`, plus silent truncation of long names and rejection of names like `D'Souza`; (2) Windows `\r\n` line endings made every name invalid. Weak spots: (3) no capacity or precondition checks inside `cl_insertSorted` and `wl_enqueue`; (4) `goto done` in `main`; (5) an unguarded pointer walk in `checkStatus`. Supplied code for each fix, an 8-step test script (`test_input.txt`) and a 400-run fuzz test. | *[FILL IN: which of the findings above you reproduced yourselves (type `Alice` then `Alice ` and watch both book). Which fixes you applied, and in which file and function. Anything you chose NOT to apply, and why.]* |
| **5. Applying fixes and re-testing** | Applied the review fixes to our own repository. | Fix code for `readLine`, `readName` (plus a new `trim`), `assert` preconditions, the `running` flag replacing `goto`, and a new `wl_search` function. | *[FILL IN: exact lines you changed, who changed what (Kishan or Varun), the commit messages, and the result of re-running `test_input.txt` after the change]* |
| **6. Documentation** | Asked for `README.md` and `AI_LOG.md` matching the course rubric: problem, why this structure and why not an array or stack, complexity table for every function, edge cases, compile command, screenshots, team table. | Draft `README.md` and this log template. | *[FILL IN: what you corrected in the README. For example, check every row of the complexity table against your code, check function names match, and confirm the compile command works. Note any formatting changes.]* |
| **7. Live demo and screenshots** | Used the AI's 8-step script as the demo plan. | Step-by-step input script and expected output. | *[FILL IN: date and machine you ran the demo on; the three screenshots you captured (`booking.png`, `promotion.png`, `edge_cases.png`); anything that behaved differently from the expected output]* |
| **8. Viva preparation** | *[FILL IN: did you ask the AI to quiz you? What did you ask it?]* | *[FILL IN: what it produced, if anything]* | *[FILL IN: how each member practised explaining their own module, e.g. Kishan walked through `cl_insertSorted` and `cl_deleteByPnr`; Varun walked through `wl_dequeue` and `promoteFromWaitingList`]* |

*Add rows above for any extra prompts you used (for example, changing capacity, adding a feature, or debugging a compiler error).*

---

## 3. Changes and Fixes We Made Ourselves

Use this table as the detailed record behind the last column of Section 2. One row per change.

| # | File and function | What was wrong or changed | How we found it | What we did |
|---|---|---|---|---|
| 1 | *[FILL IN]* | *[FILL IN: e.g. name with trailing space bypassed the duplicate check]* | *[FILL IN: e.g. typed "Alice" then "Alice " in the running program]* | *[FILL IN: e.g. added trim() before the duplicate check]* |
| 2 | *[FILL IN]* | *[FILL IN]* | *[FILL IN]* | *[FILL IN]* |
| 3 | *[FILL IN]* | *[FILL IN]* | *[FILL IN]* | *[FILL IN]* |
| 4 | *[FILL IN]* | *[FILL IN: formatting, naming or comment changes also count]* | *[FILL IN]* | *[FILL IN]* |
| 5 | *[FILL IN]* | *[FILL IN]* | *[FILL IN]* | *[FILL IN]* |

---

## 4. Who Did What (AI vs. Us)

*For the "what AI did and what you did" slide of the PPT.*

| | AI (Claude) | Kishan | Varun |
|---|---|---|---|
| **Design** | Proposed the module split, shared node and sorted list | *[FILL IN]* | *[FILL IN]* |
| **Confirmed list** (`confirmed_list.c`) | First draft of all `cl_*` functions | *[FILL IN]* | n/a |
| **Waiting queue and promotion** (`waiting_queue.c`) | First draft of all `wl_*` functions and `promoteFromWaitingList` | n/a | *[FILL IN]* |
| **Menu and validation** (`main.c`) | First draft of the menu loop, `readLine`, `readInt`, `readName` | *[FILL IN]* | *[FILL IN]* |
| **Testing** | Wrote the 8-step script and ran the fuzz test | *[FILL IN]* | *[FILL IN]* |
| **Documentation** | Drafted `README.md` and `AI_LOG.md` | *[FILL IN]* | *[FILL IN]* |

---

## 5. Course Rule Checklist

Tick each box (`[x]`) only after you have verified it yourselves.

- [ ] The data structure (node, every insert, delete and search) is written by us in pointers, with **no STL containers or library collections**
- [ ] Every member can explain every line of the code in the viva
- [ ] All 5 edge cases (empty, full, not found, duplicate, invalid input) were demonstrated by running the program
- [ ] The GitHub history shows commits from **both** members
- [ ] `README.md`, `AI_LOG.md`, the PPT (6–8 slides) and the source are pushed **before** the second-last lab session starts
- [ ] The group and the application were registered with the course instructor

---

## 6. Declaration

We used the AI tool named above as an assistant. The code was reviewed, compiled, run and tested by us, and the entries in this log describe what the AI produced and what we did ourselves.

| Name | USN | Signature / Date |
|---|---|---|
| Kishan Gowda M | 1DS25AI048 | *[FILL IN]* |
| K Varun Kumar | [Varun's USN] | *[FILL IN]* |
