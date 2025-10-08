#include <iostream>
#include "include/Six.h"

int main() {
    try {
        std::cout << "=== Six Number Calculator ===" << std::endl;
        std::cout << "Enter two base-6 numbers (digits 0-5 only):" << std::endl;
        
        std::string input1;
        std::cout << "First number: ";
        std::cin >> input1;
        
        std::string input2;
        std::cout << "Second number: ";
        std::cin >> input2;
        
        Six num1(input1);
        Six num2(input2);
        
        std::cout << "\n=== Results ===" << std::endl;
        std::cout << "Number 1: ";
        num1.print();
        
        std::cout << "Number 2: ";
        num2.print();
        
        Six sum = num1.addAssign(num2);
        std::cout << "Sum: ";
        sum.print();
        
        try {
            Six diff = num1.subtractAssign(num2);
            std::cout << "Difference: ";
            diff.print();
        } catch (const std::invalid_argument& e) {
            std::cout << "Difference: Cannot subtract (second number is larger)" << std::endl;
        }
        
        std::cout << "\n=== Comparison ===" << std::endl;
        if (num1.greater(num2)) {
            std::cout << "Number 1 is greater than Number 2" << std::endl;
        } else if (num1.less(num2)) {
            std::cout << "Number 1 is less than Number 2" << std::endl;
        } else {
            std::cout << "Numbers are equal" << std::endl;
        }
        
    } catch (const std::invalid_argument& e) {
        std::cerr << "Error: Invalid input - " << e.what() << std::endl;
        std::cerr << "Please use only digits 0-5 for base-6 numbers" << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}