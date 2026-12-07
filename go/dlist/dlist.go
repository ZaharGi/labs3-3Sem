package dlist
import (
	"bufio"
	"fmt"
	"io"
	"strings"
	"encoding/json"
	"os"
)

type lNode struct {
	value      string
	prev, next *lNode
}

type DoublyList struct {
	head, tail *lNode
}

func (l *DoublyList) SaveJSON(filename string) error {
	var temp []string
	for c := l.head; c != nil; c = c.next {
		temp = append(temp, c.value)
	}
	bytes, err := json.MarshalIndent(temp, "", "  ")
	if err != nil { return err }
	return os.WriteFile(filename, bytes, 0644)
}

func (l *DoublyList) LoadJSON(filename string) error {
	bytes, err := os.ReadFile(filename)
	if err != nil { return err }
	var temp []string
	if err := json.Unmarshal(bytes, &temp); err != nil { return err }
	l.head, l.tail = nil, nil
	for _, v := range temp { l.PushTail(v) }
	return nil
}

func New() *DoublyList { return &DoublyList{} }

func (l *DoublyList) PushHead(v string) {
	n := &lNode{value: v, next: l.head}
	if l.head != nil {
		l.head.prev = n
	}
	l.head = n
	if l.tail == nil {
		l.tail = n
	}
}

func (l *DoublyList) PushTail(v string) {
	n := &lNode{value: v, prev: l.tail}
	if l.tail != nil {
		l.tail.next = n
	}
	l.tail = n
	if l.head == nil {
		l.head = n
	}
}

func (l *DoublyList) PushAfter(target, v string) bool {
	c := l.head
	for c != nil && c.value != target {
		c = c.next
	}
	if c == nil {
		return false
	}
	n := &lNode{value: v, prev: c, next: c.next}
	if c.next != nil {
		c.next.prev = n
	}
	c.next = n
	if l.tail == c {
		l.tail = n
	}
	return true
}

func (l *DoublyList) PushBefore(target, v string) bool {
	c := l.head
	for c != nil && c.value != target {
		c = c.next
	}
	if c == nil {
		return false
	}
	if c == l.head {
		l.PushHead(v)
		return true
	}
	n := &lNode{value: v, prev: c.prev, next: c}
	c.prev.next = n
	c.prev = n
	return true
}

func (l *DoublyList) DelHead() bool {
	if l.head == nil {
		return false
	}
	l.head = l.head.next
	if l.head != nil {
		l.head.prev = nil
	} else {
		l.tail = nil
	}
	return true
}

func (l *DoublyList) DelTail() bool {
	if l.tail == nil {
		return false
	}
	l.tail = l.tail.prev
	if l.tail != nil {
		l.tail.next = nil
	} else {
		l.head = nil
	}
	return true
}

func (l *DoublyList) DelValue(v string) bool {
	c := l.head
	for c != nil && c.value != v {
		c = c.next
	}
	if c == nil {
		return false
	}
	if c == l.head {
		return l.DelHead()
	}
	if c == l.tail {
		return l.DelTail()
	}
	c.prev.next = c.next
	c.next.prev = c.prev
	return true
}

func (l *DoublyList) DelAfter(target string) bool {
	c := l.head
	for c != nil && c.value != target {
		c = c.next
	}
	if c == nil || c.next == nil {
		return false
	}
	t := c.next
	c.next = t.next
	if t.next != nil {
		t.next.prev = c
	} else {
		l.tail = c
	}
	return true
}

func (l *DoublyList) DelBefore(target string) bool {
	c := l.head
	for c != nil && c.value != target {
		c = c.next
	}
	if c == nil || c.prev == nil {
		return false
	}
	t := c.prev
	if t.prev != nil {
		t.prev.next = c
	} else {
		l.head = c
	}
	c.prev = t.prev
	return true
}

func (l *DoublyList) Search(v string) bool {
	for c := l.head; c != nil; c = c.next {
		if c.value == v {
			return true
		}
	}
	return false
}

func (l *DoublyList) PrintForward() {
	if l.head == nil {
		fmt.Println("(empty)")
		return
	}
	for c := l.head; c != nil; c = c.next {
		fmt.Printf("%s ", c.value)
	}
	fmt.Println()
}

func (l *DoublyList) PrintReverse() {
	if l.tail == nil {
		fmt.Println("(empty)")
		return
	}
	for c := l.tail; c != nil; c = c.prev {
		fmt.Printf("%s ", c.value)
	}
	fmt.Println()
}

func (l *DoublyList) SaveTo(w io.Writer) error {
	bw := bufio.NewWriter(w)
	for c := l.head; c != nil; c = c.next {
		if _, err := fmt.Fprintln(bw, c.value); err != nil {
			return err
		}
	}
	return bw.Flush()
}

func (l *DoublyList) LoadFrom(r io.Reader) error {
	l.head, l.tail = nil, nil
	sc := bufio.NewScanner(r)
	for sc.Scan() {
		line := strings.TrimRight(sc.Text(), "\r")
		if line != "" {
			l.PushTail(line)
		}
	}
	return sc.Err()
}
