# P216 – GST Invoice Generator with Item Slabs

A menu-driven C++ console application that creates GST invoices for goods, services, and GST-exempt items. It calculates each line's taxable value and tax, prints the invoice summary, and can append invoices to a text file for later viewing.

## Project details

- **Project ID:** P216
- **Domain:** Finance
- **Difficulty:** Medium
- **Estimated time:** 5–6 hours
- **Language:** C++ (C++11 or later)

## Features

1. Create an invoice for a customer.
2. Add multiple goods, services, and GST-exempt line items.
3. Enter a GST percentage for each taxable goods/service item.
4. Calculate line-item taxable value and tax.
5. Display taxable value, total GST, and grand total.
6. Save invoices in `invoices.txt` using append mode.
7. View previously saved invoices.

## OOP concepts demonstrated

| Concept | Where it is used |
|---|---|
| Classes and objects | `Item`, `GoodsItem`, `ServiceItem`, `ExemptItem`, and `Invoice` |
| Inheritance | Three item categories inherit from `Item` |
| Function overriding | Derived classes override `tax()`, `taxRate()`, and `itemType()` |
| Virtual functions | Invoice processes different item types through `Item*` pointers |
| Constructors/destructors | Objects initialise data; `Invoice` releases its dynamic array and item objects |
| Dynamic memory / array of objects | `Invoice` manages a dynamically allocated array of base-class pointers |
| File handling | `ofstream` appends invoices and `ifstream` reads saved invoices |
| Exception handling | File-write errors are reported with an exception |

## Project structure

```text
P216_GST_Invoice_Generator/
├── main.cpp
├── README.md
└── invoices.txt   (created automatically when the first invoice is saved)
```

## Requirements

- A C++ compiler such as GCC/MinGW (g++) or a recent Visual Studio C++ compiler.
- Windows, Linux, or macOS terminal.

## Run on Windows (PowerShell)

Open PowerShell in the project folder and run:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o gst_invoice.exe
.\gst_invoice.exe
```

If `g++` is not recognised, install/configure a C++ compiler such as MinGW-w64 and reopen PowerShell.

## Run on Linux / macOS

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o gst_invoice
./gst_invoice
```

## How to use

1. Choose **1 – Create a new invoice**.
2. Enter the customer name and number of line items.
3. For each item, enter its name, category, quantity, unit price, and GST rate when applicable.
4. Review the invoice totals.
5. Choose whether to save it.
6. Choose **2 – View saved invoices** to read invoices stored in `invoices.txt`.
7. Choose **3 – Exit** to close the program.

## Calculation

For each line item:

```text
Taxable value = Quantity × Unit price
GST amount    = Taxable value × GST rate / 100
```

Invoice totals:

```text
Total taxable value = Sum of all line taxable values
Total GST           = Sum of all line GST amounts
Grand total         = Total taxable value + Total GST
```

GST-exempt items use a 0% rate.

## Important note

This is an educational project. The user enters the GST rate for each taxable item. The program does not determine legally applicable GST rates, split GST into CGST/SGST/IGST, validate GSTINs, or generate a legally compliant tax invoice. Confirm applicable rates and invoice requirements from an authoritative source before using any real business invoice.

## Data storage

Saved invoices are written to `invoices.txt` in the folder from which the program is run. New invoices are appended; existing saved invoices are not overwritten.

## Troubleshooting

- **`g++` is not recognised:** install/configure MinGW-w64 or another GCC distribution and add its `bin` directory to PATH.
- **Program cannot save invoices:** check that the folder is writable and that the program is being run from the intended project folder.
- **`invoices.txt` is missing:** it is created automatically only after an invoice is saved successfully.

## Author

Student Project – P216
