#include "CMakeParser.h"
#include "RepositoryChecker.h"
#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>

using namespace std;

TEST(Parser, OneRepository) {
    CMakeParser parser;
    parser.parse("FetchContent_Declare(lib GIT_REPOSITORY https://example.org/a.git GIT_TAG v2)");
    const auto& repos = parser.getRepositories();
    ASSERT_EQ(repos.size(), 1u);
    EXPECT_EQ(repos[0].name, "lib");
    EXPECT_EQ(repos[0].url, "https://example.org/a.git");
    EXPECT_EQ(repos[0].tag, "v2");
}

TEST(Parser, ExampleFile) {
    CMakeParser parser;
    ASSERT_TRUE(parser.loadFile("example/CMakeLists.txt"));
    ASSERT_EQ(parser.getRepositories().size(), 3u);
    EXPECT_EQ(parser.getRepositories()[1].name, "SFML");
    EXPECT_EQ(parser.getRepositories()[2].tag, "master");
}

TEST(Parser, EmptyInput) {
    CMakeParser parser;
    parser.parse("");
    EXPECT_TRUE(parser.getRepositories().empty());
}

TEST(Parser, OtherCommands) {
    CMakeParser parser;
    parser.parse("find_package(OpenCV REQUIRED)\nExternalProject_Add(a GIT_REPOSITORY b)");
    EXPECT_TRUE(parser.getRepositories().empty());
}

TEST(Parser, Comments) {
    CMakeParser parser;
    parser.parse("# FetchContent_Declare(a GIT_REPOSITORY one)\n"
                 "#[[\nFetchContent_Declare(b GIT_REPOSITORY two)\n]]\n"
                 "FetchContent_Declare(c # name\n GIT_REPOSITORY three)");
    ASSERT_EQ(parser.getRepositories().size(), 1u);
    EXPECT_EQ(parser.getRepositories()[0].url, "three");
}

TEST(Parser, BracketComment) {
    CMakeParser parser;
    parser.parse("#[=[\nFetchContent_Declare(fake GIT_REPOSITORY a)\n]=]\n"
                 "FetchContent_Declare(real GIT_REPOSITORY b)");
    ASSERT_EQ(parser.getRepositories().size(), 1u);
    EXPECT_EQ(parser.getRepositories()[0].name, "real");
}

TEST(Parser, QuotedParenthesis) {
    CMakeParser parser;
    parser.parse("message(\"(\")\nFetchContent_Declare(lib GIT_REPOSITORY repo)");
    ASSERT_EQ(parser.getRepositories().size(), 1u);
    EXPECT_EQ(parser.getRepositories()[0].url, "repo");
}

TEST(Parser, MissingTag) {
    CMakeParser parser;
    parser.parse("FetchContent_Declare(a GIT_REPOSITORY repo)");
    ASSERT_EQ(parser.getRepositories().size(), 1u);
    EXPECT_TRUE(parser.getRepositories()[0].tag.empty());
}

TEST(Parser, QuotesAndSpaces) {
    CMakeParser parser;
    parser.parse("fetchcontent_declare  (\r\n a\tGIT_REPOSITORY \"my folder/a.git\" )");
    ASSERT_EQ(parser.getRepositories().size(), 1u);
    EXPECT_EQ(parser.getRepositories()[0].url, "my folder/a.git");
}

TEST(Parser, Archive) {
    CMakeParser parser;
    parser.parse("FetchContent_Declare(a URL https://example.org/a.zip)");
    EXPECT_TRUE(parser.getRepositories().empty());
}

TEST(Parser, SameAddressDifferentTags) {
    CMakeParser parser;
    parser.parse("FetchContent_Declare(a GIT_REPOSITORY repo GIT_TAG v1)\n"
                 "FetchContent_Declare(b GIT_REPOSITORY repo GIT_TAG v2)");
    ASSERT_EQ(parser.getRepositories().size(), 2u);
    EXPECT_EQ(parser.getRepositories()[1].tag, "v2");
}

TEST(Parser, MissingFileClearsData) {
    CMakeParser parser;
    parser.parse("FetchContent_Declare(a GIT_REPOSITORY repo)");
    EXPECT_FALSE(parser.loadFile("missing-file.cmake"));
    EXPECT_TRUE(parser.getRepositories().empty());
}

TEST(Parser, UnclosedCommand) {
    CMakeParser parser;
    parser.parse("FetchContent_Declare(a GIT_REPOSITORY repo");
    EXPECT_TRUE(parser.getRepositories().empty());
}

TEST(Checker, ExactAddress) {
    RepositoryChecker checker;
    ASSERT_TRUE(checker.loadAllowed("testdata/allowed.txt"));
    EXPECT_TRUE(checker.isAllowed("https://github.com/SFML/SFML.git"));
    EXPECT_FALSE(checker.isAllowed("https://github.com/SFML/SFML.git.extra"));
}

TEST(Checker, MissingList) {
    RepositoryChecker checker;
    EXPECT_FALSE(checker.loadAllowed("missing-list.txt"));
}

TEST(Checker, Variable) {
    CMakeParser parser;
    RepositoryChecker checker;
    parser.parse("FetchContent_Declare(a GIT_REPOSITORY ${ADDRESS})");
    string report = checker.checkRepositories(parser.getRepositories());
    EXPECT_NE(report.find("Не проверено: 1"), string::npos);
    EXPECT_NE(report.find("Нет в списке: 0"), string::npos);
}

TEST(Checker, LiteralDollar) {
    RepositoryChecker checker;
    string report = checker.checkRepositories({{"lib", "https://example.org/a$b.git", ""}});
    EXPECT_NE(report.find("Нет в списке: 1"), string::npos);
    EXPECT_NE(report.find("Не проверено: 0"), string::npos);
}

TEST(Checker, ReloadList) {
    RepositoryChecker checker;
    ASSERT_TRUE(checker.loadAllowed("testdata/allowed.txt"));
    ASSERT_FALSE(checker.loadAllowed("missing-list.txt"));
    EXPECT_FALSE(checker.isAllowed("https://github.com/SFML/SFML.git"));
}

TEST(Checker, ExampleReport) {
    CMakeParser parser;
    RepositoryChecker checker;
    ASSERT_TRUE(parser.loadFile("example/CMakeLists.txt"));
    ASSERT_TRUE(checker.loadAllowed("testdata/allowed.txt"));
    string report = checker.checkRepositories(parser.getRepositories());
    EXPECT_NE(report.find("Разрешено: 2"), string::npos);
    EXPECT_NE(report.find("Нет в списке: 1"), string::npos);
}

TEST(Checker, SaveReport) {
    RepositoryChecker checker;
    ASSERT_TRUE(checker.saveReport("test_report.txt", "Example"));
    ifstream file("test_report.txt");
    string line;
    getline(file, line);
    EXPECT_EQ(line, "Example");
    file.close();
    remove("test_report.txt");
}
