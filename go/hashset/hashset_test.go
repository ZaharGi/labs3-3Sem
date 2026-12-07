package hashset
import (
	"bytes"
	"testing"
	"github.com/stretchr/testify/assert"
	"github.com/stretchr/testify/require"
)

func TestHashSet_InitiallyEmpty(t *testing.T) {
	h := New(16)
	assert.Equal(t, 0, h.Size())
	assert.Equal(t, 16, h.Capacity())
	assert.False(t, h.At("x"))
	h.Print()
}

func TestHashSet_AddAndAt(t *testing.T) {
	h := New(16)
	h.Add("a")
	h.Add("b")
	assert.Equal(t, 2, h.Size())
	assert.True(t, h.At("a"))
	assert.True(t, h.At("b"))
	assert.False(t, h.At("c"))
}

func TestHashSet_AddDuplicateIgnored(t *testing.T) {
	h := New(16)
	h.Add("a")
	h.Add("a")
	assert.Equal(t, 1, h.Size())
}

func TestHashSet_DelAllBranches(t *testing.T) {
	h := New(16)
	assert.False(t, h.Del("x"))

	h.Add("a")
	h.Add("b")
	h.Add("c")
	assert.True(t, h.Del("a"))
	assert.True(t, h.Del("b"))
	assert.True(t, h.Del("c"))
	assert.False(t, h.Del("c"))
	assert.Equal(t, 0, h.Size())
}

func TestHashSet_RehashTriggers(t *testing.T) {
	h := New(2)
	h.Add("a")
	h.Add("b")
	h.Add("c")
	assert.True(t, h.At("a"))
	assert.True(t, h.At("b"))
	assert.True(t, h.At("c"))
	assert.GreaterOrEqual(t, h.Capacity(), 4)
}

func TestHashSet_MaxChainAndNonEmpty(t *testing.T) {
	h := New(16)
	assert.Equal(t, 0, h.MaxChainLength())
	assert.Equal(t, 0, h.NonEmptyBuckets())

	h.Add("a")
	h.Add("b")
	assert.GreaterOrEqual(t, h.MaxChainLength(), 1)
	assert.GreaterOrEqual(t, h.NonEmptyBuckets(), 1)
}

func TestHashSet_SaveLoad(t *testing.T) {
	h := New(16)
	h.Add("a")
	h.Add("b")
	h.Add("c")

	var buf bytes.Buffer
	require.NoError(t, h.SaveTo(&buf))

	h2 := New(16)
	require.NoError(t, h2.LoadFrom(&buf))
	assert.Equal(t, 3, h2.Size())
	assert.True(t, h2.At("a"))
	assert.True(t, h2.At("c"))
}

func TestHashSet_PrintNonEmpty(t *testing.T) {
	h := New(16)
	h.Add("only")
	h.Print()
}

func TestHashSet_NewSmallCap(t *testing.T) {
	// initialCap < 2 -> 2, затем округление до степени двойки
	h := New(0)
	assert.GreaterOrEqual(t, h.Capacity(), 2)
}

func BenchmarkHashSet_Add(b *testing.B) {
	for _, n := range []int{1000, 10000, 100000} {
		b.Run(sizeName(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				h := New(16)
				for j := 0; j < n; j++ {
					h.Add("key" + itoa(j))
				}
			}
		})
	}
}

func BenchmarkHashSet_At(b *testing.B) {
	for _, n := range []int{1000, 10000} {
		h := New(16)
		for j := 0; j < n; j++ {
			h.Add("key" + itoa(j))
		}
		b.Run(sizeName(n), func(b *testing.B) {
			for i := 0; i < b.N; i++ {
				h.At("key" + itoa(i%n))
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

func itoa(n int) string {
	if n == 0 {
		return "0"
	}
	var b [20]byte
	i := len(b)
	for n > 0 {
		i--
		b[i] = byte('0' + n%10)
		n /= 10
	}
	return string(b[i:])
}
