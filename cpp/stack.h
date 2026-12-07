#ifndef STACK_H
#define STACK_H
#include <iostream>
#include <string>

struct SNode {
    std::string value;
    SNode*      next;
    explicit SNode(const std::string& v) : value(v), next(nullptr) {}
};

class Stack {
private:
    SNode* head_;

public:
    Stack();
    ~Stack();
    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    Stack(const Stack&)            = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const std::string& v);
    bool pop();
    bool peek() const;
    [[nodiscard]] bool search(const std::string& v) const;
    void print() const;

    void saveTo(std::ostream& out) const;
    void loadFrom(std::istream& in);
};

#endif
