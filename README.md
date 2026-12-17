![Bank Management System](assets/banner.png)

<h1 align="center">C++ Bank Management System</h1>

<p align="center">
  A menu-driven C++ console application for managing client records, user accounts, permissions, and banking transactions.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-11-blue?style=for-the-badge&logo=cplusplus" />
  <img src="https://img.shields.io/badge/Interface-CLI-222222?style=for-the-badge&logo=gnubash" />
  <img src="https://img.shields.io/badge/Storage-File%20Handling-2E8B57?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Status-Learning%20Project-informational?style=for-the-badge" />
</p>

---

## Overview

**Bank Management System** is a C++11 application that simulates a small banking workflow through an interactive terminal interface.

The project combines client record management, deposit and withdrawal operations, file-based persistence, login handling, and a user-permission system.

It was developed as a practical exercise in procedural programming, data structures, input validation, and file handling.

> **Disclaimer:** This is an educational project, not production banking software. It does not implement production-grade authentication, encryption, or financial security.

## Features

| Module | Functionality |
|---|---|
| Client Management | List, add, delete, update, and search client records. |
| Transactions | Deposit and withdraw money from client accounts. |
| Balance Overview | Display the balances of all stored clients. |
| User Authentication | Login using a username and password. |
| User Management | Add, delete, update, list, and search application users. |
| Permissions | Configure individual user permissions. |
| Input Validation | Validate account information and numeric inputs. |
| File Persistence | Load and save client and user records locally. |

## Application Architecture

### Main Menu

The application provides an interactive menu after successful login.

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

### User Permissions

The application implements a basic permission system.

Each user can have individual permissions for:

- Showing client lists.
- Adding new clients.
- Deleting clients.
- Updating client information.
- Finding clients.

The application also supports granting all available permissions.

## Data Storage

The application uses local text files to persist information between executions.

### Client Database — `info.txt`

Each client record contains five fields separated by `#//#`.

```text
AccountNumber#//#Name#//#Pincode#//#Phone#//#Balance
```

Example:

```text
1234567890123456#//#John Smith#//#1234#//#0612345678#//#2500
```

### User Database — `user.txt`

Each user record contains a username, password, and five permission values.

```text
Username#//#Password#//#ShowClients#//#AddClients#//#DeleteClients#//#UpdateClients#//#FindClients
```

Permission values:

- `1` — Permission granted.
- `0` — Permission denied.

**Security Note:** These files currently store credentials and sensitive client information in plain text. Never use real passwords, PINs, personal information, or financial records with this educational implementation.

## Requirements

- GCC or Clang compiler.
- C++11 support.
- Linux or a compatible terminal environment.
- `tput` utility for terminal screen clearing.

## Installation & Execution

**1. Clone the repository**

```bash
git clone https://github.com/sboukhel/CPP-Bank-system-Management.git
```

**2. Navigate to the project directory**

```bash
cd CPP-Bank-system-Management
```

**3. Compile the source code**

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic bank_management_system.cpp -o bank-system
```

**4. Run the application**

```bash
./bank-system
```

The application reads and writes `info.txt` and `user.txt` from the current working directory. Run the executable from the project directory.

## Project Structure

```text
CPP-Bank-system-Management/
│
├── assets/
│   └── banner.png
│
├── bank_management_system.cpp
├── info.txt
├── user.txt
└── README.md
```

## Technical Concepts

This project demonstrates practical use of several C++ programming concepts:

**Core Programming**
- Structures (`struct`) and enumerations (`enum`).
- Functions and function parameters.
- References and data manipulation.
- Conditional statements and loops.

**Standard Template Library**
- `vector`
- `string`

**File Handling**
- `ifstream` and `ofstream`.
- Reading and writing structured records.
- Parsing delimited text files.

**Error Handling**
- `try` and `catch`.
- Numeric conversion and validation.
- Handling invalid user input.

**Data Management**
- Searching records.
- Adding and deleting elements.
- Updating existing records.
- Managing permissions.
- Persistent data storage.

## Current Limitations

The project has several limitations that could be addressed in future versions:

- Passwords and PINs are stored in plain text.
- No database integration.
- No transaction history or audit log.
- No concurrent access support.
- No production-grade authentication or authorization.
- File storage does not provide database-level integrity.

## Future Improvements

Potential improvements include:

- Implement secure password hashing.
- Introduce database integration using SQLite or MySQL.
- Add transaction history and timestamps.
- Separate the project into header and source files.
- Implement automated unit tests.
- Improve error handling and data integrity.
- Introduce a more modular architecture.

## Author

**sboukhel**

- GitHub: [@sboukhel](https://github.com/sboukhel)
- Repository: [CPP-Bank-system-Management](https://github.com/sboukhel/CPP-Bank-system-Management)

---

<p align="center">
  Built with C++ as part of a continuous journey in software development.
</p>