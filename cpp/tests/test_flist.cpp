#include <gtest/gtest.h>

#include <sstream>
#include "flist.h"

TEST(ForwardList, InitiallyEmpty) {
    ForwardList l;
    testing::internal::CaptureStdout();
    l.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
}

TEST(ForwardList, PushHeadTail) {
    ForwardList l;
    l.pushHead("a");
    l.pushTail("b");
    testing::internal::CaptureStdout();
    l.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "a b \n");
}

TEST(ForwardList, PushAfterAndBefore) {
    ForwardList l;
    l.pushTail("a");
    l.pushTail("c");
    EXPECT_TRUE(l.pushAfter("a", "b"));
    EXPECT_TRUE(l.pushBefore("a", "z"));
    EXPECT_FALSE(l.pushAfter("nope", "x"));
    EXPECT_FALSE(l.pushBefore("nope", "x"));

    testing::internal::CaptureStdout();
    l.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "z a b c \n");
}

TEST(ForwardList, PushBeforeHead) {
    ForwardList l;
    l.pushTail("a");
    EXPECT_TRUE(l.pushBefore("a", "z"));
    testing::internal::CaptureStdout();
    l.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "z a \n");
}

TEST(ForwardList, DelHeadTail) {
    ForwardList l;
    EXPECT_FALSE(l.delHead());
    EXPECT_FALSE(l.delTail());

    l.pushTail("a");
    EXPECT_TRUE(l.delTail());
    EXPECT_FALSE(l.delTail());

    l.pushTail("a");
    l.pushTail("b");
    EXPECT_TRUE(l.delHead());
    testing::internal::CaptureStdout();
    l.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "b \n");
}

TEST(ForwardList, DelAfterBefore) {
    ForwardList l;
    l.pushTail("a");
    l.pushTail("b");
    l.pushTail("c");

    EXPECT_TRUE(l.delAfter("a"));
    EXPECT_TRUE(l.delBefore("c"));
    EXPECT_FALSE(l.delAfter("nope"));
    EXPECT_FALSE(l.delBefore("nope"));

    testing::internal::CaptureStdout();
    l.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "c \n");
}

TEST(ForwardList, DelBeforeHeadBranch) {
    ForwardList l;
    l.pushTail("a");
    l.pushTail("b");
    EXPECT_TRUE(l.delBefore("b"));
    testing::internal::CaptureStdout();
    l.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "b \n");
}

TEST(ForwardList, DelValue) {
    ForwardList l;
    EXPECT_FALSE(l.delValue("x"));

    l.pushTail("a");
    l.pushTail("b");
    l.pushTail("c");

    EXPECT_TRUE(l.delValue("a")); 
    EXPECT_TRUE(l.delValue("c")); 
    EXPECT_TRUE(l.delValue("b")); 
    EXPECT_FALSE(l.delValue("b"));
    testing::internal::CaptureStdout();
    l.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
}

TEST(ForwardList, SearchAndReverse) {
    ForwardList l;
    l.pushTail("a");
    l.pushTail("b");
    EXPECT_TRUE(l.search("a"));
    EXPECT_FALSE(l.search("z"));

    testing::internal::CaptureStdout();
    l.printReverse();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "b a \n");
}

TEST(ForwardList, PrintReverseEmpty) {
    ForwardList l;
    testing::internal::CaptureStdout();
    l.printReverse();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
}

TEST(ForwardList, SaveLoadRoundTrip) {
    ForwardList l;
    l.pushTail("a");
    l.pushTail("b");

    std::stringstream ss;
    l.saveTo(ss);

    ForwardList l2;
    l2.loadFrom(ss);
    testing::internal::CaptureStdout();
    l2.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "a b \n");
}
TEST(ForwardList, PushBeforeMiddle) {
    ForwardList l;
    l.pushTail("a");
    l.pushTail("c");
    EXPECT_TRUE(l.pushBefore("c", "b"));

    testing::internal::CaptureStdout();
    l.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "a b c \n");
}
