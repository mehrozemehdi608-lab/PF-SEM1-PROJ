
# Inventory & Sales Tracker

A C++ based Inventory Management System developed as a Semester 1 academic project. This application helps manage product inventory, track sales, calculate revenue, and maintain records using file handling.

## About the Project

The Inventory & Sales Tracker is a console-based application designed to simplify basic inventory and sales management operations.

It allows users to add, update, delete, and search products while keeping track of available stock and recorded sales. The system also provides sales reports, identifies top-selling products, and calculates total revenue.

The project was developed to apply fundamental C++ programming concepts to a practical real-world problem.

## Features

- **Add Products:** Add new products with unique IDs, names, prices, and quantities.
- **Update Products:** Modify existing product prices and stock quantities.
- **Delete Products:** Remove products from the inventory.
- **View Inventory:** Display all available products and their details.
- **Search Products:** Find products using their unique ID or name.
- **Record Sales:** Record product sales and automatically update available stock.
- **Discount System:** Automatically apply discounts based on the total bill amount.
- **Sales Report:** View previously recorded sales and their details.
- **Top-Selling Product:** Identify the product or products with the highest sales quantity.
- **Revenue Tracking:** Calculate and display total revenue generated through sales.
- **Data Persistence:** Store product and sales records in text files using file handling.
- **Clear Inventory:** Clear all stored inventory and sales records.

## Discount Policy

The system automatically applies discounts according to the total bill amount:

| Total Bill Amount | Discount |
|---|---|
| PKR 10,000 – PKR 20,000 | 5% |
| Above PKR 20,000 | 15% |
| Below PKR 10,000 | No Discount |

## Technologies Used

- **Programming Language:** C++
- **Libraries:** iostream, string, fstream, iomanip
- **Data Storage:** Text Files
- **Concepts:** Structures, Arrays, Functions, Loops, Conditional Statements, File Handling, and Basic Data Validation.

## Project Structure

```text
Inventory-Management-System/
│
├── main.cpp
├── products.txt
├── sales.txt
└── README.md
```

**Note:** The `products.txt` and `sales.txt` files are automatically created when the application saves data.

## Learning Outcomes

Through this project, I gained practical experience in:

- Implementing structures and arrays in C++.
- Dividing a program into reusable functions.
- Applying conditional statements and loops.
- Performing product searching and updating operations.
- Managing files through C++ file handling.
- Implementing basic inventory and sales calculations.
- Developing a menu-driven console application.

## Academic Project

**Project Name:** Inventory & Sales Tracker

**Project Type:** Semester 1 Academic Project

**Programming Language:** C++

**Developed By:** [Your Name]

**Collaborator:** [Friend's Name]

---

This project represents an important step in my programming journey. I look forward to building more practical applications and improving my software development skills.

**Feedback and suggestions are welcome!**
