#include "Six.h"
#include <stdexcept>
#include <algorithm>
#include <iostream>

bool isValidDigit(unsigned char c) {
    return c >= '0' && c <= '5';
}

int charToValue(unsigned char c) {
    if (!isValidDigit(c)) {
        throw std::invalid_argument("Invalid digit for base 6");
    }
    return c - '0';
}

unsigned char valueToChar(int val) {
    if (val < 0 || val > 5) {
        throw std::invalid_argument("Value out of range for base 6");
    }
    return '0' + val;
}

void cleanupSix(unsigned char*& data, size_t& size) {
    if (data != nullptr) {
        delete[] data;
        data = nullptr;
    }
    size = 0;
}

void resizeDataSix(unsigned char*& data, size_t& size, size_t new_size) {
    if (new_size == 0) {
        throw std::invalid_argument("Size cannot be zero");
    }
    
    unsigned char* new_data = new unsigned char[new_size];
    
    for (size_t i = 0; i < new_size; ++i) {
        new_data[i] = '0';
    }
    
    if (data != nullptr) {
        size_t min_size = std::min(size, new_size);
        for (size_t i = 0; i < min_size; ++i) {
            new_data[new_size - 1 - i] = data[size - 1 - i];
        }
        cleanupSix(data, size);
    }
    
    data = new_data;
    size = new_size;
}

Six::Six() : data(nullptr), size(0) {
    resizeDataSix(data, size, 1);
}

Six::Six(const size_t& n, unsigned char t) : data(nullptr), size(0) {
    if (!isValidDigit(t)) {
        throw std::invalid_argument("Invalid digit for base 6");
    }
    resizeDataSix(data, size, n);
    for (size_t i = 0; i < size; ++i) {
        data[i] = t;
    }
}

Six::Six(const std::initializer_list<unsigned char>& t) : data(nullptr), size(0) {
    if (t.size() == 0) {
        throw std::invalid_argument("Initializer list cannot be empty");
    }
    
    for (unsigned char c : t) {
        if (!isValidDigit(c)) {
            throw std::invalid_argument("Invalid digit in initializer list");
        }
    }
    
    resizeDataSix(data, size, t.size());
    size_t i = 0;
    for (unsigned char c : t) {
        data[i++] = c;
    }
}

Six::Six(const std::string& t) : data(nullptr), size(0) {
    if (t.empty()) {
        throw std::invalid_argument("String cannot be empty");
    }
    
    for (char c : t) {
        if (!isValidDigit(static_cast<unsigned char>(c))) {
            throw std::invalid_argument("Invalid digit in string");
        }
    }
    
    resizeDataSix(data, size, t.length());
    for (size_t i = 0; i < size; ++i) {
        data[i] = t[i];
    }
}

Six::Six(const Six& other) : data(nullptr), size(0) {
    if (other.data != nullptr) {
        resizeDataSix(data, size, other.size);
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }
}

Six::Six(Six&& other) noexcept : data(other.data), size(other.size) {
    other.data = nullptr;
    other.size = 0;
}

Six::~Six() noexcept {
    cleanupSix(data, size);
}

Six Six::addAssign(const Six& other) const {
    size_t max_size = std::max(size, other.size);
    Six result(max_size, '0');
    
    int carry = 0;
    for (int i = max_size - 1; i >= 0; --i) {
        int idx1 = i - (max_size - size);
        int idx2 = i - (max_size - other.size);
        
        int val1 = (idx1 >= 0) ? charToValue(data[idx1]) : 0;
        int val2 = (idx2 >= 0) ? charToValue(other.data[idx2]) : 0;
        
        int sum = val1 + val2 + carry;
        carry = sum / 6;
        result.data[i] = valueToChar(sum % 6);
    }
    
    if (carry > 0) {
        Six new_result(max_size + 1, '0');
        new_result.data[0] = valueToChar(carry);
        for (size_t i = 0; i < max_size; ++i) {
            new_result.data[i + 1] = result.data[i];
        }
        return new_result;
    }
    
    return result;
}

Six Six::subtractAssign(const Six& other) const {
    if (this->less(other)) {
        throw std::invalid_argument("Cannot subtract larger number");
    }
    
    if (this->equals(other)) {
        return Six();
    }
    
    size_t max_size = std::max(size, other.size);
    Six result(max_size, '0');
    
    int borrow = 0;
    for (int i = max_size - 1; i >= 0; --i) {
        int idx1 = i - (max_size - size);
        int idx2 = i - (max_size - other.size);
        
        int val1 = (idx1 >= 0) ? charToValue(data[idx1]) : 0;
        int val2 = (idx2 >= 0) ? charToValue(other.data[idx2]) : 0;
        
        int diff = val1 - val2 - borrow;
        if (diff < 0) {
            diff += 6;
            borrow = 1;
        } else {
            borrow = 0;
        }
        
        result.data[i] = valueToChar(diff);
    }
    
    size_t start_pos = 0;
    while (start_pos < result.size - 1 && result.data[start_pos] == '0') {
        start_pos++;
    }
    
    if (start_pos > 0) {
        Six trimmed(result.size - start_pos, '0');
        for (size_t i = 0; i < trimmed.size; ++i) {
            trimmed.data[i] = result.data[start_pos + i];
        }
        return trimmed;
    }
    
    return result;
}

Six Six::copy() const {
    return Six(*this);
}

bool Six::equals(const Six& other) const {
    if (size != other.size) return false;
    
    for (size_t i = 0; i < size; ++i) {
        if (data[i] != other.data[i]) {
            return false;
        }
    }
    return true;
}

bool Six::greater(const Six& other) const {
    if (size != other.size) {
        return size > other.size;
    }
    
    for (size_t i = 0; i < size; ++i) {
        if (data[i] != other.data[i]) {
            return charToValue(data[i]) > charToValue(other.data[i]);
        }
    }
    return false;
}

bool Six::less(const Six& other) const {
    if (size != other.size) {
        return size < other.size;
    }
    
    for (size_t i = 0; i < size; ++i) {
        if (data[i] != other.data[i]) {
            return charToValue(data[i]) < charToValue(other.data[i]);
        }
    }
    return false;
}

std::string Six::toString() const {
    return std::string(reinterpret_cast<const char*>(data), size);
}

void Six::print() const {
    for (size_t i = 0; i < size; ++i) {
        std::cout << data[i];
    }
    std::cout << std::endl;
}