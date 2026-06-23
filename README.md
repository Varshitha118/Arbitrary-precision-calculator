# 🧮 Arbitrary Precision Calculator in C

A powerful and efficient **Arbitrary Precision Calculator** developed in **C** using **Data Structures**. This project performs arithmetic operations on extremely large integers that exceed the storage capacity of standard data types. The calculator uses **Linked Lists** to represent numbers digit by digit, enabling computations on numbers of virtually unlimited length.

## 🚀 Features

- ➕ Addition of large integers
- ➖ Subtraction of large integers
- ✖️ Multiplication of large integers
- ➗ Division of large integers
- ♾️ Supports numbers of arbitrary length
- 📋 Uses Linked Lists for storage and manipulation
- ⚡ Efficient memory utilization
- 💻 Command-line based application

## 🛠️ Technologies Used

* C Programming
* Linked Lists
* Dynamic Memory Allocation
* Data Structures and Algorithms (DSA)

## 📂 Project Structure

```text
├── main.c
├── apc.c
├── add.c
├── sub.c
├── mul.c
├── div.c
├── apc.h
└── README.md
```

## ⚙️ How It Works

1. Large numbers are accepted as command-line arguments.
2. Each digit is stored in a node of a linked list.
3. Arithmetic operations are performed digit by digit.
4. Carry and borrow are handled similarly to manual calculations.
5. The final result is stored in another linked list and displayed to the user.

This approach removes the limitations imposed by built-in data types such as `int`, `long`, and `long long`.

## ▶️ Compilation

```bash
gcc *.c -o apc
```

## ▶️ Usage

### Addition

```bash
./a.out 123456789123456789 + 987654321987654321
```

Output:

```text
1111111111111111110
```

### Subtraction

```bash
./a.out 987654321987654321 - 123456789123456789
```

Output:

```text
864197532864197532
```

### Multiplication

```bash
./a.out 123456789 * 987654321
```

Output:

```text
121932631112635269
```

### Division

```bash
./a.out 987654321 / 12345
```

Output:

```text
80004
```

## 🎯 Learning Outcomes

* Understanding Arbitrary Precision Arithmetic
* Linked List Implementation
* Handling Large Numbers Beyond Data Type Limits
* Algorithm Design for Arithmetic Operations
* Improving Problem-Solving Skills using DSA
