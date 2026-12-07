#include "array.h"
#include <utility>
#include <fstream>

MyArray::MyArray() : data_(new std::string[1]), count_(0), cap_(1) {}
MyArray::~MyArray() { delete[] data_; }

MyArray::MyArray(MyArray&& other) noexcept
    : data_(other.data_), count_(other.count_), cap_(other.cap_) {
    other.data_  = nullptr;
    other.count_ = 0;
    other.cap_   = 0;
}

MyArray& MyArray::operator=(MyArray&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_  = other.data_;
        count_ = other.count_;
        cap_   = other.cap_;
        other.data_  = nullptr;
        other.count_ = 0;
        other.cap_   = 0;
    }
    return *this;
}

void MyArray::resize(std::size_t newCap) {
    auto* temp = new std::string[newCap];
    for (std::size_t i = 0; i < count_; ++i) temp[i] = data_[i];
    delete[] data_;
    data_ = temp;
    cap_  = newCap;
}

void MyArray::pushBack(const std::string& v) {
    if (count_ == cap_) resize(cap_ * 2);
    data_[count_++] = v;
}

bool MyArray::pushAt(std::size_t idx, const std::string& v) {
    if (idx > count_) return false;
    if (count_ == cap_) resize(cap_ * 2);
    for (std::size_t i = count_; i > idx; --i) data_[i] = data_[i - 1];
    data_[idx] = v;
    ++count_;
    return true;
}

bool MyArray::del(std::size_t idx) {
    if (idx >= count_) return false;
    for (std::size_t i = idx; i + 1 < count_; ++i) data_[i] = data_[i + 1];
    --count_;
    return true;
}

bool MyArray::get(std::size_t idx) const {
    if (idx >= count_) return false;
    std::cout << data_[idx] << "\n";
    return true;
}

bool MyArray::set(std::size_t idx, const std::string& v) {
    if (idx >= count_) return false;
    data_[idx] = v;
    return true;
}

std::size_t MyArray::size() const { return count_; }

void MyArray::print() const {
    if (count_ == 0) {
        std::cout << "(empty)\n";
        return;
    }
    for (std::size_t i = 0; i < count_; ++i)
        std::cout << i << ": " << data_[i] << "\n";
}

void MyArray::saveTo(std::ostream& out) const {
    for (std::size_t i = 0; i < count_; ++i) out << data_[i] << "\n";
}

void MyArray::loadFrom(std::istream& in) {
    count_ = 0;
    std::string s;
    while (std::getline(in, s)) {
        if (!s.empty()) pushBack(s);
    }
}

void MyArray::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) return;
    out.write(reinterpret_cast<const char*>(&count_), sizeof(count_));
    for (std::size_t i = 0; i < count_; ++i) {
        std::size_t len = data_[i].size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(data_[i].c_str(), len);
    }
}

void MyArray::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return;
    count_ = 0;
    std::size_t n;
    in.read(reinterpret_cast<char*>(&n), sizeof(n));
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string s(len, '\0');
        in.read(&s[0], len);
        pushBack(s);
    }
}
