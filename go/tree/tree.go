package tree
import (
	"bufio"
	"fmt"
	"io"
	"strings"
	"encoding/json"
	"os"
)

type TreeNode struct {
	Value       string
	Left, Right *TreeNode
}

type CompleteTree struct {
	root  *TreeNode
	count int
}

func (t *CompleteTree) SaveJSON(filename string) error {
	var temp []string
	if t.root != nil {
		q := []*TreeNode{t.root}
		for len(q) > 0 {
			cur := q[0]
			q = q[1:]
			temp = append(temp, cur.Value)
			if cur.Left != nil { q = append(q, cur.Left) }
			if cur.Right != nil { q = append(q, cur.Right) }
		}
	}
	bytes, err := json.MarshalIndent(temp, "", "  ")
	if err != nil { return err }
	return os.WriteFile(filename, bytes, 0644)
}

func (t *CompleteTree) LoadJSON(filename string) error {
	bytes, err := os.ReadFile(filename)
	if err != nil { return err }
	var temp []string
	if err := json.Unmarshal(bytes, &temp); err != nil { return err }
	t.root = nil
	t.count = 0
	for _, v := range temp { t.Insert(v) }
	return nil
}

func New() *CompleteTree { return &CompleteTree{} }

func (t *CompleteTree) Insert(v string) {
	newNode := &TreeNode{Value: v}
	if t.root == nil {
		t.root = newNode
		t.count++
		return
	}
	q := []*TreeNode{t.root}
	for len(q) > 0 {
		cur := q[0]
		q = q[1:]
		if cur.Left == nil {
			cur.Left = newNode
			t.count++
			return
		}
		q = append(q, cur.Left)
		if cur.Right == nil {
			cur.Right = newNode
			t.count++
			return
		}
		q = append(q, cur.Right)
	}
}

func (t *CompleteTree) Remove(v string) bool {
	if t.root == nil {
		return false
	}
	var target, lastNode, lastParent *TreeNode
	q := []*TreeNode{t.root}
	for len(q) > 0 {
		cur := q[0]
		q = q[1:]
		if cur.Value == v && target == nil {
			target = cur
		}
		if cur.Left != nil {
			lastParent = cur
			lastNode = cur.Left
			q = append(q, cur.Left)
		}
		if cur.Right != nil {
			lastParent = cur
			lastNode = cur.Right
			q = append(q, cur.Right)
		}
	}
	if target == nil {
		return false
	}
	if t.count == 1 {
		t.root = nil
		t.count--
		return true
	}
	if target != lastNode {
		target.Value = lastNode.Value
	}
	if lastParent.Left == lastNode {
		lastParent.Left = nil
	} else {
		lastParent.Right = nil
	}
	t.count--
	return true
}

func (t *CompleteTree) Search(v string) bool {
	if t.root == nil {
		return false
	}
	q := []*TreeNode{t.root}
	for len(q) > 0 {
		cur := q[0]
		q = q[1:]
		if cur.Value == v {
			return true
		}
		if cur.Left != nil {
			q = append(q, cur.Left)
		}
		if cur.Right != nil {
			q = append(q, cur.Right)
		}
	}
	return false
}

func (t *CompleteTree) IsComplete() bool {
	if t.root == nil {
		return true
	}
	q := []*TreeNode{t.root}
	sawNull := false
	for len(q) > 0 {
		cur := q[0]
		q = q[1:]
		if cur == nil {
			sawNull = true
			continue
		}
		if sawNull {
			return false
		}
		q = append(q, cur.Left, cur.Right)
	}
	return true
}

func (t *CompleteTree) SetNull(idx int) {
	if idx < 0 || t.root == nil {
		return
	}
	q := []*TreeNode{t.root}
	i := 0
	for len(q) > 0 {
		cur := q[0]
		q = q[1:]
		if i == idx {
			cur.Value = ""
			return
		}
		if cur.Left != nil {
			q = append(q, cur.Left)
		}
		if cur.Right != nil {
			q = append(q, cur.Right)
		}
		i++
	}
}

func (t *CompleteTree) inOrder(n *TreeNode) {
	if n == nil {
		return
	}
	t.inOrder(n.Left)
	if n.Value != "" {
		fmt.Printf("%s ", n.Value)
	}
	t.inOrder(n.Right)
}

func (t *CompleteTree) preOrder(n *TreeNode) {
	if n == nil {
		return
	}
	if n.Value != "" {
		fmt.Printf("%s ", n.Value)
	}
	t.preOrder(n.Left)
	t.preOrder(n.Right)
}

func (t *CompleteTree) postOrder(n *TreeNode) {
	if n == nil {
		return
	}
	t.postOrder(n.Left)
	t.postOrder(n.Right)
	if n.Value != "" {
		fmt.Printf("%s ", n.Value)
	}
}

func (t *CompleteTree) PrintInOrder() {
	if t.root == nil {
		fmt.Println("(empty)")
		return
	}
	t.inOrder(t.root)
	fmt.Println()
}

func (t *CompleteTree) PrintPreOrder() {
	if t.root == nil {
		fmt.Println("(empty)")
		return
	}
	t.preOrder(t.root)
	fmt.Println()
}

func (t *CompleteTree) PrintPostOrder() {
	if t.root == nil {
		fmt.Println("(empty)")
		return
	}
	t.postOrder(t.root)
	fmt.Println()
}

func (t *CompleteTree) PrintLevelOrder() {
	if t.root == nil {
		fmt.Println("(empty)")
		return
	}
	q := []*TreeNode{t.root}
	for len(q) > 0 {
		cur := q[0]
		q = q[1:]
		if cur.Value == "" {
			fmt.Print("  ")
		} else {
			fmt.Printf("%s ", cur.Value)
		}
		if cur.Left != nil {
			q = append(q, cur.Left)
		}
		if cur.Right != nil {
			q = append(q, cur.Right)
		}
	}
	fmt.Println()
}

func (t *CompleteTree) SaveTo(w io.Writer) error {
	if t.root == nil {
		return nil
	}
	bw := bufio.NewWriter(w)
	q := []*TreeNode{t.root}
	for len(q) > 0 {
		cur := q[0]
		q = q[1:]
		if _, err := fmt.Fprintln(bw, cur.Value); err != nil {
			return err
		}
		if cur.Left != nil {
			q = append(q, cur.Left)
		}
		if cur.Right != nil {
			q = append(q, cur.Right)
		}
	}
	return bw.Flush()
}

func (t *CompleteTree) LoadFrom(r io.Reader) error {
	t.root = nil
	t.count = 0
	sc := bufio.NewScanner(r)
	for sc.Scan() {
		t.Insert(strings.TrimRight(sc.Text(), "\r"))
	}
	return sc.Err()
}
