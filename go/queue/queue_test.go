package queue
import (
	"bytes"
	"testing"
	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestQueue_InitiallyEmpty(t *testing.T) {
	q := New()
	q.Print()
	assert.False(t, q.Pop())
}

func TestQueue_PushPop(t *testing.T) {
	q := New()
	q.Push("a")
	q.Push("b")
	assert.True(t, q.Pop())
	q.Print()
}

func TestQueue_PopLastClearsTail(t *testing.T) {
	q := New()
	q.Push("a")
	assert.True(t, q.Pop())
	assert.False(t, q.Pop())
	q.Push("b")
	q.Print()
}

func TestQueue_Search(t *testing.T) {
	q := New()
	q.Push("a")
	assert.True(t, q.Search("a"))
	assert.False(t, q.Search("z"))
}

func TestQueue_SaveLoad(t *testing.T) {
	q := New()
	q.Push("a")
	q.Push("b")
	q.Push("c")

	var buf bytes.Buffer
	require.NoError(t, q.SaveTo(&buf))

	q2 := New()
	require.NoError(t, q2.LoadFrom(&buf))
	assert.True(t, q2.Search("a"))
	assert.True(t, q2.Search("c"))
}

func BenchmarkQueue_PushPop(b *testing.B) {
	for _, n := range []int{1000, 10000} {
		b.Run(sizeName(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				q := New()
				for j := 0; j < n; j++ {
					q.Push("x")
				}
				for q.Pop() {
				}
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
