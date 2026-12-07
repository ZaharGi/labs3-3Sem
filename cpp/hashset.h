#ifndef HASHSET_H
#define HASHSET_H
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include "flist.h"

class HashSet {
private:
    struct FNode {
        std::string key;
        FNode*      next;
        explicit FNode(const std::string& k) : key(k), next(nullptr) {}
    };
    struct Bucket {
        FNode* head = nullptr;
    };

    Bucket*     table_;
    std::size_t cap_;
    std::size_t count_;

    [[nodiscard]] std::uint64_t hash(const std::string& s) const;
    void rehash();
    void clear();

public:
    explicit HashSet(std::size_t initialCap = 16);
    ~HashSet();
    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    HashSet(const HashSet&)            = delete;
    HashSet& operator=(const HashSet&) = delete;

    void add(const std::string& k);
    bool del(const std::string& k);
    [[nodiscard]] bool at(const std::string& k) const;

    [[nodiscard]] std::size_t size() const;
    [[nodiscard]] std::size_t capacity() const;
    [[nodiscard]] int maxChainLength() const;
    [[nodiscard]] int nonEmptyBuckets() const;

    void print() const;

    void saveTo(std::ostream& out) const;
    void loadFrom(std::istream& in);
};

#endif
