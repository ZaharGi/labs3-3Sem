#include "dlist.h"
#include <fstream>
DoublyList::DoublyList() : head_(nullptr), tail_(nullptr) {}
DoublyList::~DoublyList() {
    while (head_) {
        LNode* t = head_;
        head_    = head_->next;
        delete t;
    }
}

void DoublyList::pushHead(const std::string& v) {
    auto* n  = new LNode(v);
    n->next  = head_;
    if (head_) head_->prev = n;
    head_ = n;
    if (!tail_) tail_ = n;
}

void DoublyList::pushTail(const std::string& v) {
    auto* n  = new LNode(v);
    n->prev  = tail_;
    if (tail_) tail_->next = n;
    tail_ = n;
    if (!head_) head_ = n;
}

bool DoublyList::pushAfter(const std::string& target, const std::string& v) {
    LNode* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c) return false;
    auto* n = new LNode(v);
    n->prev = c;
    n->next = c->next;
    if (c->next) c->next->prev = n;
    c->next = n;
    if (tail_ == c) tail_ = n;
    return true;
}

bool DoublyList::pushBefore(const std::string& target, const std::string& v) {
    LNode* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c) return false;
    if (c == head_) {
        pushHead(v);
        return true;
    }
    auto* n   = new LNode(v);
    n->prev   = c->prev;
    n->next   = c;
    c->prev->next = n;
    c->prev   = n;
    return true;
}

bool DoublyList::delHead() {
    if (!head_) return false;
    LNode* t = head_;
    head_    = head_->next;
    if (head_) head_->prev = nullptr;
    else       tail_ = nullptr;
    delete t;
    return true;
}

bool DoublyList::delTail() {
    if (!tail_) return false;
    LNode* t = tail_;
    tail_    = tail_->prev;
    if (tail_) tail_->next = nullptr;
    else       head_ = nullptr;
    delete t;
    return true;
}

bool DoublyList::delValue(const std::string& v) {
    LNode* c = head_;
    while (c && c->value != v) c = c->next;
    if (!c) return false;
    if (c == head_) return delHead();
    if (c == tail_) return delTail();
    c->prev->next = c->next;
    c->next->prev = c->prev;
    delete c;
    return true;
}

bool DoublyList::delAfter(const std::string& target) {
    LNode* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c || !c->next) return false;
    LNode* t = c->next;
    c->next  = t->next;
    if (t->next) t->next->prev = c;
    else         tail_ = c;
    delete t;
    return true;
}

bool DoublyList::delBefore(const std::string& target) {
    LNode* c = head_;
    while (c && c->value != target) c = c->next;
    if (!c || !c->prev) return false;
    LNode* t = c->prev;
    if (t->prev) t->prev->next = c;
    else         head_ = c;
    c->prev = t->prev;
    delete t;
    return true;
}

bool DoublyList::search(const std::string& v) const {
    for (const LNode* c = head_; c; c = c->next)
        if (c->value == v) return true;
    return false;
}

void DoublyList::printForward() const {
    if (!head_) {
        std::cout << "(empty)\n";
        return;
    }
    for (const LNode* c = head_; c; c = c->next) std::cout << c->value << " ";
    std::cout << "\n";
}

void DoublyList::printReverse() const {
    if (!tail_) {
        std::cout << "(empty)\n";
        return;
    }
    for (const LNode* c = tail_; c; c = c->prev) std::cout << c->value << " ";
    std::cout << "\n";
}

void DoublyList::saveTo(std::ostream& out) const {
    for (const LNode* c = head_; c; c = c->next) out << c->value << "\n";
}

void DoublyList::loadFrom(std::istream& in) {
    while (head_) {
        LNode* t = head_;
        head_    = head_->next;
        delete t;
    }
    tail_ = nullptr;
    std::string s;
    while (std::getline(in, s)) {
        if (!s.empty()) pushTail(s);
    }
}

void DoublyList::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) return;
    std::size_t count = 0;
    for (const LNode* c = head_; c; c = c->next) ++count;
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (const LNode* c = head_; c; c = c->next) {
        std::size_t len = c->value.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(c->value.c_str(), len);
    }
}

void DoublyList::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return;
    while (head_) { LNode* t = head_; head_ = head_->next; delete t; }
    tail_ = nullptr;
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
