#include <gtest/gtest.h>
#include <sstream>
#include "dlist.h"

TEST(DoublyList, InitiallyEmpty) {
    DoublyList l;
    testing::internal::CaptureStdout();
    l.printForward();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
    testing::internal::CaptureStdout();
    l.printReverse();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
}

TEST(DoublyList, PushHeadTail) {
    DoublyList l;
    l.pushHead("a");
    l.pushTail("b");
    testing::internal::CaptureStdout();
    l.printForward();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "a b \n");
    testing::internal::CaptureStdout();
    l.printReverse();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "b a \n");
}

TEST(DoublyList, PushAfterBefore) {
    DoublyList l;
    l.pushTail("a");
    l.pushTail("c");
    EXPECT_TRUE(l.pushAfter("a", "b"));
    EXPECT_TRUE(l.pushBefore("a", "z"));
    EXPECT_FALSE(l.pushAfter("nope", "x"));
    EXPECT_FALSE(l.pushBefore("nope", "x"));
    testing::internal::CaptureStdout();
    l.printForward();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "z a b c \n");
}

TEST(DoublyList, PushBeforeHeadBranch) {
    DoublyList l;
    l.pushTail("a");
    EXPECT_TRUE(l.pushBefore("a", "z"));
    testing::internal::CaptureStdout();
    l.printForward();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "z a \n");
}

TEST(DoublyList, DelHeadTail) {
    DoublyList l;
    EXPECT_FALSE(l.delHead());
    EXPECT_FALSE(l.delTail());

    l.pushTail("a");
    EXPECT_TRUE(l.delTail());
    EXPECT_FALSE(l.delTail());

    l.pushTail("a");
    l.pushTail("b");
    EXPECT_TRUE(l.delHead());
    testing::internal::CaptureStdout();
    l.printForward();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "b \n");
}

TEST(DoublyList, DelValueAllBranches) {
    DoublyList l;
    EXPECT_FALSE(l.delValue("x"));

    l.pushTail("a");
    l.pushTail("b");
    l.pushTail("c");
    EXPECT_TRUE(l.delValue("a")); 
    EXPECT_TRUE(l.delValue("c"));  
    EXPECT_TRUE(l.delValue("b")); 
    EXPECT_FALSE(l.delValue("b"));
}

TEST(DoublyList, DelAfterBefore) {
    DoublyList l;
    l.pushTail("a");
    l.pushTail("b");
    l.pushTail("c");

    EXPECT_TRUE(l.delAfter("a")); 
    EXPECT_TRUE(l.delBefore("c")); 
    EXPECT_FALSE(l.delAfter("nope"));
    EXPECT_FALSE(l.delBefore("nope"));

    testing::internal::CaptureStdout();
    l.printForward();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "c \n");
}

TEST(DoublyList, DelAfterTailBranch) {
    DoublyList l;
    l.pushTail("a");
    l.pushTail("b");
    EXPECT_TRUE(l.delAfter("a")); 
    testing::internal::CaptureStdout();
    l.printForward();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "a \n");
    testing::internal::CaptureStdout();
    l.printReverse();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "a \n");
}

TEST(DoublyList, Search) {
    DoublyList l;
    l.pushTail("a");
    EXPECT_TRUE(l.search("a"));
    EXPECT_FALSE(l.search("z"));
}

TEST(DoublyList, SaveLoadRoundTrip) {
    DoublyList l;
    l.pushTail("a");
    l.pushTail("b");

    std::stringstream ss;
    l.saveTo(ss);

    DoublyList l2;
    l2.loadFrom(ss);
    testing::internal::CaptureStdout();
    l2.printForward();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "a b \n");
}
