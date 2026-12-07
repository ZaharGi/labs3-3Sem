package hashset
import (
	"bufio"
	"fmt"
	"io"
	"strings"
	"encoding/json"
	"os"
)

type node struct {
	key  string
	next *node
}

type bucket struct {
	head *node
}

type HashSet struct {
	table []bucket
	cap   uint64
	count int
}

func (h *HashSet) SaveJSON(filename string) error {
	var temp []string
	for i := uint64(0); i < h.cap; i++ {
		for c := h.table[i].head; c != nil; c = c.next {
			temp = append(temp, c.key)
		}
	}
	bytes, err := json.MarshalIndent(temp, "", "  ")
	if err != nil { return err }
	return os.WriteFile(filename, bytes, 0644)
}

func (h *HashSet) LoadJSON(filename string) error {
	bytes, err := os.ReadFile(filename)
	if err != nil { return err }
	var temp []string
	if err := json.Unmarshal(bytes, &temp); err != nil { return err }
	for i := uint64(0); i < h.cap; i++ { h.table[i].head = nil }
	h.count = 0
	for _, v := range temp { h.Add(v) }
	return nil
}

func New(initialCap int) *HashSet {
	if initialCap < 2 {
		initialCap = 2
	}
	p := uint64(1)
	for p < uint64(initialCap) {
		p <<= 1
	}
	return &HashSet{table: make([]bucket, p), cap: p}
}

func (h *HashSet) hash(s string) uint64 {
	var x uint64 = 14695981039346656037
	for i := 0; i < len(s); i++ {
		x ^= uint64(s[i])
		x *= 1099511628211
	}
	return x & (h.cap - 1)
}

func (h *HashSet) rehash() {
	old := h.table
	oldCap := h.cap
	h.cap *= 2
	h.table = make([]bucket, h.cap)
	h.count = 0
	for i := uint64(0); i < oldCap; i++ {
		for c := old[i].head; c != nil; c = c.next {
			h.Add(c.key)
		}
	}
}

func (h *HashSet) Add(k string) {
	if h.At(k) {
		return
	}
	idx := h.hash(k)
	n := &node{key: k, next: h.table[idx].head}
	h.table[idx].head = n
	h.count++
	if uint64(h.count)*4 > h.cap*3 {
		h.rehash()
	}
}

func (h *HashSet) At(k string) bool {
	idx := h.hash(k)
	for c := h.table[idx].head; c != nil; c = c.next {
		if c.key == k {
			return true
		}
	}
	return false
}

func (h *HashSet) Del(k string) bool {
	idx := h.hash(k)
	var prev *node
	for c := h.table[idx].head; c != nil; c = c.next {
		if c.key == k {
			if prev != nil {
				prev.next = c.next
			} else {
				h.table[idx].head = c.next
			}
			h.count--
			return true
		}
		prev = c
	}
	return false
}

func (h *HashSet) Size() int     { return h.count }
func (h *HashSet) Capacity() int { return int(h.cap) }

func (h *HashSet) MaxChainLength() int {
	mx := 0
	for i := uint64(0); i < h.cap; i++ {
		ln := 0
		for c := h.table[i].head; c != nil; c = c.next {
			ln++
		}
		if ln > mx {
			mx = ln
		}
	}
	return mx
}

func (h *HashSet) NonEmptyBuckets() int {
	cnt := 0
	for i := uint64(0); i < h.cap; i++ {
		if h.table[i].head != nil {
			cnt++
		}
	}
	return cnt
}

func (h *HashSet) Print() {
	any := false
	for i := uint64(0); i < h.cap; i++ {
		for c := h.table[i].head; c != nil; c = c.next {
			fmt.Println(c.key)
			any = true
		}
	}
	if !any {
		fmt.Println("(empty)")
	}
}

func (h *HashSet) SaveTo(w io.Writer) error {
	bw := bufio.NewWriter(w)
	for i := uint64(0); i < h.cap; i++ {
		for c := h.table[i].head; c != nil; c = c.next {
			if _, err := fmt.Fprintln(bw, c.key); err != nil {
				return err
			}
		}
	}
	return bw.Flush()
}

func (h *HashSet) LoadFrom(r io.Reader) error {
	for i := uint64(0); i < h.cap; i++ {
		h.table[i].head = nil
	}
	h.count = 0
	sc := bufio.NewScanner(r)
	for sc.Scan() {
		line := strings.TrimRight(sc.Text(), "\r")
		if line != "" {
			h.Add(line)
		}
	}
	return sc.Err()
}
