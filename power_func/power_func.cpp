#include <iostream>

int power_func(int num) {
    if (num <= 1) {
        return 1;
    }
    int result = num * power_func(num - 1);
    return result;
}

int main() {

    int num;
    std::cout << "Power function calculator: ";
    std::cin >> num;
    std::cout << std::endl;
    int result = power_func(num);
    std::cout << "The result of " << num << "! is: " << result << std::endl;
    return 0;
}