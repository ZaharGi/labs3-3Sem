#include <gtest/gtest.h>
#include <sstream>
#include "tree.h"

TEST(CompleteTree, InitiallyEmpty) {
    CompleteTree t;
    testing::internal::CaptureStdout();
    t.printLevelOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
    EXPECT_TRUE(t.isComplete());
    EXPECT_FALSE(t.search("x"));
    EXPECT_FALSE(t.remove("x"));
}

TEST(CompleteTree, InsertAndTraversals) {
    CompleteTree t;
    t.insert("A");
    t.insert("B");
    t.insert("C");
    t.insert("D");
    t.insert("E");

    testing::internal::CaptureStdout();
    t.printLevelOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "A B C D E \n");

    testing::internal::CaptureStdout();
    t.printInOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "D B E A C \n");

    testing::internal::CaptureStdout();
    t.printPreOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "A B D E C \n");

    testing::internal::CaptureStdout();
    t.printPostOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "D E B C A \n");
}

TEST(CompleteTree, Search) {
    CompleteTree t;
    t.insert("A");
    t.insert("B");
    EXPECT_TRUE(t.search("A"));
    EXPECT_TRUE(t.search("B"));
    EXPECT_FALSE(t.search("Z"));
}

TEST(CompleteTree, RemoveSingle) {
    CompleteTree t;
    t.insert("A");
    EXPECT_TRUE(t.remove("A"));
    testing::internal::CaptureStdout();
    t.printLevelOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
}

TEST(CompleteTree, RemoveTargetIsLast) {
    CompleteTree t;
    t.insert("A");
    t.insert("B");
    t.insert("C");
    EXPECT_TRUE(t.remove("C"));
    testing::internal::CaptureStdout();
    t.printLevelOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "A B \n");
}

TEST(CompleteTree, RemoveMiddleReplacesWithLast) {
    CompleteTree t;
    t.insert("A");
    t.insert("B");
    t.insert("C");
    EXPECT_TRUE(t.remove("B"));
    testing::internal::CaptureStdout();
    t.printLevelOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "A C \n");
}

TEST(CompleteTree, RemoveLeftLastBranch) {
    CompleteTree t;
    t.insert("A");
    t.insert("B");
    EXPECT_TRUE(t.remove("B"));
    testing::internal::CaptureStdout();
    t.printLevelOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "A \n");
}

TEST(CompleteTree, SetNull) {
    CompleteTree t;
    t.insert("A");
    t.insert("B");
    t.setNull(0);     
    t.setNull(99);  
    CompleteTree empty;
    empty.setNull(-1);  
    testing::internal::CaptureStdout();
    t.printLevelOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "  B \n");
}

TEST(CompleteTree, IsCompleteAfterSetNull) {
    CompleteTree t;
    t.insert("A");
    t.insert("B");
    t.insert("C");
    EXPECT_TRUE(t.isComplete());
    t.setNull(0);
    testing::internal::CaptureStdout();
    t.printLevelOrder();
    testing::internal::GetCapturedStdout(); 
    EXPECT_TRUE(t.isComplete());
}

TEST(CompleteTree, SaveLoadRoundTrip) {
    CompleteTree t;
    t.insert("A");
    t.insert("B");
    t.insert("C");

    std::stringstream ss;
    t.saveTo(ss);

    CompleteTree t2;
    t2.loadFrom(ss);
    testing::internal::CaptureStdout();
    t2.printLevelOrder();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "A B C \n");
}
