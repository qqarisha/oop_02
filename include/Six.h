#ifndef SIX_H
#define SIX_H

#include <string>
#include <initializer_list>

class Six {
public:
    unsigned char* data;
    size_t size;
    
    Six();
    Six(const size_t& n, unsigned char t = '0');
    Six(const std::initializer_list<unsigned char>& t);
    Six(const std::string& t);
    Six(const Six& other);
    Six(Six&& other) noexcept;
    virtual ~Six() noexcept;

    Six addAssign(const Six& other) const;
    Six subtractAssign(const Six& other) const;
    Six copy() const;

    bool equals(const Six& other) const;
    bool greater(const Six& other) const;
    bool less(const Six& other) const;

    std::string toString() const;
    void print() const;
};

#endif