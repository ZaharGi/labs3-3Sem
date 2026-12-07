package stack
import (
	"bytes"
	"testing"
	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestStack_InitiallyEmpty(t *testing.T) {
	s := New()
	s.Print()
	assert.False(t, s.Pop())
	assert.False(t, s.Peek())
}

func TestStack_PushPopPeek(t *testing.T) {
	s := New()
	s.Push("a")
	s.Push("b")

	assert.True(t, s.Peek())
	assert.True(t, s.Pop())
	s.Print()
}

func TestStack_Search(t *testing.T) {
	s := New()
	s.Push("a")
	assert.True(t, s.Search("a"))
	assert.False(t, s.Search("z"))
}

func TestStack_SaveLoad(t *testing.T) {
	s := New()
	s.Push("a")
	s.Push("b")
	s.Push("c")

	var buf bytes.Buffer
	require.NoError(t, s.SaveTo(&buf))

	s2 := New()
	require.NoError(t, s2.LoadFrom(&buf))
	assert.True(t, s2.Search("a"))
	assert.True(t, s2.Search("c"))
}

func BenchmarkStack_PushPop(b *testing.B) {
	for _, n := range []int{1000, 10000} {
		b.Run(sizeName(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				s := New()
				for j := 0; j < n; j++ {
					s.Push("x")
				}
				for s.Pop() {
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
