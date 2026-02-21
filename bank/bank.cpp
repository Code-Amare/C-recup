#include <iostream>
#include <string>
#include <vector>

class Bank {
  private:
    double balance;
    std::string name;
    int pin;
    std::vector<std::string> history;

    bool is_authenticated(int p) const {
        return p == pin;
    }

  public:
    Bank(const std::string &name, double balance, int pin)
        : name(name), balance(balance), pin(pin) {}

    std::string get_attrib(const std::string &input, int p) const {
        if (!is_authenticated(p))
            return "Unauthorized";
        if (input == "name")
            return name;
        if (input == "balance")
            return std::to_string(balance);
        return "Invalid attribute";
    }

    double check_balance(int p) const {
        return is_authenticated(p) ? balance : -1;
    }

    void withdraw(int p, double amount) {
        if (!is_authenticated(p))
            return;
        if (amount > 0 && balance >= amount) {
            balance -= amount;
            history.push_back("Withdraw: " + std::to_string(amount));
        } else {
            std::cout << "Invalid withdrawal\n";
        }
    }

    void deposit(int p, double amount) {
        if (!is_authenticated(p))
            return;
        if (amount > 0) {
            balance += amount;
            history.push_back("Deposit: " + std::to_string(amount));
        } else {
            std::cout << "Invalid deposit\n";
        }
    }

    void add_history(const std::string &record) {
        history.push_back(record);
    }

    std::vector<std::string> get_history() const {
        return history;
    }
};

int main() {
    std::string name;
    int pin;

    std::cout << "Enter your name: ";
    std::cin >> std::ws;
    std::getline(std::cin, name);

    std::cout << "Enter pin: ";
    std::cin >> pin;

    Bank myBank(name, 2000, pin);

    char input;
    while (true) {
        std::cout << "\n=========  Welcome "
                  << myBank.get_attrib("name", pin)
                  << "  =========" << std::endl;

        std::cout << R"(========= choice =========
Withdraw = 'w'
Deposit = 'd'
Check balance = 'b'
History = 'h'
Exit = 'e'
)";

        std::cin >> input;

        switch (input) {
        case 'w': {
            double withdraw_amount;
            std::cout << "Enter withdraw amount: ";
            std::cin >> withdraw_amount;
            myBank.withdraw(pin, withdraw_amount);
            std::cout << "Current balance: " << myBank.check_balance(pin) << std::endl;
            break;
        }
        case 'd': {
            double deposit_amount;
            std::cout << "Enter deposit amount: ";
            std::cin >> deposit_amount;
            myBank.deposit(pin, deposit_amount);
            std::cout << "Current balance: " << myBank.check_balance(pin) << std::endl;
            break;
        }
        case 'b': {
            std::cout << "Current balance: " << myBank.check_balance(pin) << std::endl;
            break;
        }
        case 'h': {
            auto history = myBank.get_history();
            if (history.empty()) {
                std::cout << "No transactions yet." << std::endl;
            } else {
                std::cout << "Transaction history:" << std::endl;
                for (const auto &record : history)
                    std::cout << record << std::endl;
            }
            break;
        }
        case 'e': {
            std::cout << "Exiting. Goodbye!" << std::endl;
            return 0;
        }
        default:
            std::cout << "Invalid choice, try again." << std::endl;
            break;
        }
    }

    return 0;
}
