package array
import (
	"bytes"
	"testing"
	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestMyArray_InitiallyEmpty(t *testing.T) {
	a := New()
	assert.Equal(t, 0, a.Size())
}

func TestMyArray_PushBack(t *testing.T) {
	a := New()
	a.PushBack("x")
	a.PushBack("y")
	assert.Equal(t, 2, a.Size())
}

func TestMyArray_PushAt(t *testing.T) {
	a := New()
	assert.False(t, a.PushAt(1, "x")) // idx > count

	a.PushBack("a")
	a.PushBack("c")
	require.True(t, a.PushAt(1, "b"))
	assert.Equal(t, 3, a.Size())
	assert.False(t, a.PushAt(10, "x"))
	require.True(t, a.PushAt(3, "d")) // idx == count — разрешено
}

func TestMyArray_Del(t *testing.T) {
	a := New()
	assert.False(t, a.Del(0))
	a.PushBack("a")
	a.PushBack("b")
	assert.True(t, a.Del(0))
	assert.Equal(t, 1, a.Size())
	assert.False(t, a.Del(1))
}

func TestMyArray_GetSet(t *testing.T) {
	a := New()
	a.PushBack("old")
	assert.True(t, a.Set(0, "new"))
	assert.False(t, a.Set(5, "x"))
	assert.False(t, a.Get(5))
	assert.True(t, a.Get(0))
}

func TestMyArray_Print(t *testing.T) {
	a := New()
	a.Print() // пустой — просто не падает

	a.PushBack("one")
	a.PushBack("two")
	a.Print()
}

func TestMyArray_SaveLoad(t *testing.T) {
	a := New()
	a.PushBack("one")
	a.PushBack("two")

	var buf bytes.Buffer
	require.NoError(t, a.SaveTo(&buf))

	b := New()
	require.NoError(t, b.LoadFrom(&buf))
	assert.Equal(t, 2, b.Size())
}

func TestMyArray_LoadFromEmptyLines(t *testing.T) {
	a := New()
	require.NoError(t, a.LoadFrom(bytes.NewBufferString("a\n\nb\n")))
	assert.Equal(t, 2, a.Size())
}

func BenchmarkMyArray_PushBack(b *testing.B) {
	for _, n := range []int{1000, 10000, 100000} {
		b.Run(sizeName(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				a := New()
				for j := 0; j < n; j++ {
					a.PushBack("x")
				}
			}
		})
	}
}

func BenchmarkMyArray_PushAtFront(b *testing.B) {
	for _, n := range []int{1000, 10000} {
		b.Run(sizeName(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				a := New()
				for j := 0; j < n; j++ {
					a.PushAt(0, "x")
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
