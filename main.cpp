/*
 * Simple Bank Account & Transaction Manager (C++14 OOP)
 * Educational console simulator demonstrating classes, encapsulation,
 * vectors, input validation, and file export for mini-statements.
 */

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct Transaction {
    std::string type;
    double amount;
    double balance_after;
    std::string note;
};

class BankAccount {
private:
    int account_no_;
    std::string holder_name_;
    std::string account_type_;
    double balance_;
    std::vector<Transaction> history_;

    void record(const std::string &type, double amount, const std::string &note) {
        Transaction tx;
        tx.type = type;
        tx.amount = amount;
        tx.balance_after = balance_;
        tx.note = note;
        history_.push_back(tx);
    }

public:
    BankAccount(int account_no, const std::string &holder_name,
                const std::string &account_type, double initial_deposit)
        : account_no_(account_no),
          holder_name_(holder_name),
          account_type_(account_type),
          balance_(initial_deposit) {
        record("OPEN", initial_deposit, "Initial deposit");
    }

    int getAccountNo() const { return account_no_; }
    const std::string &getHolderName() const { return holder_name_; }
    const std::string &getAccountType() const { return account_type_; }
    double getBalance() const { return balance_; }
    const std::vector<Transaction> &getHistory() const { return history_; }

    bool deposit(double amount, const std::string &note = "Cash deposit") {
        if (!std::isfinite(amount) || amount <= 0.0) {
            return false;
        }
        balance_ += amount;
        record("DEPOSIT", amount, note);
        return true;
    }

    bool withdraw(double amount, const std::string &note = "Cash withdrawal") {
        if (!std::isfinite(amount) || amount <= 0.0 || amount > balance_) {
            return false;
        }
        balance_ -= amount;
        record("WITHDRAW", amount, note);
        return true;
    }

    void printDetails(std::ostream &os) const {
        os << "Account No : " << account_no_ << "\n"
           << "Holder     : " << holder_name_ << "\n"
           << "Type       : " << account_type_ << "\n"
           << std::fixed << std::setprecision(2)
           << "Balance    : Rs. " << balance_ << "\n";
    }

    void printStatement(std::ostream &os) const {
        os << "\n================================================================\n";
        os << "  MINI-STATEMENT - Account #" << account_no_ << " (" << holder_name_ << ")\n";
        os << "================================================================\n";
        os << std::left << std::setw(12) << "Type"
           << std::right << std::setw(12) << "Amount"
           << std::setw(14) << "Balance"
           << "  " << std::left << "Note\n";
        os << "----------------------------------------------------------------\n";
        os << std::fixed << std::setprecision(2);
        for (std::size_t i = 0; i < history_.size(); ++i) {
            const Transaction &tx = history_[i];
            os << std::left << std::setw(12) << tx.type
               << std::right << std::setw(12) << tx.amount
               << std::setw(14) << tx.balance_after
               << "  " << std::left << tx.note << "\n";
        }
        os << "================================================================\n";
    }

    bool exportStatement() const {
        std::ostringstream filename;
        filename << "account_" << account_no_ << "_statement.txt";
        std::ofstream out(filename.str().c_str());
        if (!out.is_open()) {
            return false;
        }
        printDetails(out);
        printStatement(out);
        return true;
    }
};

class BankSystem {
private:
    std::vector<BankAccount> accounts_;
    int next_account_no_;

    BankAccount *findAccount(int account_no) {
        for (std::size_t i = 0; i < accounts_.size(); ++i) {
            if (accounts_[i].getAccountNo() == account_no) {
                return &accounts_[i];
            }
        }
        return nullptr;
    }

    const BankAccount *findAccount(int account_no) const {
        for (std::size_t i = 0; i < accounts_.size(); ++i) {
            if (accounts_[i].getAccountNo() == account_no) {
                return &accounts_[i];
            }
        }
        return nullptr;
    }

public:
    BankSystem() : next_account_no_(1001) {}

