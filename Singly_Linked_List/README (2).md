# Singly Linked List in C: My DSA Learning Journey

This repository documents my step-by-step journey of understanding the **Singly Linked List** data structure in C. I started with a single structure, built a list by hand, learned traversal, pointer-to-pointer and `typedef`, and have now moved on to **dynamic memory (`malloc`/`free`)** and **writing the list operations as functions**.

> **Status:** Work in progress (currently at Program 21). `InsertFirst` is complete; `InsertLast`, `Display` and `Count` are the next to be filled in. See the [Roadmap](#roadmap).

---

## Table of Contents

1. [Concept in one minute](#concept-in-one-minute)
2. [Progress at a glance](#progress-at-a-glance)
3. [Detailed walkthrough](#detailed-walkthrough)
   - [Phase 1: Building a list by hand (Programs 1-8)](#phase-1-building-a-list-by-hand-programs-1-8)
   - [Phase 2: Pointer to pointer and typedef (Programs 9-14)](#phase-2-pointer-to-pointer-and-typedef-programs-9-14)
   - [Phase 3: Dynamic memory (Programs 15-16)](#phase-3-dynamic-memory-programs-15-16)
   - [Phase 4: Functions for list operations (Programs 17-21)](#phase-4-functions-for-list-operations-programs-17-21)
4. [Where the code stands today](#where-the-code-stands-today)
5. [Things I noticed and learned](#things-i-noticed-and-learned)
6. [How to compile and run](#how-to-compile-and-run)
7. [Roadmap](#roadmap)
8. [Changelog](#changelog)

---

## Concept in one minute

A singly linked list is a chain of **nodes**. Each node stores:

- `data`: the value
- `next`: the address of the next node (`NULL` marks the end)

```
head
  |
  v
[11 | *]--->[21 | *]--->[51 | NULL]
```

The node used in the latest programs, with `typedef` aliases declared together with the struct:

```c
typedef struct node
{
    int data;
    struct node *next;   // self-referential pointer
}NODE, *PNODE, **PPNODE;
```

| Alias | Meaning |
|-------|---------|
| `NODE` | a node |
| `PNODE` | pointer to a node (`struct node *`) |
| `PPNODE` | pointer to a pointer to a node (`struct node **`) |

---

## Progress at a glance

| # | File | Topic | Key idea |
|---|------|-------|----------|
| 1 | `Program1.c` | Size of a node | `sizeof` on a self-referential struct |
| 2 | `program2.c` | Creating and linking nodes | Connect three nodes manually |
| 3 | `program3.c` | Printing node data | Access each node by its variable name |
| 4 | `program4.c` | The `head` pointer | Reach every node through `head` alone |
| 5 | `program5.c` | The `temp` pointer | Keep `head` safe, work with a copy |
| 6 | `program6.c` | Moving `temp` manually | Step-by-step traversal (**contains a bug**, see below) |
| 7 | `program7.c` | Traversal with `while` | Loop until `temp == NULL` |
| 8 | `program8.c` | Counting nodes | A counter inside the traversal loop |
| 9 | `program9.c` | Pointer to pointer | `struct node **` |
| 10 | `program10.c` | `typedef` declared | `NODE`, `PNODE`, `PPNODE` aliases |
| 11 | `program11.c` | `typedef` used | Cleaner code with the aliases |
| 12 | `program12.c` | Revision | Same as 10, now with `stdio.h` included |
| 13 | `program13.c` | Revision | Same as 11 (aliases in use) |
| 14 | `program14.c` | Combined `typedef` | Struct and aliases defined in a single statement |
| 15 | `program15.c` | `malloc` and `free` | First dynamically allocated node |
| 16 | `program16.c` | `malloc` with aliases | Same as 15 using `PNODE` / `NODE` |
| 17 | `program17.c` | Function skeletons | `InsertFirst`, `InsertLast` taking `PPNODE` |
| 18 | `program18.c` | Adding `Display` | Skeleton for printing the list |
| 19 | `program19.c` | Adding `Count` | Skeleton for counting nodes |
| 20 | `program20.c` | Node creation logic | Empty-list case for both insert functions |
| 21 | `program21.c` | `InsertFirst` complete | Non-empty case: link new node in front |

---

## Detailed walkthrough

### Phase 1: Building a list by hand (Programs 1-8)

#### Program 1: Size of a node (`Program1.c`)
**What I did:** Declared one `struct node` and printed `sizeof(obj)`.

**What I learned:** A struct can contain a pointer to its own type. The size is more than the simple sum of its members because of **padding**.

- On a 64-bit system: `int` (4) + padding (4) + pointer (8) = **16 bytes**
- On a 32-bit system: `int` (4) + pointer (4) = **8 bytes**

#### Program 2: Creating and linking nodes (`program2.c`)
**What I did:** Created three nodes (`obj1`, `obj2`, `obj3`) with data `11`, `21`, `51` and linked them:

```
obj1 -> obj2 -> obj3 -> NULL
```

**What I learned:** Linking means storing the address of one node in the `next` field of another. The last node's `next` is `NULL`. This program prints nothing; it only builds the structure.

#### Program 3: Printing the data (`program3.c`)
**What I did:** Same list, with a `printf` for each node's `data`.

**Output:**
```
11
21
51
```

**What I learned:** This works only because I know the variable names of all nodes, so it is not a real traversal yet.

#### Program 4: Introducing `head` (`program4.c`)
**What I did:** Added `struct node *head = NULL;` and set `head = &obj1;`. Printed using `head->data`, `head->next->data`, `head->next->next->data`. Also added `#pragma pack(1)` to remove padding (struct size becomes 12 bytes on 64-bit).

**What I learned:** One pointer (`head`) is enough to reach every node.

#### Program 5: Using `temp` (`program5.c`)
**What I did:** Added `temp = head;` and printed through `temp`.

**What I learned:** `head` should never be moved, because losing the first node's address means losing the whole list. Work with a copy.

#### Program 6: Moving `temp` step by step (`program6.c`)
**What I did:** Tried to print and advance `temp` one node at a time.

**Bug found while reviewing:** After `temp = temp->next`, `temp` already points to the *next* node, so I should print `temp->data` again, not `temp->next->data`.

| Step | `temp` points to | Expression | Result |
|------|------------------|------------|--------|
| 1 | `obj1` | `temp->data` | prints 11 |
| 2 | `obj2` | `temp->next->data` | prints **51** (skips 21) |
| 3 | `obj3` | `temp->next->next->data` | `obj3.next` is `NULL`, so this **dereferences NULL and crashes** |

**Corrected version:**
```c
printf("%d\n", temp->data);
temp = temp->next;

printf("%d\n", temp->data);
temp = temp->next;

printf("%d\n", temp->data);
temp = temp->next;
```

#### Program 7: Traversal with a `while` loop (`program7.c`)
```c
while (temp != NULL)
{
    printf("%d\n", temp->data);
    temp = temp->next;
}
```
**Output:** `11`, `21`, `51`

**What I learned:** This is the standard traversal pattern. It works for any length, including an empty list.

#### Program 8: Counting nodes (`program8.c`)
**What I did:** Added `int iCount = 0;` and incremented it once per node inside the loop.

**Output:** `Number of nodes are : 3`

**What I learned:** Traversal can do more than print, such as counting, searching, summing. This is the base for the `Count()` function.

---

### Phase 2: Pointer to pointer and typedef (Programs 9-14)

#### Program 9: Pointer to pointer (`program9.c`)
```c
struct node obj;
struct node *p  = &obj;   // pointer to a node
struct node **q = &p;     // pointer to a pointer to a node
```
```
q ---> p ---> obj
```

**What I learned:** `q` stores the address of `p`. This matters because a function that needs to **change** `head` itself (for example, inserting a new first node) must receive the *address of head* (a `struct node **`). Passing `head` by value would only change a local copy.

#### Program 10: `typedef` declared (`program10.c`)
Introduced `NODE`, `PNODE`, `PPNODE` as separate `typedef` lines, but did not use them yet.

#### Program 11: `typedef` in use (`program11.c`)
Rewrote Program 9 using the aliases: `NODE obj; PNODE p; PPNODE q;`

#### Program 12 and 13: Revision (`program12.c`, `program13.c`)
**What I did:** Repeated Programs 10 and 11 with `#include<stdio.h>` added, to make the setup match what the later programs need (`printf`).

**What I learned:** Practising the same pattern again (declare, then use aliases) made the pointer-to-pointer idea feel natural.

#### Program 14: Combined `typedef` (`program14.c`)
**What I did:** Merged the struct definition and all three aliases into one statement:

```c
typedef struct node
{
    int data;
    struct node *next;
}NODE, *PNODE, **PPNODE;
```

**What I learned:** One `typedef` can define several aliases at once. Inside the struct I still write `struct node *next`, because the alias `NODE` does not exist yet at that point. This became the standard header for all later programs.

---

### Phase 3: Dynamic memory (Programs 15-16)

#### Program 15: `malloc` and `free` (`program15.c`)
**What I did:** Created a node on the **heap** instead of declaring it as a local variable:

```c
struct node *ptr = NULL;

ptr = (struct node *)malloc(sizeof(struct node));

ptr->data = 11;
ptr->next = NULL;

printf("%d\n", ptr->data);

free(ptr);
```

**Output:** `11`

**What I learned:**
- `malloc` returns the address of a block of memory with the requested size.
- Memory from `malloc` stays until I release it with `free`, so every `malloc` needs a matching `free`.
- This is how real linked lists work: nodes are created at run time as needed.

#### Program 16: `malloc` with aliases (`program16.c`)
**What I did:** Same as Program 15 written with the aliases:

```c
PNODE ptr = NULL;
ptr = (PNODE)malloc(sizeof(NODE));
```

**What I learned:** `PNODE` and `NODE` make the allocation line shorter and easier to read.

---

### Phase 4: Functions for list operations (Programs 17-21)

#### Program 17: Function skeletons (`program17.c`)
**What I did:** Wrote the structure of the program before the logic: two functions with empty bodies, and a `main` that calls them.

```c
void InsertFirst(PPNODE first, int iNo);
void InsertLast (PPNODE first, int iNo);
```

`main` keeps `PNODE head = NULL;` and passes `&head`.

**What I learned:** `head` lives in `main`, and the functions need to modify it, so they take its **address** (`PPNODE`). Here is where Program 9 pays off. Planning the function signatures first is a good habit.

#### Program 18: Adding `Display` (`program18.c`)
**What I did:** Added `void Display(PNODE first)` and called it after the inserts.

**What I learned:** `Display` only reads the list, so it takes `PNODE` (the value of `head`), not `PPNODE`. **Rule of thumb:**

| Function needs to... | Parameter type |
|----------------------|----------------|
| change `head` (insert/delete first node) | `PPNODE` |
| only read the list (display/count/search) | `PNODE` |

#### Program 19: Adding `Count` (`program19.c`)
**What I did:** Added `int Count(PNODE first)` (temporary `return 0;`) and print its result in `main`.

**What I learned:** A function can return a result (`iRet`) while `main` decides how to print it. The loop will be the same one from Program 8.

#### Program 20: Creating the node (`program20.c`)
**What I did:** Wrote the first real logic in both insert functions:

```c
PNODE newn = NULL;

newn = (PNODE)malloc(sizeof(NODE));

newn->data = iNo;
newn->next = NULL;

if(*first == NULL)  // If LL is empty
{
    *first = newn;
}
else                // If LL contains at least 1 node
{
    // still to be written
}
```

**What I learned:**
- Every insert starts the same way: allocate, fill `data`, set `next = NULL`.
- `*first` is the actual `head` of `main`. Writing `*first = newn;` changes `head` itself.
- There are always **two cases**: empty list and non-empty list.

#### Program 21: `InsertFirst` complete (`program21.c`)
**What I did:** Filled the non-empty case of `InsertFirst`:

```c
newn->next = *first;   // new node points to the old first node
*first = newn;         // head now points to the new node
```

**Trace of `InsertFirst(&head, 51)`, then `21`, then `11`:**

```
Start:         head -> NULL
Insert 51:     head -> [51|NULL]
Insert 21:     head -> [21|*] -> [51|NULL]
Insert 11:     head -> [11|*] -> [21|*] -> [51|NULL]
```

**What I learned:** The order of the two lines matters. If I did `*first = newn;` first, I would lose the address of the old list. Always link the new node to the old list **before** moving `head`.

---

## Where the code stands today

Status of `program21.c`:

| Function | Status |
|----------|--------|
| `InsertFirst` | Done (empty and non-empty cases) |
| `InsertLast` | Empty case done, non-empty case still empty |
| `Display` | Skeleton only |
| `Count` | Skeleton only (returns 0) |

Because `Display` and `Count` are not written yet, the program currently prints only:

```
Number of nodes are : 0
Number of nodes are : 0
```

Also, since `InsertLast` has no logic in its non-empty branch, the nodes `101`, `111`, `121` are allocated but never linked. That is a **temporary memory leak** that disappears once the branch is written.

---

## Things I noticed and learned

- **Padding vs. `#pragma pack(1)`:** Programs 1-3 use default alignment, while 4 onward use packed structs. Packing saves memory but can be slower, and on some architectures unaligned pointer access is unsafe. It is fine for learning, but I should be careful in real projects.
- **Printing `sizeof`:** `sizeof` returns `size_t`, so the correct format specifier is `%zu` (Program 1 uses `%d`, which gives a warning).
- **Stack vs. heap:** Programs 2-14 use local variables (stack). From Program 15 the nodes live on the heap and must be freed.
- **Check `malloc`'s result:** `malloc` can return `NULL` when memory runs out. Right now my code does not check this; I should add `if(newn == NULL)` handling.
- **Casting `malloc`:** `(PNODE)malloc(...)` is optional in C, but it is harmless and keeps the code valid if compiled as C++.
- **Free the whole list:** Program 15 frees a single node. For a full list I need a loop (or a `DeleteAll` function) that frees every node before the program ends.
- **Unused parameter warnings:** Empty function bodies (Programs 17-19) produce warnings such as "unused parameter"; they will go away as I write the logic.
- **Never dereference `NULL`:** Program 6 showed how an extra `->next` at the end of the list leads to a crash.
- **Naming:** `Program1.c` starts with a capital letter while the rest are lowercase. I should rename it to `program1.c` for consistency.
- **Naming style used in functions:** `newn` (new node), `first` (head received by the function), `iNo` (integer number), `iRet` (integer return value).

---

## How to compile and run

Using GCC:

```bash
gcc program21.c -o program21
./program21        # Linux / macOS
program21.exe      # Windows
```

Compile with warnings turned on to catch mistakes early:

```bash
gcc -Wall -Wextra program21.c -o program21
```

---

## Roadmap

- [x] Node structure and manual linking (Programs 1-8)
- [x] Pointer to pointer and `typedef` (Programs 9-14)
- [x] Dynamic node creation with `malloc` and `free` (Programs 15-16)
- [x] Function skeletons and `PPNODE` parameter (Programs 17-19)
- [x] `InsertFirst()` (Program 21)
- [ ] `InsertLast()` (non-empty case: traverse to the last node, then link)
- [ ] `Display()` as a function
- [ ] `Count()` as a function
- [ ] `InsertAtPos()`
- [ ] `DeleteFirst()`
- [ ] `DeleteLast()`
- [ ] `DeleteAtPos()`
- [ ] Searching for an element
- [ ] Freeing the entire list (no memory leaks)
- [ ] Checking `malloc` for failure
- [ ] Doubly linked list
- [ ] Circular linked list
- [ ] Stack and Queue using linked lists

---

## Changelog

| Date | Update |
|------|--------|
| Dec 2026 | Added Programs 1-11: node basics, linking, traversal, counting, pointer to pointer, `typedef` |
| 8 Dec 2026 | Added Programs 12-21: combined `typedef`, `malloc`/`free`, function skeletons, `InsertFirst` completed |

*(Add a new row here every time I add or change programs.)*

---

### Template for new programs

Copy this block under the matching phase in "Detailed walkthrough" whenever I add a new program:

```markdown
#### Program N: Title (`programN.c`)
**What I did:** ...

**Output:**
(paste output here)

**What I learned:** ...
```
