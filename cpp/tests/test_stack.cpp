#include <gtest/gtest.h>
#include <sstream>
#include "stack.h"

TEST(Stack, InitiallyEmpty) {
    Stack s;
    testing::internal::CaptureStdout();
    s.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
    EXPECT_FALSE(s.pop());
    EXPECT_FALSE(s.peek());
}

TEST(Stack, PushPopPeek) {
    Stack s;
    s.push("a");
    s.push("b");

    testing::internal::CaptureStdout();
    EXPECT_TRUE(s.peek());
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "b\n");

    testing::internal::CaptureStdout();
    EXPECT_TRUE(s.pop());
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "b\n");

    testing::internal::CaptureStdout();
    s.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "a \n");
}

TEST(Stack, Search) {
    Stack s;
    s.push("a");
    EXPECT_TRUE(s.search("a"));
    EXPECT_FALSE(s.search("z"));
}

TEST(Stack, SaveLoadRoundTrip) {
    Stack s;
    s.push("a");
    s.push("b");
    s.push("c");

    std::stringstream ss;
    s.saveTo(ss);

    Stack s2;
    s2.loadFrom(ss);
    testing::internal::CaptureStdout();
    s2.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "c b a \n");
}