    int createAccount(const std::string &name, const std::string &type, double initial_deposit) {
        int acc_no = next_account_no_++;
        accounts_.push_back(BankAccount(acc_no, name, type, initial_deposit));
        return acc_no;
    }

    void loadDemoAccounts() {
        int a1 = createAccount("Aarav Sharma", "Savings", 5000.00);
        int a2 = createAccount("Diya Patel", "Savings", 8500.00);
        BankAccount *acc1 = findAccount(a1);
        BankAccount *acc2 = findAccount(a2);
        if (acc1 && acc2) {
            acc1->deposit(1200.00, "Scholarship credit");
            acc1->withdraw(450.00, "Book purchase");
            acc2->deposit(2000.00, "Project prize");
        }
        std::cout << "Loaded demo accounts: #" << a1 << " and #" << a2 << ".\n";
    }

    bool deposit(int acc_no, double amount) {
        BankAccount *acc = findAccount(acc_no);
        if (!acc) return false;
        return acc->deposit(amount);
    }

    bool withdraw(int acc_no, double amount) {
        BankAccount *acc = findAccount(acc_no);
        if (!acc) return false;
        return acc->withdraw(amount);
    }

    bool transfer(int from_no, int to_no, double amount) {
        if (from_no == to_no || !std::isfinite(amount) || amount <= 0.0) {
            return false;
        }
        BankAccount *from = findAccount(from_no);
        BankAccount *to = findAccount(to_no);
        if (!from || !to) {
            return false;
        }
        std::ostringstream out_note, in_note;
        out_note << "Transfer to #" << to_no;
        in_note << "Transfer from #" << from_no;
        if (!from->withdraw(amount, out_note.str())) {
            return false;
        }
        to->deposit(amount, in_note.str());
        return true;
    }

    void listAccounts() const {
        if (accounts_.empty()) {
            std::cout << "\nNo accounts created yet.\n";
            return;
        }
        std::cout << "\n------------------------------------------------------------\n";
        std::cout << std::left << std::setw(10) << "Acc No"
                  << std::setw(24) << "Holder Name"
                  << std::setw(12) << "Type"
                  << std::right << std::setw(14) << "Balance (Rs.)" << "\n";
        std::cout << "------------------------------------------------------------\n";
        std::cout << std::fixed << std::setprecision(2);
        for (std::size_t i = 0; i < accounts_.size(); ++i) {
            const BankAccount &acc = accounts_[i];
            std::cout << std::left << std::setw(10) << acc.getAccountNo()
                      << std::setw(24) << acc.getHolderName().substr(0, 23)
                      << std::setw(12) << acc.getAccountType()
                      << std::right << std::setw(14) << acc.getBalance() << "\n";
        }
        std::cout << "------------------------------------------------------------\n";
    }

    void showAccountDetails(int acc_no) const {
        const BankAccount *acc = findAccount(acc_no);
        if (!acc) {
            std::cout << "Account #" << acc_no << " not found.\n";
            return;
        }
        std::cout << "\n";
        acc->printDetails(std::cout);
    }

    void showStatement(int acc_no) const {
        const BankAccount *acc = findAccount(acc_no);
        if (!acc) {
            std::cout << "Account #" << acc_no << " not found.\n";
            return;
        }
        acc->printStatement(std::cout);
    }

    void exportStatement(int acc_no) const {
        const BankAccount *acc = findAccount(acc_no);
        if (!acc) {
            std::cout << "Account #" << acc_no << " not found.\n";
            return;
        }
        if (acc->exportStatement()) {
            std::cout << "Saved statement to account_" << acc_no << "_statement.txt\n";
        } else {
            std::cout << "Could not write statement file.\n";
        }
    }
};

static bool readLine(const std::string &prompt, std::string &out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) {
        return false;
    }
    return true;
}

static bool readInt(const std::string &prompt, int &out) {
    std::string line;
    if (!readLine(prompt, line)) {
        return false;
    }
    std::istringstream iss(line);
    int value = 0;
    char extra = '\0';
    if (!(iss >> value) || (iss >> extra)) {
        return false;
    }
    out = value;
    return true;
}

