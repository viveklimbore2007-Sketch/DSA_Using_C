# Singly Linked List in C: My DSA Learning Journey

This repository documents my step-by-step journey of understanding the **Singly Linked List** data structure in C. I started with a single structure, then built a list by hand, learned to traverse it, and then moved on to pointer-to-pointer and `typedef`.

> **Status:** Work in progress. I will keep adding programs as I learn more (see the [Roadmap](#roadmap)).

---

## Table of Contents

1. [Concept in one minute](#concept-in-one-minute)
2. [Progress at a glance](#progress-at-a-glance)
3. [Detailed walkthrough](#detailed-walkthrough)
4. [Things I noticed and learned](#things-i-noticed-and-learned)
5. [How to compile and run](#how-to-compile-and-run)
6. [Roadmap](#roadmap)
7. [Changelog](#changelog)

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

The node used in every program:

```c
struct node
{
    int data;
    struct node *next;   // self-referential pointer
};
```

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

---

## Detailed walkthrough

### Program 1: Size of a node (`Program1.c`)
**What I did:** Declared one `struct node` and printed `sizeof(obj)`.

**What I learned:** A struct can contain a pointer to its own type. The size is more than the simple sum of its members because of **padding**.

- On a 64-bit system: `int` (4) + padding (4) + pointer (8) = **16 bytes**
- On a 32-bit system: `int` (4) + pointer (4) = **8 bytes**

---

### Program 2: Creating and linking nodes (`program2.c`)
**What I did:** Created three nodes (`obj1`, `obj2`, `obj3`) with data `11`, `21`, `51` and linked them:

```
obj1 -> obj2 -> obj3 -> NULL
```

**What I learned:** Linking means storing the address of one node in the `next` field of another. The last node's `next` is set to `NULL` to mark the end of the list. This program prints nothing; it only builds the structure.

---

### Program 3: Printing the data (`program3.c`)
**What I did:** Same list as Program 2, with a `printf` for each node's `data`.

**Output:**
```
11
21
51
```

**What I learned:** This works only because I know the variable names of all nodes, so it is not a real traversal yet. It does not scale to a list of unknown length.

---

### Program 4: Introducing `head` (`program4.c`)
**What I did:** Added `struct node *head = NULL;` and set `head = &obj1;`. Printed using:

```c
head->data
head->next->data
head->next->next->data
```

I also added `#pragma pack(1)` to remove padding (struct size becomes 12 bytes on 64-bit).

**What I learned:** One pointer (`head`) is enough to reach every node. `head` holds the address of the first node, and the `->` operator follows the chain.

---

### Program 5: Using `temp` (`program5.c`)
**What I did:** Added a second pointer, `temp = head;`, and printed through `temp`.

**What I learned:** `head` should never be moved, because if I lose the first node's address I lose the whole list. Work with a copy (`temp`) instead.

---

### Program 6: Moving `temp` step by step (`program6.c`)
**What I did:** Tried to print and advance `temp` one node at a time:

```c
printf("%d\n", temp->data);
temp = temp->next;

printf("%d\n", temp->next->data);   // <-- problem
temp = temp->next;

printf("%d\n", temp->next->next->data);  // <-- problem
temp = temp->next;
```

**Bug I found while reviewing:** After `temp = temp->next`, `temp` already points to the *next* node, so I should print `temp->data` again, not `temp->next->data`.

What actually happens:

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

**What I learned:** Once a pointer moves, the same expression (`temp->data`) is reused every time, which is exactly the pattern a loop will repeat in Program 7.

---

### Program 7: Traversal with a `while` loop (`program7.c`)
**What I did:** Replaced the repeated statements with a loop:

```c
while (temp != NULL)
{
    printf("%d\n", temp->data);
    temp = temp->next;
}
```

**Output:**
```
11
21
51
```

**What I learned:** This is the standard traversal pattern for a linked list. It works for any length, including an empty list (`head == NULL`).

---

### Program 8: Counting nodes (`program8.c`)
**What I did:** Added `int iCount = 0;` and incremented it once per node inside the traversal loop.

**Output:**
```
Number of nodes are : 3
```

**What I learned:** Traversal can be used for more than printing, such as counting, searching, summing, and so on. This is the base for a `Count()` function later.

---

### Program 9: Pointer to pointer (`program9.c`)
**What I did:**

```c
struct node obj;
struct node *p  = &obj;   // pointer to a node
struct node **q = &p;     // pointer to a pointer to a node
```

```
q ---> p ---> obj
```

**What I learned:** `q` stores the address of `p`. This matters because when a function needs to **change** `head` itself (for example, inserting a new first node), it must receive the *address of head*, which is a `struct node **`. Passing `head` by value would only change a local copy.

---

### Program 10: `typedef` declared (`program10.c`)
**What I did:** Introduced aliases but did not use them yet:

```c
typedef struct node   NODE;    // a node
typedef struct node * PNODE;   // pointer to a node
typedef struct node **PPNODE;  // pointer to a pointer to a node
```

---

### Program 11: `typedef` in use (`program11.c`)
**What I did:** Rewrote Program 9 using the aliases:

```c
NODE   obj;
PNODE  p = NULL;
PPNODE q = NULL;
```

**What I learned:** Aliases make the code shorter and easier to read, and they are the style I will use for all the upcoming functions.

---

## Things I noticed and learned

- **Padding vs. `#pragma pack(1)`:** Programs 1-3 use default alignment, while 4-11 use packed structs. Packing saves memory, but it can be slower and, on some architectures, unsafe for unaligned pointer access. It is fine for learning, but I should be careful in real projects.
- **Printing `sizeof`:** `sizeof` returns `size_t`, so the correct format specifier is `%zu` (I used `%d` in Program 1, which works on most systems but gives a warning).
- **All nodes so far are on the stack:** `obj1`, `obj2` and `obj3` are normal local variables. A real linked list creates nodes **dynamically** with `malloc`, which is the next big step.
- **`<stdlib.h>`** is currently used only for `EXIT_SUCCESS`. It will matter more once I start using `malloc` and `free`.
- **Never dereference `NULL`:** Program 6 showed how an extra `->next` at the end of the list leads to a crash.
- **Unused variable warnings:** In Programs 9-11, `q` is assigned but never used. This is expected, since these are demonstration programs.
- **Naming:** `Program1.c` starts with a capital letter while the rest are lowercase. I should rename it to `program1.c` for consistency.

---

## How to compile and run

Using GCC:

```bash
gcc program7.c -o program7
./program7        # Linux / macOS
program7.exe      # Windows
```

Compile with warnings turned on to catch mistakes early:

```bash
gcc -Wall -Wextra program7.c -o program7
```

---

## Roadmap

Planned next (I will tick these off as I add them):

- [ ] Dynamic node creation with `malloc`
- [ ] `Display()` as a function
- [ ] `Count()` as a function
- [ ] `InsertFirst()` (uses `PPNODE`)
- [ ] `InsertLast()`
- [ ] `InsertAtPos()`
- [ ] `DeleteFirst()`
- [ ] `DeleteLast()`
- [ ] `DeleteAtPos()`
- [ ] Searching for an element
- [ ] Freeing memory (`free`) to avoid leaks
- [ ] Doubly linked list
- [ ] Circular linked list
- [ ] Stack and Queue using linked lists

---

## Changelog

| Date | Update |
|------|--------|
| Dec 2026 | Added Programs 1-11: node basics, linking, traversal, counting, pointer to pointer, `typedef` |

*(Add a new row here every time I add or change programs.)*

---

### Template for new programs

Copy this block under "Detailed walkthrough" whenever I add a new program:

```markdown
### Program N: Title (`programN.c`)
**What I did:** ...

**Output:**
(paste output here)

**What I learned:** ...
```
