package main

import (
	"bytes"
	"fmt"
	"lab3/array"
	"lab3/dlist"
	"lab3/flist"
	"lab3/hashset"
	"lab3/queue"
	"lab3/stack"
	"lab3/tree"
)

func demoArray() {
	fmt.Println("\nMyArray")
	a := array.New()
	a.PushBack("one")
	a.PushBack("two")
	a.PushAt(1, "inserted")
	a.Print()

	var buf bytes.Buffer
	_ = a.SaveTo(&buf)

	b := array.New()
	_ = b.LoadFrom(&buf)
	fmt.Println("after loadFrom")
	b.Print()
}

func demoForwardList() {
	fmt.Println("\nForwardList")
	l := flist.New()
	l.PushTail("a")
	l.PushTail("c")
	l.PushAfter("a", "b")
	l.PushBefore("a", "z")
	l.Print()
	l.PrintReverse()
	l.DelValue("b")
	l.Print()
}

func demoDoublyList() {
	fmt.Println("\nDoublyList")
	l := dlist.New()
	l.PushTail("1")
	l.PushTail("2")
	l.PushTail("3")
	l.PushAfter("1", "1.5")
	l.PrintForward()
	l.PrintReverse()
	l.DelBefore("3")
	l.PrintForward()
}

func demoStack() {
	fmt.Println("\nStack")
	s := stack.New()
	s.Push("first")
	s.Push("second")
	s.Push("third")
	s.Print()
	s.Peek()
	s.Pop()
	s.Print()
}

func demoQueue() {
	fmt.Println("\nQueue")
	q := queue.New()
	q.Push("a")
	q.Push("b")
	q.Push("c")
	q.Print()
	q.Pop()
	q.Print()
}

func demoTree() {
	fmt.Println("\nCompleteTree")
	t := tree.New()
	for _, v := range []string{"A", "B", "C", "D", "E"} {
		t.Insert(v)
	}
	t.PrintLevelOrder()
	t.PrintInOrder()
	t.PrintPreOrder()
	t.PrintPostOrder()
	t.Remove("B")
	t.PrintLevelOrder()
	if t.IsComplete() {
		fmt.Println("isComplete: yes")
	} else {
		fmt.Println("isComplete: no")
	}
}

func demoHashSet() {
	fmt.Println("\nHashSet")
	h := hashset.New(16)
	for _, v := range []string{"apple", "banana", "cherry", "date", "elderberry"} {
		h.Add(v)
	}
	h.Print()
	fmt.Printf("size=%d cap=%d maxChain=%d nonEmpty=%d\n",
		h.Size(), h.Capacity(), h.MaxChainLength(), h.NonEmptyBuckets())
	fmt.Printf("at(banana)=%v\n", h.At("banana"))
	h.Del("banana")
	fmt.Printf("after del(banana): at=%v\n", h.At("banana"))
}
func demoJSON() {
	fmt.Println("\nJSON Serialization")
	a := array.New()
	a.PushBack("Hello")
	a.PushBack("JSON")
	
	err := a.SaveJSON("array.json")
	if err != nil {
		fmt.Println("Error saving JSON:", err)
		return
	}
	
	b := array.New()
	err = b.LoadJSON("array.json")
	if err != nil {
		fmt.Println("Error loading JSON:", err)
		return
	}
	
	fmt.Println("Array loaded from JSON:")
	b.Print()
}

func main() {
	demoArray()
	demoForwardList()
	demoDoublyList()
	demoStack()
	demoQueue()
	demoTree()
	demoHashSet()
	demoJSON()
}
