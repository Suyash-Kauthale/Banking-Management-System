# Online Bank Management System

Course project for **CS2303 Object Oriented Programming (C++)**,
Vishwakarma Institute of Technology, Pune.

A console-based bank management system written in C++ that demonstrates the core
concepts of object-oriented programming: classes, encapsulation, inheritance,
run-time polymorphism, operator overloading, file handling, exception handling and
templates.

> **Status:** All coding milestones complete (M1–M8). Documentation (M9): UML, concept map and test table done; final report pending.

## Features

Planned features. Each one is ticked when its milestone is complete.

- [x] Savings and Current accounts with their own withdrawal rules
- [x] Open and close accounts, deposit, withdraw and transfer
- [x] Customers linked to their accounts
- [x] Transaction history and mini statement
- [x] Accounts sorted by balance
- [x] Data saved to files and loaded again on startup
- [x] Login with Admin and Customer roles
- [x] Fixed Deposit account with lock-in period and early-withdrawal penalty
- [x] Clear error messages for every invalid input (exception handling)
- [x] Interest posting and admin report

## System Architecture

```
   ConsoleUI            menus and input — the only class that uses cin/cout
      │
      ▼
   Bank                 banking logic
      │ owns ──▶ Accounts, Customers, Transactions
      │                Account (abstract)
      │                  ├── SavingsAccount
      │                  ├── CurrentAccount
      │                  └── FixedDepositAccount
      ▼
   Storage (abstract)   saving and loading data
      └── FileStorage   text and binary files
```

The banking classes never print anything; they return results and the user
interface decides what to display. Storage is behind an abstract class, so the way
data is saved can change without touching the banking logic.

## Milestones

| Milestone | Work | Syllabus units |
|---|---|---|
| M0 | Setup, repository, architecture | — |
| M1 | `Account` hierarchy (abstract base, Savings, Current) | 1, 2, 4 |
| M2 | `Bank` class, console menu, input validation | 2, 4 |
| M3 | `Customer` and `Transaction` classes, mini statement | 2, 3 |
| M4 | `Date` class, operator overloading, friend functions, sorting | 3 |
| M5 | File handling — text and binary files, file pointers | 5 |
| M6 | Login, Admin and Customer roles, Fixed Deposit account | 4, 6 |
| M7 | Exceptions, templates, SOLID principles | 6 |
| M8 | Hardening and testing | — |
| M9 | Documentation and submission | — |

## Requirements

- Windows
- g++ (MinGW), C++11 or later
- No external libraries — standard library only

## Build and Run

From Command Prompt in the project folder:

```
build.bat
```

Then run:

```
bank.exe
```

(In PowerShell, type `.\build.bat` and `.\bank.exe`.)

**First run:** a default admin is created. Log in with username `admin` and
PIN `1234`, then change the PIN from the admin menu.

Data is saved in the `data/` folder next to where `bank.exe` is run:

| File | Format | Contents |
|---|---|---|
| `customers.txt` | Text (CSV) | `id,name,phone` |
| `accounts.txt` | Text (CSV) | `type,accountNumber,customerId,balance` |
| `users.txt` | Text (CSV) | `role,username,pinHash,customerId` |
| `transactions.dat` | Binary | Fixed-size `Transaction` records |
| `audit.log` | Text, append only | One line per action |

Delete the `data/` folder to start again from an empty bank.

## Project Structure

```
build.bat             build command (lists every .cpp file)
src/
  main.cpp            creates FileStorage, Bank and ConsoleUI
  Account.*           abstract base class for accounts
  SavingsAccount.*    minimum balance Rs. 1000, 4% interest
  CurrentAccount.*    overdraft up to Rs. 10000, no interest
  FixedDepositAccount.* 6.5% interest, 12-month lock-in, 1% early-withdrawal penalty
  Customer.*          customer details and account numbers
  Date.*              date with operator<, operator== and operator<<
  Transaction.*       one fixed-size transaction record
  User.*              abstract base class for logins (PIN hash)
  Admin.*             can see and manage every account
  CustomerUser.*      can use only their own accounts
  Storage.h           abstract storage interface
  FileStorage.*       text, binary and log files
  BankException.*     exception hierarchy (BankException and 3 derived classes)
  Templates.h         function template deleteAll<T>()
  Bank.*              all banking logic (no cin/cout)
  ConsoleUI.*         console menus and input (cin/cout)
  Validation.*        input-checking and text helper functions
```

## Documentation

- [`docs/uml.md`](docs/uml.md) — UML class diagram
- [`docs/concept_map.md`](docs/concept_map.md) — every syllabus concept with its file and line
- [`docs/testing.md`](docs/testing.md) — checkpoint and hardening tests with actual results

## Review Documents

- `Review2_Group09_Banking_Management_System.pptx` — Review 2 presentation
- `OOPS_Course_Project_Review_2_Group_9.docx` — Review 2 report (problem statement,
  literature review, architecture, flow chart, progress and output)

## Team

| Member | Responsible for |
|---|---|
| **Suyash** | Core banking logic — `Bank`, `Account` (abstract base class) |
| **Kedar** | User interface — `ConsoleUI` (menus, login screen, input validation) |
| **Mahesh** | Data classes and file storage — `Customer`, `Date`, `CurrentAccount`, `Storage`, `FileStorage`, `main` |
| **Yash** | Accounts, transactions, login and documentation — `SavingsAccount`, `Transaction`, `User`, `Admin`, `CustomerUser`, build script, README, Review 2 report and presentation |
