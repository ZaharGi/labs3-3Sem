#include "queue.h"
#include <fstream>
Queue::Queue() : head_(nullptr), tail_(nullptr) {}
Queue::~Queue() {
    while (head_) {
        QNode* t = head_;
        head_    = head_->next;
        delete t;
    }
}

void Queue::push(const std::string& v) {
    auto* n = new QNode(v);
    if (tail_) tail_->next = n;
    else       head_ = n;
    tail_ = n;
}

bool Queue::pop() {
    if (!head_) return false;
    QNode* t = head_;
    head_    = head_->next;
    if (!head_) tail_ = nullptr;
    std::cout << t->value << "\n";
    delete t;
    return true;
}

bool Queue::search(const std::string& v) const {
    for (const QNode* c = head_; c; c = c->next)
        if (c->value == v) return true;
    return false;
}

void Queue::print() const {
    if (!head_) {
        std::cout << "(empty)\n";
        return;
    }
    for (const QNode* c = head_; c; c = c->next) std::cout << c->value << " ";
    std::cout << "\n";
}

void Queue::saveTo(std::ostream& out) const {
    for (const QNode* c = head_; c; c = c->next) out << c->value << "\n";
}

void Queue::loadFrom(std::istream& in) {
    while (head_) {
        QNode* t = head_;
        head_    = head_->next;
        delete t;
    }
    tail_ = nullptr;
    std::string s;
    while (std::getline(in, s)) {
        if (!s.empty()) push(s);
    }
}

void Queue::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) return;
    std::size_t count = 0;
    for (const QNode* c = head_; c; c = c->next) ++count;
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (const QNode* c = head_; c; c = c->next) {
        std::size_t len = c->value.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(c->value.c_str(), len);
    }
}

void Queue::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return;
    while (head_) { QNode* t = head_; head_ = head_->next; delete t; }
    tail_ = nullptr;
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
