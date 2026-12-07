#include "flist.h"
#include <fstream>

ForwardList::ForwardList() : head_(nullptr) {}
ForwardList::~ForwardList() {
    while (head_) {
        FNode* t = head_;
        head_    = head_->next;
        delete t;
    }
}

void ForwardList::pushHead(const std::string& v) {
    auto* n = new FNode(v);
    n->next = head_;
    head_   = n;
}

void ForwardList::pushTail(const std::string& v) {
    auto* n = new FNode(v);
    if (!head_) {
        head_ = n;
        return;
    }
    FNode* c = head_;
    while (c->next) c = c->next;
    c->next = n;
}

bool ForwardList::pushAfter(const std::string& target, const std::string& v) {
    FNode* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c) return false;
    auto* n  = new FNode(v);
    n->next  = c->next;
    c->next  = n;
    return true;
}

bool ForwardList::pushBefore(const std::string& target, const std::string& v) {
    if (!head_) return false;
    if (head_->value == target) {
        pushHead(v);
        return true;
    }
    FNode* c = head_;
    while (c->next && c->next->value != target) c = c->next;
    if (!c->next) return false;
    auto* n = new FNode(v);
    n->next = c->next;
    c->next = n;
    return true;
}

bool ForwardList::delHead() {
    if (!head_) return false;
    FNode* t = head_;
    head_    = head_->next;
    delete t;
    return true;
}

bool ForwardList::delTail() {
    if (!head_) return false;
    if (!head_->next) {
        delete head_;
        head_ = nullptr;
        return true;
    }
    FNode* c = head_;
    while (c->next->next) c = c->next;
    delete c->next;
    c->next = nullptr;
    return true;
}

bool ForwardList::delAfter(const std::string& target) {
    FNode* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c || !c->next) return false;
    FNode* t = c->next;
    c->next  = t->next;
    delete t;
    return true;
}

bool ForwardList::delBefore(const std::string& target) {
    if (!head_ || !head_->next) return false;
    if (head_->next->value == target) return delHead();
    FNode* c = head_;
    while (c->next && c->next->next && c->next->next->value != target)
        c = c->next;
    if (!c->next || !c->next->next) return false;
    FNode* t = c->next;
    c->next  = t->next;
    delete t;
    return true;
}

bool ForwardList::delValue(const std::string& v) {
    if (!head_) return false;
    if (head_->value == v) return delHead();
    FNode* c = head_;
    while (c->next && c->next->value != v) c = c->next;
    if (!c->next) return false;
    FNode* t = c->next;
    c->next  = t->next;
    delete t;
    return true;
}

bool ForwardList::search(const std::string& v) const {
    for (const FNode* c = head_; c; c = c->next)
        if (c->value == v) return true;
    return false;
}

void ForwardList::print() const {
    if (!head_) {
        std::cout << "(empty)\n";
        return;
    }
    for (const FNode* c = head_; c; c = c->next) std::cout << c->value << " ";
    std::cout << "\n";
}

void ForwardList::printReverseRec(const FNode* n) const {
    if (!n) return;
    printReverseRec(n->next);
    std::cout << n->value << " ";
}

void ForwardList::printReverse() const {
    if (!head_) {
        std::cout << "(empty)\n";
        return;
    }
    printReverseRec(head_);
    std::cout << "\n";
}

void ForwardList::saveTo(std::ostream& out) const {
    for (const FNode* c = head_; c; c = c->next) out << c->value << "\n";
}

void ForwardList::loadFrom(std::istream& in) {
    while (head_) {
        FNode* t = head_;
        head_    = head_->next;
        delete t;
    }
    std::string s;
    while (std::getline(in, s)) {
        if (!s.empty()) pushTail(s);
    }
}

void ForwardList::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) return;
    std::size_t count = 0;
    for (const FNode* c = head_; c; c = c->next) ++count;
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (const FNode* c = head_; c; c = c->next) {
        std::size_t len = c->value.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(c->value.c_str(), len);
    }
}

void ForwardList::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return;
    while (head_) { FNode* t = head_; head_ = head_->next; delete t; }
    std::size_t n;
    in.read(reinterpret_cast<char*>(&n), sizeof(n));
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string s(len, '\0');
        in.read(&s[0], len);
        pushTail(s);
    }
}
