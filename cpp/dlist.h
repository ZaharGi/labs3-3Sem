#ifndef DLIST_H
#define DLIST_H
#include <iostream>
#include <string>

struct LNode {
    std::string value;
    LNode*      prev;
    LNode*      next;
    explicit LNode(const std::string& v) : value(v), prev(nullptr), next(nullptr) {}
};

class DoublyList {
private:
    LNode* head_;
    LNode* tail_;

public:
    DoublyList();
    ~DoublyList();
    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    DoublyList(const DoublyList&)            = delete;
    DoublyList& operator=(const DoublyList&) = delete;

    void pushHead(const std::string& v);
    void pushTail(const std::string& v);
    bool pushAfter(const std::string& target, const std::string& v);
    bool pushBefore(const std::string& target, const std::string& v);

    bool delHead();
    bool delTail();
    bool delAfter(const std::string& target);
    bool delBefore(const std::string& target);
    bool delValue(const std::string& v);

    [[nodiscard]] bool search(const std::string& v) const;

    void printForward() const;
    void printReverse() const;

    void saveTo(std::ostream& out) const;
    void loadFrom(std::istream& in);
};

#endif
