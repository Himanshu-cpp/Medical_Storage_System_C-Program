# Pharmacy Management System (C)

A lightweight, console-based pharmacy inventory and billing application written in C. It stores medicine records and sales entries locally using binary files (`medicine.dat` and `sales.dat`) so data persists across runs.

## Features Implemented

* **Add Medicine (`addMedicine`)**: Adds new medicine entries with unique ID validation, name (supports spaces up to 29 characters), price, stock quantity, and expiry date (`DD MM YYYY`).
* **Search Medicine (`searchMedicine` / `searchID`)**: Looks up a medicine by ID and prints its details.
* **Update Stock (`updateStock`)**: Updates the available quantity for an existing medicine ID.
* **Expiry Check (`expiryCheck`)**: Compares each medicine's expiry date against a user-entered current date and flags expired items.
* **File Persistence (`saveMedicine`, `saveSales`, `loadData`)**: Reads and writes `struct Medicine` and `struct Sale` arrays in binary format.
* **Billing (`generateBill`)**: Started—currently validates sales capacity and prompts for medicine ID; stock deduction, total calculation, and saving sales still need to be completed.

## Project Status & Notes

* **Incomplete parts**: This snippet currently contains helper and feature functions (`addMedicine`, `searchMedicine`, `updateStock`, `expiryCheck`, and the start of `generateBill`), without a `main()` menu loop yet.
* **Capacity limit**: Both medicine and sales arrays are capped at `MAX = 100` records.
* **Input buffer tip**: If `scanf` encounters non-numeric input, clearing `stdin` before the next read prevents leftover characters from causing input issues.

## Compilation and Usage

Compile with `gcc`:

```bash
gcc pharmacy.c -o pharmacy
./pharmacy
```

*(Replace `pharmacy.c` with your source filename.)*

## Data Files

When run with a `main()` loop that calls `loadData()` on startup and saves changes, the program creates/uses:

* `medicine.dat` — binary storage for `struct Medicine` records.
* `sales.dat` — binary storage for `struct Sale` records.

## Planned Improvements

* Finish `generateBill()` (validate quantity, deduct stock, compute total, append to `s[]`, and call `saveSales()`).
* Add a `main()` interactive menu loop and input buffer clearing.
* Add strict calendar validation (such as days per month and leap years) and delete/list-all options.
