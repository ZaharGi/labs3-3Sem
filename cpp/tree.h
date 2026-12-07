#ifndef TREE_H
#define TREE_H
#include <iostream>
#include <string>

struct TreeNode {
    std::string value;
    TreeNode*   left;
    TreeNode*   right;
    explicit TreeNode(const std::string& v) : value(v), left(nullptr), right(nullptr) {}
};

class CompleteTree {
private:
    TreeNode* root_;
    int       count_;

    void destroy(TreeNode* node);
    void inOrder(const TreeNode* node) const;
    void preOrder(const TreeNode* node) const;
    void postOrder(const TreeNode* node) const;

public:
    CompleteTree();
    ~CompleteTree();
    void saveBinary(const std::string& filename) const;
    void loadBinary(const std::string& filename);

    CompleteTree(const CompleteTree&)            = delete;
    CompleteTree& operator=(const CompleteTree&) = delete;

    void insert(const std::string& v);
    bool remove(const std::string& v);
    [[nodiscard]] bool search(const std::string& v) const;
    [[nodiscard]] bool isComplete() const;
    void setNull(int idx);

    void printLevelOrder() const;
    void printInOrder() const;
    void printPreOrder() const;
    void printPostOrder() const;

    void saveTo(std::ostream& out) const;
    void loadFrom(std::istream& in);
};

#endif
