#include <iostream>
#include <sstream>
#include "array.h"
#include "dlist.h"
#include "flist.h"
#include "hashset.h"
#include "queue.h"
#include "stack.h"
#include "tree.h"

namespace {

void demoArray() {
    std::cout << "\nArray\n";
    MyArray a;
    a.pushBack("one");
    a.pushBack("two");
    a.pushAt(1, "inserted");
    a.print();

    std::stringstream ss;
    a.saveTo(ss);

    MyArray b;
    b.loadFrom(ss);
    std::cout << "after loadFrom\n";
    b.print();
}

void demoForwardList() {
    std::cout << "\nForwardList\n";
    ForwardList l;
    l.pushTail("a");
    l.pushTail("c");
    l.pushAfter("a", "b");
    l.pushBefore("a", "z");
    l.print();
    l.printReverse();
    l.delValue("b");
    l.print();
}

void demoDoublyList() {
    std::cout << "\nDoublyList\n";
    DoublyList l;
    l.pushTail("1");
    l.pushTail("2");
    l.pushTail("3");
    l.pushAfter("1", "1.5");
    l.printForward();
    l.printReverse();
    l.delBefore("3");
    l.printForward();
}

void demoStack() {
    std::cout << "\nStack\n";
    Stack s;
    s.push("first");
    s.push("second");
    s.push("third");
    s.print();
    s.peek();
    s.pop();
    s.print();
}

void demoQueue() {
    std::cout << "\nQueue\n";
    Queue q;
    q.push("a");
    q.push("b");
    q.push("c");
    q.print();
    q.pop();
    q.print();
}

void demoTree() {
    std::cout << "\nCompleteTree\n";
    CompleteTree t;
    for (const auto* v : {"A", "B", "C", "D", "E"}) t.insert(v);
    t.printLevelOrder();
    t.printInOrder();
    t.printPreOrder();
    t.printPostOrder();
    t.remove("B");
    t.printLevelOrder();
    std::cout << "isComplete: " << (t.isComplete() ? "yes" : "no") << "\n";
}

void demoHashSet() {
    std::cout << "\nHashSet\n";
    HashSet h;
    for (const auto* v : {"apple", "banana", "cherry", "date", "elderberry"})
        h.add(v);
    h.print();
    std::cout << "size=" << h.size() << " cap=" << h.capacity()
              << " maxChain=" << h.maxChainLength()
              << " nonEmpty=" << h.nonEmptyBuckets() << "\n";
    std::cout << "at(banana)=" << (h.at("banana") ? "yes" : "no") << "\n";
    h.del("banana");
    std::cout << "after del(banana): at=" << (h.at("banana") ? "yes" : "no") << "\n";
}
void demoBinarySerialization() {
    std::cout << "\nBinary Serialization\n";
    
    CompleteTree t1;
    t1.insert("Apple");
    t1.insert("Banana");
    t1.insert("Cherry");
    
    t1.saveBinary("tree.bin");
    
    CompleteTree t2;
    t2.loadBinary("tree.bin");
    
    std::cout << "Tree loaded from binary file:\n";
    t2.printLevelOrder();
}

}

int main() {
    demoArray();
    demoForwardList();
    demoDoublyList();
    demoStack();
    demoQueue();
    demoTree();
    demoHashSet();
    demoBinarySerialization();
    return 0;
}
