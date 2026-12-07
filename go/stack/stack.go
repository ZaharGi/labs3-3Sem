package stack
import (
	"bufio"
	"fmt"
	"io"
	"strings"
	"encoding/json"
	"os"
)

type sNode struct {
	value string
	next  *sNode
}

type Stack struct {
	head *sNode
}

func (s *Stack) SaveJSON(filename string) error {
	var temp []string
	for c := s.head; c != nil; c = c.next { temp = append(temp, c.value) }
	bytes, err := json.MarshalIndent(temp, "", "  ")
	if err != nil { return err }
	return os.WriteFile(filename, bytes, 0644)
}

func (s *Stack) LoadJSON(filename string) error {
	bytes, err := os.ReadFile(filename)
	if err != nil { return err }
	var temp []string
	if err := json.Unmarshal(bytes, &temp); err != nil { return err }
	s.head = nil
	// Восстанавливаем стек снизу вверх
	for i := len(temp) - 1; i >= 0; i-- { s.Push(temp[i]) }
	return nil
}

func New() *Stack { return &Stack{} }

func (s *Stack) Push(v string) {
	s.head = &sNode{value: v, next: s.head}
}

func (s *Stack) Pop() bool {
	if s.head == nil {
		return false
	}
	fmt.Println(s.head.value)
	s.head = s.head.next
	return true
}

func (s *Stack) Peek() bool {
	if s.head == nil {
		return false
	}
	fmt.Println(s.head.value)
	return true
}

func (s *Stack) Search(v string) bool {
	for c := s.head; c != nil; c = c.next {
		if c.value == v {
			return true
		}
	}
	return false
}

func (s *Stack) Print() {
	if s.head == nil {
		fmt.Println("(empty)")
		return
	}
	for c := s.head; c != nil; c = c.next {
		fmt.Printf("%s ", c.value)
	}
	fmt.Println()
}

func (s *Stack) SaveTo(w io.Writer) error {
	buf := []string{}
	for c := s.head; c != nil; c = c.next {
		buf = append(buf, c.value)
	}
	bw := bufio.NewWriter(w)
	for i := len(buf) - 1; i >= 0; i-- {
		if _, err := fmt.Fprintln(bw, buf[i]); err != nil {
			return err
		}
	}
	return bw.Flush()
}

func (s *Stack) LoadFrom(r io.Reader) error {
	s.head = nil
	sc := bufio.NewScanner(r)
	for sc.Scan() {
		line := strings.TrimRight(sc.Text(), "\r")
		if line != "" {
			s.Push(line)
		}
	}
	return sc.Err()
}
