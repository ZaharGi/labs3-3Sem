package queue
import (
	"bufio"
	"fmt"
	"io"
	"strings"
	"encoding/json"
	"os"
)

type qNode struct {
	value string
	next  *qNode
}

type Queue struct {
	head, tail *qNode
}

func (q *Queue) SaveJSON(filename string) error {
	var temp []string
	for c := q.head; c != nil; c = c.next { temp = append(temp, c.value) }
	bytes, err := json.MarshalIndent(temp, "", "  ")
	if err != nil { return err }
	return os.WriteFile(filename, bytes, 0644)
}

func (q *Queue) LoadJSON(filename string) error {
	bytes, err := os.ReadFile(filename)
	if err != nil { return err }
	var temp []string
	if err := json.Unmarshal(bytes, &temp); err != nil { return err }
	q.head, q.tail = nil, nil
	for _, v := range temp { q.Push(v) }
	return nil
}

func New() *Queue { return &Queue{} }

func (q *Queue) Push(v string) {
	n := &qNode{value: v}
	if q.tail != nil {
		q.tail.next = n
	} else {
		q.head = n
	}
	q.tail = n
}

func (q *Queue) Pop() bool {
	if q.head == nil {
		return false
	}
	fmt.Println(q.head.value)
	q.head = q.head.next
	if q.head == nil {
		q.tail = nil
	}
	return true
}

func (q *Queue) Search(v string) bool {
	for c := q.head; c != nil; c = c.next {
		if c.value == v {
			return true
		}
	}
	return false
}

func (q *Queue) Print() {
	if q.head == nil {
		fmt.Println("(empty)")
		return
	}
	for c := q.head; c != nil; c = c.next {
		fmt.Printf("%s ", c.value)
	}
	fmt.Println()
}

func (q *Queue) SaveTo(w io.Writer) error {
	bw := bufio.NewWriter(w)
	for c := q.head; c != nil; c = c.next {
		if _, err := fmt.Fprintln(bw, c.value); err != nil {
			return err
		}
	}
	return bw.Flush()
}

func (q *Queue) LoadFrom(r io.Reader) error {
	q.head, q.tail = nil, nil
	sc := bufio.NewScanner(r)
	for sc.Scan() {
		line := strings.TrimRight(sc.Text(), "\r")
		if line != "" {
			q.Push(line)
		}
	}
	return sc.Err()
}
