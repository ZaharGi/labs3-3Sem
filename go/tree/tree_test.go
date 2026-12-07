package tree
import (
	"bytes"
	"testing"
	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestCompleteTree_InitiallyEmpty(t *testing.T) {
	tr := New()
	tr.PrintLevelOrder()
	assert.True(t, tr.IsComplete())
	assert.False(t, tr.Search("x"))
	assert.False(t, tr.Remove("x"))
}

func TestCompleteTree_InsertTraversals(t *testing.T) {
	tr := New()
	for _, v := range []string{"A", "B", "C", "D", "E"} {
		tr.Insert(v)
	}
	tr.PrintLevelOrder()
	tr.PrintInOrder()
	tr.PrintPreOrder()
	tr.PrintPostOrder()
}

func TestCompleteTree_Search(t *testing.T) {
	tr := New()
	tr.Insert("A")
	tr.Insert("B")
	assert.True(t, tr.Search("A"))
	assert.True(t, tr.Search("B"))
	assert.False(t, tr.Search("Z"))
}

func TestCompleteTree_RemoveSingle(t *testing.T) {
	tr := New()
	tr.Insert("A")
	assert.True(t, tr.Remove("A"))
	tr.PrintLevelOrder()
}

func TestCompleteTree_RemoveTargetIsLast(t *testing.T) {
	tr := New()
	tr.Insert("A")
	tr.Insert("B")
	tr.Insert("C")
	assert.True(t, tr.Remove("C"))
}

func TestCompleteTree_RemoveMiddleReplacesWithLast(t *testing.T) {
	tr := New()
	tr.Insert("A")
	tr.Insert("B")
	tr.Insert("C")
	assert.True(t, tr.Remove("B"))
	assert.True(t, tr.Search("C"))
}

func TestCompleteTree_RemoveLeftLastBranch(t *testing.T) {
	tr := New()
	tr.Insert("A")
	tr.Insert("B")
	assert.True(t, tr.Remove("B"))
}

func TestCompleteTree_SetNull(t *testing.T) {
	tr := New()
	tr.Insert("A")
	tr.Insert("B")
	tr.SetNull(0)
	tr.SetNull(99)

	empty := New()
	empty.SetNull(-1)
	tr.PrintLevelOrder()
}

func TestCompleteTree_IsCompleteAfterSetNull(t *testing.T) {
	tr := New()
	tr.Insert("A")
	tr.Insert("B")
	tr.Insert("C")
	assert.True(t, tr.IsComplete())
	tr.SetNull(0)
	assert.True(t, tr.IsComplete())
}

func TestCompleteTree_SaveLoad(t *testing.T) {
	tr := New()
	tr.Insert("A")
	tr.Insert("B")
	tr.Insert("C")

	var buf bytes.Buffer
	require.NoError(t, tr.SaveTo(&buf))

	tr2 := New()
	require.NoError(t, tr2.LoadFrom(&buf))
	assert.True(t, tr2.Search("A"))
	assert.True(t, tr2.Search("C"))
}

func BenchmarkCompleteTree_Insert(b *testing.B) {
	for _, n := range []int{1000, 10000} {
		b.Run(sizeName(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				tr := New()
				for j := 0; j < n; j++ {
					tr.Insert("x")
				}
			}
		})
	}
}

func BenchmarkCompleteTree_Search(b *testing.B) {
	for _, n := range []int{1000, 10000} {
		tr := New()
		for j := 0; j < n; j++ {
			tr.Insert("x")
		}
		b.Run(sizeName(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				tr.Search("x")
			}
		})
	}
}

func sizeName(n int) string {
	switch n {
	case 1000:
		return "1k"
	case 10000:
		return "10k"
	default:
		return "100k"
	}
}
