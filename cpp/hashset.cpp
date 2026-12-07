#include "hashset.h"
#include <fstream>
HashSet::HashSet(std::size_t initialCap) : table_(nullptr), cap_(initialCap), count_(0) {
    if (cap_ < 2) cap_ = 2;
    std::size_t p = 1;
    while (p < cap_) p <<= 1;
    cap_   = p;
    table_ = new Bucket[cap_];
}

HashSet::~HashSet() { clear(); delete[] table_; }

void HashSet::clear() {
    for (std::size_t i = 0; i < cap_; ++i) {
        FNode* c = table_[i].head;
        while (c) {
            FNode* t = c;
            c = c->next;
            delete t;
        }
        table_[i].head = nullptr;
    }
    count_ = 0;
}

std::uint64_t HashSet::hash(const std::string& s) const {
    std::uint64_t h = 14695981039346656037ULL;
    for (char c : s) {
        h ^= static_cast<std::uint64_t>(static_cast<unsigned char>(c));
        h *= 1099511628211ULL;
    }
    return h & (cap_ - 1);
}

void HashSet::rehash() {
    std::size_t oldCap = cap_;
    Bucket*     old    = table_;

    cap_ *= 2;
    table_ = new Bucket[cap_];
    count_ = 0;

    for (std::size_t i = 0; i < oldCap; ++i) {
        FNode* c = old[i].head;
        while (c) {
            add(c->key);
            FNode* t = c;
            c = c->next;
            delete t;
        }
    }
    delete[] old;
}

void HashSet::add(const std::string& k) {
    if (at(k)) return;
    std::size_t idx = hash(k);
    auto* n = new FNode(k);
    n->next           = table_[idx].head;
    table_[idx].head  = n;
    ++count_;
    if (count_ * 4 > cap_ * 3) rehash();
}

bool HashSet::at(const std::string& k) const {
    std::size_t idx = hash(k);
    for (const FNode* c = table_[idx].head; c; c = c->next)
        if (c->key == k) return true;
    return false;
}

bool HashSet::del(const std::string& k) {
    std::size_t idx = hash(k);
    FNode* prev = nullptr;
    FNode* c    = table_[idx].head;
    while (c) {
        if (c->key == k) {
            if (prev) prev->next = c->next;
            else      table_[idx].head = c->next;
            delete c;
            --count_;
            return true;
        }
        prev = c;
        c    = c->next;
    }
    return false;
}

std::size_t HashSet::size() const { return count_; }
std::size_t HashSet::capacity() const { return cap_; }

int HashSet::maxChainLength() const {
    int mx = 0;
    for (std::size_t i = 0; i < cap_; ++i) {
        int len = 0;
        for (const FNode* c = table_[i].head; c; c = c->next) ++len;
        if (len > mx) mx = len;
    }
    return mx;
}

int HashSet::nonEmptyBuckets() const {
    int cnt = 0;
    for (std::size_t i = 0; i < cap_; ++i)
        if (table_[i].head) ++cnt;
    return cnt;
}

void HashSet::print() const {
    bool any = false;
    for (std::size_t i = 0; i < cap_; ++i) {
        for (const FNode* c = table_[i].head; c; c = c->next) {
            std::cout << c->key << "\n";
            any = true;
        }
    }
    if (!any) std::cout << "(empty)\n";
}

void HashSet::saveTo(std::ostream& out) const {
    for (std::size_t i = 0; i < cap_; ++i)
        for (const FNode* c = table_[i].head; c; c = c->next) out << c->key << "\n";
}

void HashSet::loadFrom(std::istream& in) {
    clear();
    std::string s;
    while (std::getline(in, s)) {
        if (!s.empty()) add(s);
    }
}

void HashSet::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) return;
    out.write(reinterpret_cast<const char*>(&count_), sizeof(count_));
    for (std::size_t i = 0; i < cap_; ++i) {
        for (const FNode* c = table_[i].head; c; c = c->next) {
            std::size_t len = c->key.size();
            out.write(reinterpret_cast<const char*>(&len), sizeof(len));
            out.write(c->key.c_str(), len);
        }
    }
}

void HashSet::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return;
    clear();
    std::size_t n;
    in.read(reinterpret_cast<char*>(&n), sizeof(n));
    for (std::size_t i = 0; i < n; ++i) {
        std::size_t len;
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        std::string s(len, '\0');
        in.read(&s[0], len);
        add(s);
    }
}
