#include "stack.h"
#include <vector>
#include <fstream>

Stack::Stack() : head_(nullptr) {}
Stack::~Stack() {
    while (head_) {
        SNode* t = head_;
        head_    = head_->next;
        delete t;
    }
}

void Stack::push(const std::string& v) {
    auto* n = new SNode(v);
    n->next = head_;
    head_   = n;
}

bool Stack::pop() {
    if (!head_) return false;
    SNode* t = head_;
    head_    = head_->next;
    std::cout << t->value << "\n";
    delete t;
    return true;
}

bool Stack::peek() const {
    if (!head_) return false;
    std::cout << head_->value << "\n";
    return true;
}

bool Stack::search(const std::string& v) const {
    for (const SNode* c = head_; c; c = c->next)
        if (c->value == v) return true;
    return false;
}

void Stack::print() const {
    if (!head_) {
        std::cout << "(empty)\n";
        return;
    }
    for (const SNode* c = head_; c; c = c->next) std::cout << c->value << " ";
    std::cout << "\n";
}

void Stack::saveTo(std::ostream& out) const {
    std::vector<std::string> buf;
    for (const SNode* c = head_; c; c = c->next) buf.push_back(c->value);
    for (auto it = buf.rbegin(); it != buf.rend(); ++it) out << *it << "\n";
}

void Stack::loadFrom(std::istream& in) {
    while (head_) {
        SNode* t = head_;
        head_    = head_->next;
        delete t;
    }
    std::string s;
    while (std::getline(in, s)) {
        if (!s.empty()) push(s);
    }
}

void Stack::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) return;
    std::vector<std::string> buf;
    for (const SNode* c = head_; c; c = c->next) buf.push_back(c->value);
    
    std::size_t count = buf.size();
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    
    // Сохраняем в обратном порядке (снизу вверх), как в saveTo
    for (auto it = buf.rbegin(); it != buf.rend(); ++it) {
        std::size_t len = it->size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(it->c_str(), len);
    }
}

void Stack::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return;
    while (head_) { SNode* t = head_; head_ = head_->next; delete t; }
    std::size_t n;
    in.read(reinterpret_cast<char*>(&n), sizeof(n));
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string s(len, '\0');
        in.read(&s[0], len);
        push(s);
    }
}
