package flist
import (
	"bytes"
	"testing"
	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestForwardList_InitiallyEmpty(t *testing.T) {
	l := New()
	l.Print()
	l.PrintReverse()
}

func TestForwardList_PushHeadTail(t *testing.T) {
	l := New()
	l.PushHead("a")
	l.PushTail("b")
	l.Print()
}

func TestForwardList_PushAfterBefore(t *testing.T) {
	l := New()
	l.PushTail("a")
	l.PushTail("c")
	assert.True(t, l.PushAfter("a", "b"))
	assert.True(t, l.PushBefore("a", "z"))
	assert.False(t, l.PushAfter("nope", "x"))
	assert.False(t, l.PushBefore("nope", "x"))
}

func TestForwardList_PushBeforeHead(t *testing.T) {
	l := New()
	l.PushTail("a")
	assert.True(t, l.PushBefore("a", "z"))
}

func TestForwardList_PushBeforeEmpty(t *testing.T) {
	l := New()
	assert.False(t, l.PushBefore("a", "z"))
}

func TestForwardList_DelHeadTail(t *testing.T) {
	l := New()
	assert.False(t, l.DelHead())
	assert.False(t, l.DelTail())

	l.PushTail("a")
	assert.True(t, l.DelTail())
	assert.False(t, l.DelTail())

	l.PushTail("a")
	l.PushTail("b")
	assert.True(t, l.DelHead())
}

func TestForwardList_DelAfterBefore(t *testing.T) {
	l := New()
	l.PushTail("a")
	l.PushTail("b")
	l.PushTail("c")

	assert.True(t, l.DelAfter("a"))
	assert.True(t, l.DelBefore("c"))
	assert.False(t, l.DelAfter("nope"))
	assert.False(t, l.DelBefore("nope"))
}

func TestForwardList_DelBeforeHeadBranch(t *testing.T) {
	l := New()
	l.PushTail("a")
	l.PushTail("b")
	assert.True(t, l.DelBefore("b"))
}

func TestForwardList_DelValue(t *testing.T) {
	l := New()
	assert.False(t, l.DelValue("x"))

	l.PushTail("a")
	l.PushTail("b")
	l.PushTail("c")

	assert.True(t, l.DelValue("a"))
	assert.True(t, l.DelValue("c"))
	assert.True(t, l.DelValue("b"))
	assert.False(t, l.DelValue("b"))
}

func TestForwardList_SearchReverse(t *testing.T) {
	l := New()
	l.PushTail("a")
	l.PushTail("b")
	assert.True(t, l.Search("a"))
	assert.False(t, l.Search("z"))
	l.PrintReverse()
}

func TestForwardList_SaveLoad(t *testing.T) {
	l := New()
	l.PushTail("a")
	l.PushTail("b")

	var buf bytes.Buffer
	require.NoError(t, l.SaveTo(&buf))

	l2 := New()
	require.NoError(t, l2.LoadFrom(&buf))
	assert.True(t, l2.Search("a"))
	assert.True(t, l2.Search("b"))
}

func BenchmarkForwardList_PushTail(b *testing.B) {
	for _, n := range []int{1000, 10000} {
		b.Run(sizeName(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				l := New()
				for j := 0; j < n; j++ {
					l.PushTail("x")
				}
			}
		})
	}
}

func BenchmarkForwardList_PushHead(b *testing.B) {
	for _, n := range []int{1000, 10000} {
		b.Run(sizeName(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				l := New()
				for j := 0; j < n; j++ {
					l.PushHead("x")
				}
			}
		})
	}
}

func TestForwardList_PushBeforeMiddle(t *testing.T) {
	l := New()
	l.PushTail("a")
	l.PushTail("c")
	assert.True(t, l.PushBefore("c", "b"))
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
