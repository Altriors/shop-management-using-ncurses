# Supermarket Management System (C with ncurses)

A terminal-based Supermarket Management System written in C using the ncurses library. This application provides a simple and interactive interface for managing products, inventory, shopping cart, and checkout directly from the Linux terminal.

This project is designed and tested specifically in a Linux (Ubuntu) environment.

---

## Features

### Shopkeeper Portal

* Add new products
* View inventory
* Modify product price and quantity

### Customer Portal

* Browse available products
* Add products to cart
* View shopping cart
* Checkout and generate receipt

### Interface Features

* Interactive terminal UI using ncurses
* Color-based interface
* Keyboard-controlled navigation
* Real-time inventory updates

---

## Technologies Used

* C Programming Language
* ncurses library
* Linux / Ubuntu terminal

---

## System Requirements

Recommended environment:

* Ubuntu Linux (Tested on Ubuntu 22.04+)
* GCC compiler
* ncurses library

This program works best in a Linux terminal. Windows CMD or PowerShell is not recommended unless using WSL.

---

## Installation and Setup

### Step 1: Install required packages

On Ubuntu, run:

```bash
sudo apt update
sudo apt install build-essential
sudo apt install libncurses5-dev libncursesw5-dev
```

---

### Step 2: Clone the repository

```bash
git clone https://github.com/Altriors/shop-management-using-c.git
cd shop-management-using-c
```

---

### Step 3: Compile the program

```bash
gcc shopnuc.c -o shopnuc -lncurses
```

---

### Step 4: Run the program

```bash
./shopnuc
```

---

## How to Use

### Main Menu Options

1. Shopkeeper Portal
2. Customer Portal
3. Exit

---

### Shopkeeper Portal

Allows the shopkeeper to:

* Add new products
* View inventory
* Modify existing products

---

### Customer Portal

Allows customers to:

* Browse products
* Add items to cart
* View cart
* Checkout and generate receipt

---

## Project Structure

```
shop-management-using-c/
│
├── shopnuc.c
├── README.md
```

---

## Important Notes

* This project is designed for Linux/Ubuntu environment.
* ncurses library is required.
* Data is stored in memory (not persistent after program exit).
* Best viewed in full-screen terminal.

---

## Future Improvements

* Save inventory to file
* Load inventory from file
* User login system
* Delete products
* Remove items from cart
* Better UI using ncurses windows
* Persistent storage

---

