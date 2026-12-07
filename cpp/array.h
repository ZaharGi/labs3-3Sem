#ifndef ARRAY_H
#define ARRAY_H

#include <cstddef>
#include <iostream>
#include <string>

class MyArray {
private:
    std::string* data_;
    std::size_t  count_;
    std::size_t  cap_;

    void resize(std::size_t newCap);

public:
    MyArray();
    ~MyArray();
    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    MyArray(const MyArray&)            = delete;
    MyArray& operator=(const MyArray&) = delete;
    MyArray(MyArray&& other) noexcept;
    MyArray& operator=(MyArray&& other) noexcept;

    void pushBack(const std::string& v);
    bool pushAt(std::size_t idx, const std::string& v);
    bool del(std::size_t idx);
    bool get(std::size_t idx) const;
    bool set(std::size_t idx, const std::string& v);
    [[nodiscard]] std::size_t size() const;
    void print() const;

    void saveTo(std::ostream& out) const;
    void loadFrom(std::istream& in);
};

#endif
