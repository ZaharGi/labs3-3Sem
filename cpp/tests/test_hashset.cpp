#include <gtest/gtest.h>
#include <sstream>
#include "hashset.h"

TEST(HashSet, InitiallyEmpty) {
    HashSet h;
    EXPECT_EQ(h.size(), 0u);
    EXPECT_EQ(h.capacity(), 16u);
    EXPECT_FALSE(h.at("x"));
    testing::internal::CaptureStdout();
    h.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "(empty)\n");
}

TEST(HashSet, AddAndAt) {
    HashSet h;
    h.add("a");
    h.add("b");
    EXPECT_EQ(h.size(), 2u);
    EXPECT_TRUE(h.at("a"));
    EXPECT_TRUE(h.at("b"));
    EXPECT_FALSE(h.at("c"));
}

TEST(HashSet, AddDuplicateIgnored) {
    HashSet h;
    h.add("a");
    h.add("a");
    EXPECT_EQ(h.size(), 1u);
}

TEST(HashSet, DelAllBranches) {
    HashSet h;
    EXPECT_FALSE(h.del("x"));

    h.add("a");
    h.add("b");
    h.add("c");

    EXPECT_TRUE(h.del("a")); 
    EXPECT_TRUE(h.del("b"));  
    EXPECT_TRUE(h.del("c"));
    EXPECT_FALSE(h.del("c"));
    EXPECT_EQ(h.size(), 0u);
}

TEST(HashSet, RehashTriggers) {
    HashSet h(2);
    h.add("a");
    h.add("b");
    h.add("c");
    EXPECT_TRUE(h.at("a"));
    EXPECT_TRUE(h.at("b"));
    EXPECT_TRUE(h.at("c"));
    EXPECT_GE(h.capacity(), 4u);
}

TEST(HashSet, MaxChainAndNonEmpty) {
    HashSet h;
    EXPECT_EQ(h.maxChainLength(), 0);
    EXPECT_EQ(h.nonEmptyBuckets(), 0);

    h.add("a");
    h.add("b");
    EXPECT_GE(h.maxChainLength(), 1);
    EXPECT_GE(h.nonEmptyBuckets(), 1);
}

TEST(HashSet, SaveLoadRoundTrip) {
    HashSet h;
    h.add("a");
    h.add("b");
    h.add("c");

    std::stringstream ss;
    h.saveTo(ss);

    HashSet h2;
    h2.loadFrom(ss);
    EXPECT_EQ(h2.size(), 3u);
    EXPECT_TRUE(h2.at("a"));
    EXPECT_TRUE(h2.at("b"));
    EXPECT_TRUE(h2.at("c"));
}

TEST(HashSet, PrintNonEmpty) {
    HashSet h;
    h.add("only");
    testing::internal::CaptureStdout();
    h.print();
    EXPECT_EQ(testing::internal::GetCapturedStdout(), "only\n");
}
