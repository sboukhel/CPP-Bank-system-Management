<p align="center">
  <img src="assets/cpp-bank-management-banner.png" alt="C++ Bank Management System banner" width="100%" />
</p>

<h1 align="center">C++ Bank Management System</h1>

<p align="center">
  Two standalone C++ console applications for client administration and ATM operations.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-11-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++11" />
  <img src="https://img.shields.io/badge/Applications-2-16A34A?style=for-the-badge" alt="Two applications" />
  <img src="https://img.shields.io/badge/Interface-CLI-222222?style=for-the-badge&logo=gnubash&logoColor=white" alt="Command line interface" />
  <img src="https://img.shields.io/badge/Storage-Text%20Files-15803D?style=for-the-badge" alt="Text file storage" />
</p>

---

## Overview

**C++ Bank Management System** is a learning project built around two independent terminal applications. The project practices core C++ programming through client-record management, user administration, account transactions, authentication flows, and local file persistence.

Both applications use `info.txt` to read and save client account records. The management application also uses `user.txt` for application users and their permission flags.

> **Educational project:** This repository is not production banking software. It does not provide secure credential storage, database-level integrity, audit logging, or production-grade financial controls.

## Applications

### 1. Bank Management Application

Source file: `bank_management_system.cpp`

The management application starts with a username/password login and provides the following main-menu operations:

| Module | Available operations |
|---|---|
| Client records | Show, add, delete, update, and find clients |
| Transactions | Deposit, withdraw, and display total balances |
| User management | Show, add, delete, update, and find application users |
| Permissions | Store five per-user permission flags for user-management actions |
| Persistence | Load and save clients and users using local text files |

#### Main menu

```text
Main Menu
│
├── 1. Show Clients Lists
├── 2. Add New Clients
├── 3. Delete Clients
├── 4. Update Clients Info
├── 5. Find Clients
│
├── 6. Transactions
│   ├── 1. Deposit
│   ├── 2. Withdraw
│   ├── 3. Total Balance
│   └── 4. Main Menu
│
├── 7. User Management
│   ├── 1. Show Users
│   ├── 2. Add User
│   ├── 3. Delete User
│   ├── 4. Update User
│   ├── 5. Find User
│   └── 6. Main Menu
│
└── 8. Logout
```

The user records contain five permission values corresponding to user-list, add, delete, update, and find operations. In the current implementation, permission checks are applied in the user-management flow; do not assume that every client-management operation is protected by those flags.

### 2. ATM Application

Source file: `ATM_system.cpp`

The ATM application is a separate program with its own login flow. A client signs in using an account number and PIN, then accesses:

| ATM option | Description |
|---|---|
| Quick withdrawal | Select a preset withdrawal amount: 20, 50, 100, 200, 400, 600, or 1000 |
| Normal withdrawal | Enter a withdrawal amount |
| Deposit | Enter a deposit amount |
| Check balance | Display the signed-in account balance |
| Logout | Return to the login flow |

The ATM application saves account-balance changes to `info.txt`.

**Important implementation note:** The current ATM deposit validation also compares the deposit amount with the account's existing balance. As a result, deposits equal to or greater than the current balance are rejected. This is a known logic issue in the current source, not an intended banking rule.

## Data Storage

The applications use delimiter-separated text files. The separator is `#//#`.

### Client records — `info.txt`

Each client record contains five fields:

```text
AccountNumber#//#Name#//#Pincode#//#Phone#//#Balance
```

The management and ATM applications both use this five-field client-record layout.

### Application users — `user.txt`

Each application-user record contains a username, password, and five permission values:

```text
Username#//#Password#//#ShowClients#//#AddClients#//#DeleteClients#//#UpdateClients#//#FindClients
```

Permission values:

- `1` — permission enabled
- `0` — permission disabled

### Credential and data warning

The current implementation stores PINs and application passwords in plain text. The user-list screen also displays password values. The repository currently includes `info.txt` and `user.txt`; keep real account details, PINs, passwords, and personal data out of public repositories. Use synthetic test records only.

## Build and Run

You need a C++ compiler with C++11 support, such as GCC or Clang. The applications are separate executables because each source file defines its own `main()` function. **Compile one source file at a time.**

### Build the management application

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic bank_management_system.cpp -o bank-management
```

Run it from the repository root:

```bash
./bank-management
```

### Build the ATM application

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic ATM_system.cpp -o atm
```

Run it from the repository root:

```bash
./atm
```

Both programs use relative paths for `info.txt` and `user.txt`. Start the executable while your current working directory is the repository root so the files can be found.

The screens are cleared using `system("tput clear")`, so a compatible terminal and the `tput` utility are expected.

## Project Structure

```text
CPP-Bank-system-Management/
│
├── assets/
│   └── banner.webp
│
├── ATM_system.cpp
├── bank_management_system.cpp
├── info.txt
├── user.txt
└── README.md
```

## Concepts Practiced

- C++ structures (`struct`) and enumerations (`enum`)
- Functions, references, and control flow
- Standard Library containers and strings (`vector`, `string`)
- File input/output (`ifstream`, `ofstream`)
- Parsing delimiter-separated records
- Numeric conversion and input validation
- Exception handling with `try` and `catch`
- Searching, inserting, updating, and deleting records
- Menu-driven application design

## Known Limitations and Possible Improvements

The current code is an educational implementation. Areas that need attention before any broader use include:

- Replace plain-text PINs and passwords with an appropriate password-hashing design.
- Avoid displaying credentials in user-list and account-detail screens.
- Review permission enforcement across all client and user operations.
- Correct the ATM deposit validation so it does not depend on the current balance.
- Improve validation of numeric inputs and credential lengths.
- Add transaction history and an audit log.
- Add automated tests for account operations and edge cases.
- Consider a database such as SQLite instead of flat text files.
- Split the source into smaller modules and header files.
- Improve file-error handling and protect against malformed records.

## Author

**sboukhel**

- GitHub: [@sboukhel](https://github.com/sboukhel)
- Repository: [CPP-Bank-system-Management](https://github.com/sboukhel/CPP-Bank-system-Management)

---

<p align="center">
  Built with C++ — Build • Learn • Improve
</p>
