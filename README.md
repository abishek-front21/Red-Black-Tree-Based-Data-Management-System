# Red Black Tree – Emertxe Data Structures Project

A menu-driven Red Black Tree implementation in C.

## Features

1. Insert elements (duplicate values are rejected)
2. Display the tree with RED/BLACK labels
3. Search
4. Find maximum
5. Find minimum
6. Delete a selected value
7. Delete minimum
8. Delete maximum
9. Exit and release allocated memory

The implementation uses a shared black NIL sentinel and parent pointers. Insertion and deletion use the standard Red Black Tree rotations and fix-up cases.

## Requirements

- GCC compiler
- Linux terminal, Ubuntu, WSL, or Windows with MinGW GCC

## Compile on Linux / Ubuntu / WSL

Open a terminal in this folder and run:

```bash
make
```

Or compile directly:

```bash
gcc -Wall -Wextra -std=c11 -g main.c red_black_tree.c -o red_black_tree
```

## Run

```bash
./red_black_tree
```

## Clean generated files

```bash
make clean
```

## Example test

Choose option 1 and insert: 18, 12, 89, 14, 20.
Choose option 2 to display the tree.
Then test search, minimum, maximum, deletion, delete minimum and delete maximum.

Note: The displayed tree is printed sideways. The right subtree appears above its parent and the left subtree appears below it. The exact shape and colors are determined by the balancing algorithm.
