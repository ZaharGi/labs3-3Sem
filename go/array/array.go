package array
import (
	"bufio"
	"fmt"
	"io"
	"strings"
	"encoding/json"
	"os"
)

type MyArray struct {
	data  []string
	count int
}

func (a *MyArray) SaveJSON(filename string) error {
	temp := struct {
		Data  []string `json:"data"`
		Count int      `json:"count"`
	}{
		Data:  a.data[:a.count],
		Count: a.count,
	}
	bytes, err := json.MarshalIndent(temp, "", "  ")
	if err != nil { return err }
	return os.WriteFile(filename, bytes, 0644)
}

func (a *MyArray) LoadJSON(filename string) error {
	bytes, err := os.ReadFile(filename)
	if err != nil { return err }
	temp := struct {
		Data  []string `json:"data"`
		Count int      `json:"count"`
	}{}
	if err := json.Unmarshal(bytes, &temp); err != nil { return err }
	a.data = make([]string, len(temp.Data))
	copy(a.data, temp.Data)
	a.count = temp.Count
	return nil
}

func New() *MyArray {
	return &MyArray{data: make([]string, 1), count: 0}
}

func (a *MyArray) grow() {
	if a.count < len(a.data) {
		return
	}
	newCap := len(a.data) * 2
	if newCap == 0 {
		newCap = 1
	}
	nd := make([]string, newCap)
	copy(nd, a.data[:a.count])
	a.data = nd
}

func (a *MyArray) PushBack(v string) {
	a.grow()
	a.data[a.count] = v
	a.count++
}

func (a *MyArray) PushAt(idx int, v string) bool {
	if idx < 0 || idx > a.count {
		return false
	}
	a.grow()
	for i := a.count; i > idx; i-- {
		a.data[i] = a.data[i-1]
	}
	a.data[idx] = v
	a.count++
	return true
}

func (a *MyArray) Del(idx int) bool {
	if idx < 0 || idx >= a.count {
		return false
	}
	for i := idx; i+1 < a.count; i++ {
		a.data[i] = a.data[i+1]
	}
	a.count--
	return true
}

func (a *MyArray) Get(idx int) bool {
	if idx < 0 || idx >= a.count {
		return false
	}
	fmt.Println(a.data[idx])
	return true
}

func (a *MyArray) Set(idx int, v string) bool {
	if idx < 0 || idx >= a.count {
		return false
	}
	a.data[idx] = v
	return true
}

func (a *MyArray) Size() int { return a.count }

func (a *MyArray) Print() {
	if a.count == 0 {
		fmt.Println("(empty)")
		return
	}
	for i := 0; i < a.count; i++ {
		fmt.Printf("%d: %s\n", i, a.data[i])
	}
}

func (a *MyArray) SaveTo(w io.Writer) error {
	bw := bufio.NewWriter(w)
	for i := 0; i < a.count; i++ {
		if _, err := fmt.Fprintln(bw, a.data[i]); err != nil {
			return err
		}
	}
	return bw.Flush()
}

func (a *MyArray) LoadFrom(r io.Reader) error {
	a.count = 0
	sc := bufio.NewScanner(r)
	for sc.Scan() {
		line := strings.TrimRight(sc.Text(), "\r")
		if line != "" {
			a.PushBack(line)
		}
	}
	return sc.Err()
}