static bool readDouble(const std::string &prompt, double &out) {
    std::string line;
    if (!readLine(prompt, line)) {
        return false;
    }
    std::istringstream iss(line);
    double value = 0.0;
    char extra = '\0';
    if (!(iss >> value) || (iss >> extra) || !std::isfinite(value)) {
        return false;
    }
    out = value;
    return true;
}

int main() {
    BankSystem bank;

    for (;;) {
        std::cout << "\n=== Bank Account System (C++ OOP) ===\n"
                  << "1. Create new account\n"
                  << "2. Deposit money\n"
                  << "3. Withdraw money\n"
                  << "4. Transfer between accounts\n"
                  << "5. View account details\n"
                  << "6. View mini-statement\n"
                  << "7. Export mini-statement to file\n"
                  << "8. List all accounts\n"
                  << "9. Load demo accounts\n"
                  << "0. Exit\n";

        int choice = -1;
        if (!readInt("\nEnter choice: ", choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 1) {
            std::string name, type;
            double initial = 0.0;
            if (!readLine("Account Holder Name: ", name) || name.empty()) {
                std::cout << "Name cannot be empty.\n";
                continue;
            }
            if (!readLine("Account Type (Savings/Current): ", type) || type.empty()) {
                type = "Savings";
            }
            if (!readDouble("Initial Deposit (Rs.): ", initial) || initial < 0.0) {
                std::cout << "Initial deposit must be 0 or higher.\n";
                continue;
            }
            int acc_no = bank.createAccount(name, type, initial);
            std::cout << "Account created successfully! Your Account No is #" << acc_no << "\n";
        } else if (choice == 2) {
            int acc_no = 0;
            double amount = 0.0;
            if (!readInt("Account No: ", acc_no) || !readDouble("Deposit Amount: ", amount)) {
                std::cout << "Invalid input.\n";
                continue;
            }
            if (bank.deposit(acc_no, amount)) {
                std::cout << "Deposit successful.\n";
            } else {
                std::cout << "Deposit failed (check account number and amount > 0).\n";
            }
        } else if (choice == 3) {
            int acc_no = 0;
            double amount = 0.0;
            if (!readInt("Account No: ", acc_no) || !readDouble("Withdraw Amount: ", amount)) {
                std::cout << "Invalid input.\n";
                continue;
            }
            if (bank.withdraw(acc_no, amount)) {
                std::cout << "Withdrawal successful.\n";
            } else {
                std::cout << "Withdrawal failed (check account number, amount, and balance).\n";
            }
        } else if (choice == 4) {
            int from_no = 0, to_no = 0;
            double amount = 0.0;
            if (!readInt("From Account No: ", from_no) ||
                !readInt("To Account No: ", to_no) ||
                !readDouble("Transfer Amount: ", amount)) {
                std::cout << "Invalid input.\n";
                continue;
            }
            if (bank.transfer(from_no, to_no, amount)) {
                std::cout << "Transfer completed successfully.\n";
            } else {
                std::cout << "Transfer failed (check accounts, balance, and amount > 0).\n";
            }
        } else if (choice == 5) {
            int acc_no = 0;
            if (readInt("Account No: ", acc_no)) {
                bank.showAccountDetails(acc_no);
            } else {
                std::cout << "Invalid account number.\n";
            }
        } else if (choice == 6) {
            int acc_no = 0;
            if (readInt("Account No: ", acc_no)) {
                bank.showStatement(acc_no);
            } else {
                std::cout << "Invalid account number.\n";
            }
        } else if (choice == 7) {
            int acc_no = 0;
            if (readInt("Account No: ", acc_no)) {
                bank.exportStatement(acc_no);
            } else {
                std::cout << "Invalid account number.\n";
            }
        } else if (choice == 8) {
            bank.listAccounts();
        } else if (choice == 9) {
            bank.loadDemoAccounts();
        } else if (choice == 0) {
            std::cout << "Goodbye!\n";
            return 0;
        } else {
            std::cout << "Please select an option from 0 to 9.\n";
        }
    }

    return 0;
}
