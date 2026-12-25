<h1 align="center">🛒 Supermarket Billing System</h1>

**A menu-driven C program for products and billing.** Add products, search them by ID and generate bills with discount and GST. Stock is updated after each sale, and records are saved in files.

<p align="center">
  <img src="https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white" alt="Language: C">
  <img src="https://img.shields.io/badge/Storage-Binary_files-24292F?style=for-the-badge" alt="Storage: binary files">
  <img src="https://img.shields.io/badge/Type-Mini_Project-E53935?style=for-the-badge" alt="Mini project">
</p>

> Mini project for **26GE005 Problem Solving Using C**, Bannari Amman Institute of Technology, Sathyamangalam. Academic year 2026–27, Semester I.

## 🧭 Quick navigation

[Preview](#-preview) · [Features](#-features) · [How it works](#-how-it-works) · [Run it](#-run-locally) · [Try it](#-try-it-step-by-step) · [Data](#-data-design) · [Tests](#-test-cases) · [Help](#-troubleshooting) · [Viva](#-viva-questions) · [Team](#-team)

## 👀 Preview

```text
===== SUPERMARKET BILLING SYSTEM =====
1. Add Product
2. Display Products
3. Search Product
4. Generate Bill
5. Exit
Enter your choice:
```

## ✨ Features

| Feature | What it does |
|---|---|
| ➕ Add product | Saves ID, name, price and stock, and rejects duplicate IDs |
| 📋 Display products | Lists every product with its price and stock |
| 🔍 Search | Finds one product by ID |
| 🧾 Generate bill | Calculates subtotal, discount, GST and total |
| 📦 Stock control | Reduces stock after each sale and prevents overselling |
| 💾 File storage | Keeps records in `products.dat` and `bills.dat` |

## 🔄 How it works

```mermaid
flowchart TD
    A([Start]) --> B[Show menu]
    B --> C{Choice}
    C -->|1| D[Add product]
    C -->|2| E[Display products]
    C -->|3| F[Search product]
    C -->|4| G[Generate bill]
    C -->|5| H([Exit])
    D <--> P[(products.dat)]
    E --> P
    F --> P
    G <--> P
    G <--> I[(bills.dat)]
    D --> B
    E --> B
    F --> B
    G --> B
```

### 🧮 Bill calculation

| Item | Rule |
|---|---|
| Amount | price × quantity |
| Discount | 5% of subtotal if it is Rs. 1000 or more, otherwise 0 |
| GST | 5% of (subtotal − discount) |
| Total | subtotal − discount + GST |

The GST and discount rates are sample values.

## 🚀 Run locally

You need GCC or another C compiler.

<details>
<summary><b>🐧 Linux or macOS</b></summary>

```bash
gcc supermarket_billing.c -o billing
./billing
```

</details>

<details>
<summary><b>🪟 Windows (MinGW)</b></summary>

```bash
gcc supermarket_billing.c -o billing.exe
billing.exe
```

</details>

<details>
<summary><b>🧱 Code::Blocks</b></summary>

Open `supermarket_billing.c` and press **F9** (Build and run).

</details>

## 🎮 Try it step by step

Click each step to see what to type. The menu is left out of these examples.

<details>
<summary><b>Step 1: Add two products</b></summary>

```text
Enter your choice: 1
Enter product ID: 101
Enter product name (one word): Rice
Enter price per unit: 60
Enter stock quantity: 50
Product added successfully.

Enter your choice: 1
Enter product ID: 102
Enter product name (one word): Oil
Enter price per unit: 150
Enter stock quantity: 20
Product added successfully.
```

</details>

<details>
<summary><b>Step 2: Generate a bill</b></summary>

```text
Enter your choice: 4

Bill No: 1001
Enter product ID (0 to finish): 101
Enter quantity: 10
Rice x 10 = 600.00
Enter product ID (0 to finish): 102
Enter quantity: 3
Oil x 3 = 450.00
Enter product ID (0 to finish): 0
---------------------------
Subtotal :    1050.00
Discount :      52.50
GST (5%) :      49.88
TOTAL    :    1047.38
```

</details>

<details>
<summary><b>Step 3: Check the updated stock</b></summary>

```text
Enter your choice: 2

ID     NAME                 PRICE   STOCK
-----------------------------------------
101    Rice                 60.00      40
102    Oil                 150.00      17
```

</details>

<details>
<summary><b>Step 4: Search and exit</b></summary>

```text
Enter your choice: 3
Enter product ID to search: 101
Name  : Rice
Price : 60.00
Stock : 40

Enter your choice: 5
Thank you. Program closed.
```

</details>

## 🧱 Data design

| Structure | Members | Saved in |
|---|---|---|
| `Product` | `int id`, `char name[30]`, `float price`, `int stock` | `products.dat` |
| `BillItem` | `int billNo`, `int productId`, `int quantity`, `float amount` | `bills.dat` |

## 🧪 Test cases

| Test | Expected result |
|---|---|
| Add the same ID twice | `Product ID already exists.` |
| Search for a missing ID | `Product not found.` |
| Bill more than the stock | `Insufficient stock.` with the available count |
| Bill Rs. 1000 or more | 5% discount, then GST |
| Enter an invalid menu choice | `Invalid choice. Try again.` |

## 🛟 Troubleshooting

<details>
<summary><b>Only the first part of a name was saved</b></summary>

The program reads one word, so `Basmati Rice` is saved as `Basmati`. Type a one-word name such as `BasmatiRice`.

</details>

<details>
<summary><b>Old records still appear</b></summary>

Close the program and delete both `products.dat` and `bills.dat` to start again.

</details>

## 🎤 Viva questions

<details>
<summary><b>Why are there two structures?</b></summary>

`Product` holds stock details and `BillItem` holds one sold item. The product ID links them.

</details>

<details>
<summary><b>How is the stock updated in the file?</b></summary>

The file is opened with `rb+`. After reading the product, `fseek()` moves back one record and `fwrite()` overwrites it.

</details>

<details>
<summary><b>How is the bill number generated?</b></summary>

`nextBillNumber()` reads `bills.dat` and adds 1 to the last bill number. The first bill is 1001.

</details>

## ⚠️ Limits

- Product names must be a single word.
- Products cannot be edited or deleted from the menu.
- Bill files store the items, not the discount, GST or total.

## 🗺️ Roadmap

- Edit and delete products
- Date-wise sales reports
- Low-stock alerts
- User login and barcode scanning

## 👥 Team

| Member | Contribution |
|---|---|
| [THIRUPATHI G] | Program design and product structure |
| [RITHICK NIRANJAN S] | Billing logic and file handling |
| [PRABU V] | Testing, documentation and presentation |
