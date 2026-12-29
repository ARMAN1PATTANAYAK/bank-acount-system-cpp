# Bank Account System (C++14 OOP)

An educational, menu-driven **C++14** console application demonstrating core Object-Oriented Programming concepts through a simple banking simulator (accounts, deposits, withdrawals, transfers, and mini-statements).

> Note: This is a classroom/learning simulator and stores data in memory for the current session (with optional `.txt` statement export).

## Features

- Create Savings or Current accounts with auto-generated account numbers (`1001`, `1002`, ...)
- Deposit and withdraw funds with balance validation
- Transfer money safely between two accounts
- View account details and full transaction mini-statement
- Export an account's mini-statement to `account_<id>_statement.txt`
- List all accounts in a clean summary table
- Built-in demo account loader (option `9`)

## How to Compile and Run

Works with any C++14 compiler (`g++`, `clang++`, MSVC).

```bash
g++ -std=c++14 -Wall -Wextra -o bank main.cpp
./bank
```

On Windows PowerShell:

```powershell
g++ -std=c++14 -Wall -Wextra -o bank.exe main.cpp
.\bank.exe
```

## Project Structure

```text
bank-account-system-cpp/
├── main.cpp     # Transaction struct, BankAccount & BankSystem classes, CLI
├── .gitignore
├── LICENSE
└── README.md
```

## What I Learned

- Encapsulation with private member variables and `const` getter methods
- Managing object collections with `std::vector`
- Validating user input safely with `std::getline` and `std::istringstream`
- Formatting tabular output with `<iomanip>` and exporting text files with `std::ofstream`

## License

MIT License — see [LICENSE](LICENSE).
