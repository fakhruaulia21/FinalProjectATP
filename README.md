# FinalProjectATP
# 🖨️ Printing Service Management System

A console-based application developed using **C++** to manage printing service orders, queue processing, completion history, and revenue reports.

This project is developed as part of the **Final Project Algoritma dan Pemrograman (ATP) 2026**.

## 📌 Project Overview

The Printing Service Management System is designed to help printing businesses manage customer print orders efficiently. The system provides features for managing order data, processing printing queues, tracking completed orders, and generating reports.

Each printing order contains customer information, document details, number of pages, number of copies, total price, and order status.

## ✨ Features

### 1. Order Management (Linked List)
- Add new printing orders.
- Display all printing orders.
- Update orders with `PENDING` status.
- Delete orders with `PENDING` status.
- Search orders by Print ID.

### 2. Queue Management (Queue)
- Add pending orders to the printing queue.
- Process the next order using FIFO (First In, First Out).
- Display all orders in the queue.

### 3. Completion History (Stack)
- Display completed orders.
- Show the latest completed order first (LIFO).
- Undo the latest completion and re-queue the order.

### 4. Sorting Algorithms
- **Bubble Sort:** Sort orders by number of pages (ascending).
- **Selection Sort:** Sort orders by total price (ascending).

### 5. Recursive Reports
- Calculate the total number of printed sheets.
- Calculate total revenue from completed orders.

## 📊 Data Structure

Each printing order consists of the following attributes:

| Attribute | Description |
|---|---|
| Print ID | Unique order identification |
| Customer Name | Customer's name |
| Document Name | Name of the document |
| Number of Pages | Number of pages per copy |
| Number of Copies | Number of copies requested |
| Total Price | Total printing cost |
| Status | Order status |

### Price Calculation

The system uses the following formula:

- **Total Sheets** = Number of Pages × Number of Copies
- **Total Price** = Total Sheets × Rp500

## 🔄 Order Status Workflow

Each order follows this status flow:

```text
PENDING
   |
   v
 ENQUEUE
   |
   v
 QUEUED
   |
   v
 PROCESS
   |
   v
COMPLETED
   |
   v
  UNDO
   |
   v
 QUEUED
```

**Status Description:**
- `PENDING`: Newly created order that has not entered the queue.
- `QUEUED`: Order waiting to be processed.
- `COMPLETED`: Order that has been successfully processed.

The Undo feature re-queues the latest completed order instead of restoring the entire previous program state.

## 🛠️ Technologies & Concepts

- **Programming Language:** C++
- **Interface:** Console-based application
- **Data Structures:**
  - Singly Linked List
  - Queue (Array-based)
  - Stack (Array-based)
- **Algorithms:**
  - Bubble Sort
  - Selection Sort
  - Recursion

All data structures are implemented manually without using STL containers such as `std::stack`, `std::queue`, `std::vector`, `std::list`, or `std::sort`.

## ⚙️ Business Rules

- Every Print ID must be unique and cannot be changed.
- New orders automatically receive `PENDING` status.
- Only `PENDING` orders can be updated or deleted.
- Only `PENDING` orders can enter the queue.
- Orders are processed according to FIFO.
- Completed orders are stored in the stack.
- Completion history follows LIFO.
- Undo re-queues the latest completed order.
- Sorting must not change the order of IDs in the queue or stack.
- Invalid inputs, empty structures, and full capacities must be handled properly.
- All numerical inputs must be positive.

 System | ATP 2026*
