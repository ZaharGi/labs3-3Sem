package flist
import (
	"bufio"
	"fmt"
	"io"
	"strings"
	"encoding/json"
	"os"
)

type fNode struct {
	value string
	next  *fNode
}


type ForwardList struct {
	head *fNode
}
func (l *ForwardList) SaveJSON(filename string) error {
	var temp []string
	for c := l.head; c != nil; c = c.next {
		temp = append(temp, c.value)
	}
	bytes, err := json.MarshalIndent(temp, "", "  ")
	if err != nil { return err }
	return os.WriteFile(filename, bytes, 0644)
}

func (l *ForwardList) LoadJSON(filename string) error {
	bytes, err := os.ReadFile(filename)
	if err != nil { return err }
	var temp []string
	if err := json.Unmarshal(bytes, &temp); err != nil { return err }
	l.head = nil
	for _, v := range temp { l.PushTail(v) }
	return nil
}

func New() *ForwardList { return &ForwardList{} }

func (l *ForwardList) PushHead(v string) {
	l.head = &fNode{value: v, next: l.head}
}

func (l *ForwardList) PushTail(v string) {
	n := &fNode{value: v}
	if l.head == nil {
		l.head = n
		return
	}
	c := l.head
	for c.next != nil {
		c = c.next
	}
	c.next = n
}

func (l *ForwardList) PushAfter(target, v string) bool {
	c := l.head
	for c != nil && c.value != target {
		c = c.next
	}
	if c == nil {
		return false
	}
	n := &fNode{value: v, next: c.next}
	c.next = n
	return true
}

func (l *ForwardList) PushBefore(target, v string) bool {
	if l.head == nil {
		return false
	}
	if l.head.value == target {
		l.PushHead(v)
		return true
	}
	c := l.head
	for c.next != nil && c.next.value != target {
		c = c.next
	}
	if c.next == nil {
		return false
	}
	n := &fNode{value: v, next: c.next}
	c.next = n
	return true
}

func (l *ForwardList) DelHead() bool {
	if l.head == nil {
		return false
	}
	l.head = l.head.next
	return true
}

func (l *ForwardList) DelTail() bool {
	if l.head == nil {
		return false
	}
	if l.head.next == nil {
		l.head = nil
		return true
	}
	c := l.head
	for c.next.next != nil {
		c = c.next
	}
	c.next = nil
	return true
}

func (l *ForwardList) DelAfter(target string) bool {
	c := l.head
	for c != nil && c.value != target {
		c = c.next
	}
	if c == nil || c.next == nil {
		return false
	}
	c.next = c.next.next
	return true
}

func (l *ForwardList) DelBefore(target string) bool {
	if l.head == nil || l.head.next == nil {
		return false
	}
	if l.head.next.value == target {
		return l.DelHead()
	}
	c := l.head
	for c.next != nil && c.next.next != nil && c.next.next.value != target {
		c = c.next
	}
	if c.next == nil || c.next.next == nil {
		return false
	}
	c.next = c.next.next
	return true
}

func (l *ForwardList) DelValue(v string) bool {
	if l.head == nil {
		return false
	}
	if l.head.value == v {
		return l.DelHead()
	}
	c := l.head
	for c.next != nil && c.next.value != v {
		c = c.next
	}
	if c.next == nil {
		return false
	}
	c.next = c.next.next
	return true
}

func (l *ForwardList) Search(v string) bool {
	for c := l.head; c != nil; c = c.next {
		if c.value == v {
			return true
		}
	}
	return false
}

func (l *ForwardList) Print() {
	if l.head == nil {
		fmt.Println("(empty)")
		return
	}
	for c := l.head; c != nil; c = c.next {
		fmt.Printf("%s ", c.value)
	}
	fmt.Println()
}

func (l *ForwardList) printReverseRec(n *fNode) {
	if n == nil {
		return
	}
	l.printReverseRec(n.next)
	fmt.Printf("%s ", n.value)
}

func (l *ForwardList) PrintReverse() {
	if l.head == nil {
		fmt.Println("(empty)")
		return
	}
	l.printReverseRec(l.head)
	fmt.Println()
}

func (l *ForwardList) SaveTo(w io.Writer) error {
	bw := bufio.NewWriter(w)
	for c := l.head; c != nil; c = c.next {
		if _, err := fmt.Fprintln(bw, c.value); err != nil {
			return err
		}
	}
	return bw.Flush()
}

func (l *ForwardList) LoadFrom(r io.Reader) error {
	l.head = nil
	sc := bufio.NewScanner(r)
	for sc.Scan() {
		line := strings.TrimRight(sc.Text(), "\r")
		if line != "" {
			l.PushTail(line)
		}
	}
	return sc.Err()
}
