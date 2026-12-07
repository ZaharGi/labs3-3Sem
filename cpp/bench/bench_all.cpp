#include <benchmark/benchmark.h>
#include <iostream>
#include <string>
#include "array.h"
#include "dlist.h"
#include "flist.h"
#include "hashset.h"
#include "queue.h"
#include "stack.h"
#include "tree.h"

static void BM_ArrayPushBack(benchmark::State& state) {
    for (auto _ : state) {
        MyArray a;
        for (int i = 0; i < state.range(0); ++i) a.pushBack("x");
        benchmark::DoNotOptimize(a);
    }
}
BENCHMARK(BM_ArrayPushBack)->Arg(1'000)->Arg(10'000)->Arg(100'000);

static void BM_ArrayPushAtFront(benchmark::State& state) {
    for (auto _ : state) {
        MyArray a;
        for (int i = 0; i < state.range(0); ++i) a.pushAt(0, "x");
        benchmark::DoNotOptimize(a);
    }
}
BENCHMARK(BM_ArrayPushAtFront)->Arg(1'000)->Arg(10'000);

static void BM_FListPushTail(benchmark::State& state) {
    for (auto _ : state) {
        ForwardList l;
        for (int i = 0; i < state.range(0); ++i)
            l.pushTail(std::to_string(i));
        benchmark::DoNotOptimize(l);
    }
}
BENCHMARK(BM_FListPushTail)->Arg(1'000)->Arg(10'000);

static void BM_FListPushHead(benchmark::State& state) {
    for (auto _ : state) {
        ForwardList l;
        for (int i = 0; i < state.range(0); ++i) l.pushHead("x");
        benchmark::DoNotOptimize(l);
    }
}
BENCHMARK(BM_FListPushHead)->Arg(1'000)->Arg(10'000);

static void BM_DListPushTail(benchmark::State& state) {
    for (auto _ : state) {
        DoublyList l;
        for (int i = 0; i < state.range(0); ++i) l.pushTail("x");
        benchmark::DoNotOptimize(l);
    }
}
BENCHMARK(BM_DListPushTail)->Arg(1'000)->Arg(10'000);

static void BM_StackPushPop(benchmark::State& state) {
    for (auto _ : state) {
        Stack s;
        for (int i = 0; i < state.range(0); ++i) s.push("x");
        std::cout.setstate(std::ios_base::failbit);
        while (s.pop()) {}
        std::cout.clear();
        
        benchmark::DoNotOptimize(s);
    }
}
BENCHMARK(BM_StackPushPop)->Arg(1'000)->Arg(10'000);

static void BM_QueuePushPop(benchmark::State& state) {
    for (auto _ : state) {
        Queue q;
        for (int i = 0; i < state.range(0); ++i) q.push("x");
        std::cout.setstate(std::ios_base::failbit);
        while (q.pop()) {}
        std::cout.clear();
        
        benchmark::DoNotOptimize(q);
    }
}
BENCHMARK(BM_QueuePushPop)->Arg(1'000)->Arg(10'000);

static void BM_TreeInsert(benchmark::State& state) {
    for (auto _ : state) {
        CompleteTree t;
        for (int i = 0; i < state.range(0); ++i)
            t.insert(std::to_string(i));
        benchmark::DoNotOptimize(t);
    }
}
BENCHMARK(BM_TreeInsert)->Arg(1'000)->Arg(10'000);

static void BM_TreeSearch(benchmark::State& state) {
    CompleteTree t;
    for (int i = 0; i < state.range(0); ++i) t.insert(std::to_string(i));
    for (auto _ : state) {
        for (int i = 0; i < state.range(0); ++i)
            benchmark::DoNotOptimize(t.search(std::to_string(i)));
    }
}
BENCHMARK(BM_TreeSearch)->Arg(1'000)->Arg(10'000);

static void BM_HashSetAdd(benchmark::State& state) {
    for (auto _ : state) {
        HashSet h;
        for (int i = 0; i < state.range(0); ++i)
            h.add("key" + std::to_string(i));
        benchmark::DoNotOptimize(h);
    }
}
BENCHMARK(BM_HashSetAdd)->Arg(1'000)->Arg(10'000)->Arg(100'000);

static void BM_HashSetAt(benchmark::State& state) {
    HashSet h;
    for (int i = 0; i < state.range(0); ++i) h.add("key" + std::to_string(i));
    for (auto _ : state) {
        for (int i = 0; i < state.range(0); ++i)
            benchmark::DoNotOptimize(h.at("key" + std::to_string(i)));
    }
}
BENCHMARK(BM_HashSetAt)->Arg(1'000)->Arg(10'000);
BENCHMARK_MAIN();
