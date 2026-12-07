#include <gtest/gtest.h>
#include <sstream>
#include <string>
#include "array.h"

TEST(MyArray, InitiallyEmpty) {
    MyArray a;
    EXPECT_EQ(a.size(), 0u);
}

TEST(MyArray, PushBackIncreasesSize) {
    MyArray a;
    a.pushBack("x");
    a.pushBack("y");
    EXPECT_EQ(a.size(), 2u);
}

TEST(MyArray, PushAtInsertsInMiddle) {
    MyArray a;
    a.pushBack("a");
    a.pushBack("c");
    EXPECT_TRUE(a.pushAt(1, "b"));
    EXPECT_EQ(a.size(), 3u);

    testing::internal::CaptureStdout();
    a.get(0); EXPECT_EQ(testing::internal::GetCapturedStdout(), "a\n");
    testing::internal::CaptureStdout();
    a.get(1); EXPECT_EQ(testing::internal::GetCapturedStdout(), "b\n");
    testing::internal::CaptureStdout();
    a.get(2); EXPECT_EQ(testing::internal::GetCapturedStdout(), "c\n");
}

TEST(MyArray, PushAtOutOfRangeFails) {
    MyArray a;
    EXPECT_FALSE(a.pushAt(1, "x"));
    a.pushBack("a");
    EXPECT_FALSE(a.pushAt(5, "x"));
    EXPECT_TRUE(a.pushAt(1, "b"));
}

TEST(MyArray, DelRemovesElement) {
    MyArray a;
    a.pushBack("a");
    a.pushBack("b");
    EXPECT_TRUE(a.del(0));
    EXPECT_EQ(a.size(), 1u);
    testing::internal::CaptureStdout();
    a.get(0); EXPECT_EQ(testing::internal::GetCapturedStdout(), "b\n");
}

TEST(MyArray, DelOutOfRangeFails) {
    MyArray a;
    EXPECT_FALSE(a.del(0));
    a.pushBack("a");
    EXPECT_FALSE(a.del(1));
}

TEST(MyArray, SetAndGet) {
    MyArray a;
    a.pushBack("old");
    EXPECT_TRUE(a.set(0, "new"));
    EXPECT_FALSE(a.set(5, "x"));
    EXPECT_FALSE(a.get(5));

    testing::internal::CaptureStdout();
    EXPECT_TRUE(a.get(0));
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "new\n");
}

TEST(MyArray, PrintEmpty) {
    MyArray a;
    testing::internal::CaptureStdout();
    a.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
}

TEST(MyArray, PrintNonEmpty) {
    MyArray a;
    a.pushBack("one");
    a.pushBack("two");
    testing::internal::CaptureStdout();
    a.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "0: one\n1: two\n");
}

TEST(MyArray, SaveLoadRoundTrip) {
    MyArray a;
    a.pushBack("one");
    a.pushBack("two");

    std::stringstream ss;
    a.saveTo(ss);

    MyArray b;
    b.loadFrom(ss);
    EXPECT_EQ(b.size(), 2u);

    testing::internal::CaptureStdout();
    b.get(0); EXPECT_EQ(testing::internal::GetCapturedStdout(), "one\n");
    testing::internal::CaptureStdout();
    b.get(1); EXPECT_EQ(testing::internal::GetCapturedStdout(), "two\n");
}

TEST(MyArray, MoveConstructor) {
    MyArray a;
    a.pushBack("x");
    MyArray b(std::move(a));
    EXPECT_EQ(b.size(), 1u);
    EXPECT_EQ(a.size(), 0u);
}

TEST(MyArray, MoveAssignment) {
    MyArray a;
    a.pushBack("x");
    MyArray b;
    b.pushBack("y");
    b = std::move(a);
    EXPECT_EQ(b.size(), 1u);
    EXPECT_EQ(a.size(), 0u);
}
