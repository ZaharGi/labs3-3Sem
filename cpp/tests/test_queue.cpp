#include <gtest/gtest.h>
#include <sstream>
#include "queue.h"

TEST(Queue, InitiallyEmpty) {
    Queue q;
    testing::internal::CaptureStdout();
    q.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
    EXPECT_FALSE(q.pop());
}

TEST(Queue, PushPop) {
    Queue q;
    q.push("a");
    q.push("b");

    testing::internal::CaptureStdout();
    EXPECT_TRUE(q.pop());
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "a\n");

    testing::internal::CaptureStdout();
    q.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "b \n");
}

TEST(Queue, PopLastClearsTail) {
    Queue q;
    q.push("a");
    EXPECT_TRUE(q.pop());
    EXPECT_FALSE(q.pop());
    q.push("b");
    testing::internal::CaptureStdout();
    q.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "b \n");
}

TEST(Queue, Search) {
    Queue q;
    q.push("a");
    EXPECT_TRUE(q.search("a"));
    EXPECT_FALSE(q.search("z"));
}

TEST(Queue, SaveLoadRoundTrip) {
    Queue q;
    q.push("a");
    q.push("b");
    q.push("c");

    std::stringstream ss;
    q.saveTo(ss);

    Queue q2;
    q2.loadFrom(ss);
    testing::internal::CaptureStdout();
    q2.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "a b c \n");
}
