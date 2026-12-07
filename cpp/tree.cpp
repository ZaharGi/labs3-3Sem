#include "tree.h"
#include <queue>
#include <fstream>

CompleteTree::CompleteTree() : root_(nullptr), count_(0) {}
CompleteTree::~CompleteTree() { destroy(root_); }

void CompleteTree::destroy(TreeNode* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void CompleteTree::insert(const std::string& v) {
    auto* newNode = new TreeNode(v);
    if (!root_) {
        root_ = newNode;
        ++count_;
        return;
    }
    std::queue<TreeNode*> q;
    q.push(root_);
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        if (!cur->left) {
            cur->left = newNode;
            ++count_;
            return;
        }
        q.push(cur->left);
        if (!cur->right) {
            cur->right = newNode;
            ++count_;
            return;
        }
        q.push(cur->right);
    }
}

bool CompleteTree::remove(const std::string& v) {
    if (!root_) return false;

    std::queue<TreeNode*> q;
    q.push(root_);
    TreeNode* target   = nullptr;
    TreeNode* lastNode = nullptr;
    TreeNode* lastParent = nullptr;

    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        if (cur->value == v && !target) target = cur;

        if (cur->left) {
            lastParent = cur;
            lastNode   = cur->left;
            q.push(cur->left);
        }
        if (cur->right) {
            lastParent = cur;
            lastNode   = cur->right;
            q.push(cur->right);
        }
    }
    if (!target) return false;

    if (count_ == 1) {
        delete root_;
        root_ = nullptr;
        --count_;
        return true;
    }

    if (target != lastNode) target->value = lastNode->value;

    if (lastParent->left == lastNode) lastParent->left = nullptr;
    else                              lastParent->right = nullptr;
    delete lastNode;
    --count_;
    return true;
}

bool CompleteTree::search(const std::string& v) const {
    if (!root_) return false;
    std::queue<const TreeNode*> q;
    q.push(root_);
    while (!q.empty()) {
        const TreeNode* cur = q.front();
        q.pop();
        if (cur->value == v) return true;
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
    return false;
}

bool CompleteTree::isComplete() const {
    if (!root_) return true;
    std::queue<const TreeNode*> q;
    q.push(root_);
    bool sawNull = false;
    while (!q.empty()) {
        const TreeNode* cur = q.front();
        q.pop();
        if (!cur) {
            sawNull = true;
        } else {
            if (sawNull) return false;
            q.push(cur->left);
            q.push(cur->right);
        }
    }
    return true;
}

void CompleteTree::setNull(int idx) {
    if (idx < 0 || !root_) return;
    std::queue<TreeNode*> q;
    q.push(root_);
    int i = 0;
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        if (i == idx) {
            cur->value.clear();
            return;
        }
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
        ++i;
    }
}

void CompleteTree::inOrder(const TreeNode* node) const {
    if (!node) return;
    inOrder(node->left);
    if (!node->value.empty()) std::cout << node->value << " ";
    inOrder(node->right);
}

void CompleteTree::preOrder(const TreeNode* node) const {
    if (!node) return;
    if (!node->value.empty()) std::cout << node->value << " ";
    preOrder(node->left);
    preOrder(node->right);
}

void CompleteTree::postOrder(const TreeNode* node) const {
    if (!node) return;
    postOrder(node->left);
    postOrder(node->right);
    if (!node->value.empty()) std::cout << node->value << " ";
}

void CompleteTree::printLevelOrder() const {
    if (!root_) {
        std::cout << "(empty)\n";
        return;
    }
    std::queue<const TreeNode*> q;
    q.push(root_);
    while (!q.empty()) {
        const TreeNode* cur = q.front();
        q.pop();
        std::cout << (cur->value.empty() ? " " : cur->value) << " ";
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
    std::cout << "\n";
}

void CompleteTree::printInOrder() const {
    if (!root_) { std::cout << "(empty)\n"; return; }
    inOrder(root_);
    std::cout << "\n";
}

void CompleteTree::printPreOrder() const {
    if (!root_) { std::cout << "(empty)\n"; return; }
    preOrder(root_);
    std::cout << "\n";
}

void CompleteTree::printPostOrder() const {
    if (!root_) { std::cout << "(empty)\n"; return; }
    postOrder(root_);
    std::cout << "\n";
}

void CompleteTree::saveTo(std::ostream& out) const {
    if (!root_) return;
    std::queue<const TreeNode*> q;
    q.push(root_);
    while (!q.empty()) {
        const TreeNode* cur = q.front();
        q.pop();
        out << cur->value << "\n";
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
}

void CompleteTree::loadFrom(std::istream& in) {
    destroy(root_);
    root_  = nullptr;
    count_ = 0;
    std::string s;
    while (std::getline(in, s)) insert(s);
}

void CompleteTree::saveBinary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) return;
    
    std::size_t n = static_cast<std::size_t>(count_); // Принудительно 8 байт
    out.write(reinterpret_cast<const char*>(&n), sizeof(n));
    
    if (!root_) return;
    
    std::queue<const TreeNode*> q;
    q.push(root_);
    while (!q.empty()) {
        const TreeNode* cur = q.front();
        q.pop();
        std::size_t len = cur->value.size();
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(cur->value.c_str(), len);
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
}

void CompleteTree::loadBinary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) return;
    
    destroy(root_);
    root_ = nullptr;
    count_ = 0;
    
    std::size_t n = 0;
    if (!in.read(reinterpret_cast<char*>(&n), sizeof(n))) return;
    
    if (n > 100000) return; 

    for (std::size_t i = 0; i < n; ++i) {
        std::size_t len = 0;
        if (!in.read(reinterpret_cast<char*>(&len), sizeof(len))) break;
        if (len > 1000000) break;
        std::string s(len, '\0');
        if (!in.read(&s[0], len)) break;
        insert(s);
    }
}
