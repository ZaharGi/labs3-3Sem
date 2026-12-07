#ifndef QUEUE_H
#define QUEUE_H
#include <iostream>
#include <string>

struct QNode {
    std::string value;
    QNode*      next;
    explicit QNode(const std::string& v) : value(v), next(nullptr) {}
};

class Queue {
private:
    QNode* head_;
    QNode* tail_;

public:
    Queue();
    ~Queue();
    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    Queue(const Queue&)            = delete;
    Queue& operator=(const Queue&) = delete;

    void push(const std::string& v);
    bool pop();
    [[nodiscard]] bool search(const std::string& v) const;
    void print() const;

    void saveTo(std::ostream& out) const;
    void loadFrom(std::istream& in);
};

#endif
