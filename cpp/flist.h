#ifndef FLIST_H
#define FLIST_H
#include <iostream>
#include <string>

struct FNode {
    std::string value;
    FNode*      next;
    explicit FNode(const std::string& v) : value(v), next(nullptr) {}
};

class ForwardList {
private:
    FNode* head_;
    void   printReverseRec(const FNode* n) const;

public:
    ForwardList();
    ~ForwardList();
    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    ForwardList(const ForwardList&)            = delete;
    ForwardList& operator=(const ForwardList&) = delete;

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

    void print() const;
    void printReverse() const;

    void saveTo(std::ostream& out) const;
    void loadFrom(std::istream& in);
};

#endif
