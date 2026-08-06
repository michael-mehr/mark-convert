#include <catch2/catch_test_macros.hpp>
#include "parser.h"

// detectHeading

TEST_CASE("detectHeading returns correct level for h1-h6") {
    std::string content;
    CHECK(detectHeading("# Hello", content) == 1);
    CHECK(detectHeading("## Hello", content) == 2);
    CHECK(detectHeading("### Hello", content) == 3);
    CHECK(detectHeading("#### Hello", content) == 4);
    CHECK(detectHeading("##### Hello", content) == 5);
    CHECK(detectHeading("###### Hello", content) == 6);
}

TEST_CASE("detectHeading captures content after the space") {
    std::string content;
    detectHeading("## My Title", content);
    CHECK(content == "My Title");
}

TEST_CASE("detectHeading returns 0 for non-heading lines") {
    std::string content;
    CHECK(detectHeading("plain text", content) == 0);
    CHECK(detectHeading("#no space", content) == 0);
    CHECK(detectHeading("", content) == 0);
}

// detectCodeBlock

TEST_CASE("detectCodeBlock returns true for lines starting with ```") {
    CHECK(detectCodeBlock("```") == true);
    CHECK(detectCodeBlock("```cpp") == true);
}

TEST_CASE("detectCodeBlock returns false for non-fence lines") {
    CHECK(detectCodeBlock("``") == false);
    CHECK(detectCodeBlock("plain text") == false);
    CHECK(detectCodeBlock("") == false);
    CHECK(detectCodeBlock("  ```") == false);
}

// detectUnorderedListItem

TEST_CASE("detectUnorderedListItem returns true for lines starting with `- `") {
    CHECK(detectUnorderedListItem("- ") == true);
    CHECK(detectUnorderedListItem("* ") == true);
    CHECK(detectUnorderedListItem("- List Item") == true);
    CHECK(detectUnorderedListItem("* aaa") == true);
}

TEST_CASE("detectUnorderedListItem returns false for non-ul lines") {
    CHECK(detectUnorderedListItem("") == false);
    CHECK(detectUnorderedListItem("-list item") == false);
    CHECK(detectUnorderedListItem("*- test") == false);
    CHECK(detectUnorderedListItem("  - hello world") == false);
}

// detectOrderedListItem

TEST_CASE("detectOrderedListItem returns true for valid ordered list items") {
    std::string content;
    CHECK(detectOrderedListItem("1. Hello", content) == true);
    CHECK(content == "Hello");
    CHECK(detectOrderedListItem("42. World", content) == true);
    CHECK(content == "World");
}

TEST_CASE("detectOrderedListItem returns false for non-ordered-list lines") {
    std::string content;
    CHECK(detectOrderedListItem("", content) == false);
    CHECK(detectOrderedListItem("plain text", content) == false);
    CHECK(detectOrderedListItem("1.NoSpace", content) == false);
    CHECK(detectOrderedListItem("1.", content) == false);
    CHECK(detectOrderedListItem(". space", content) == false);
    CHECK(detectOrderedListItem("1 . space", content) == false);
}

// detectQuoteBlock

TEST_CASE("detectQuoteBlock returns true and captures content and level") {
    std::string content;
    int level = 0;
    CHECK(detectQuoteBlock("> Hello", content, level) == true);
    CHECK(content == "Hello");
    CHECK(level == 1);

    CHECK(detectQuoteBlock(">> Nested", content, level) == true);
    CHECK(content == "Nested");
    CHECK(level == 2);
}

TEST_CASE("detectQuoteBlock handles missing separating space") {
    std::string content;
    int level = 0;
    CHECK(detectQuoteBlock(">NoSpace", content, level) == true);
    CHECK(content == "NoSpace");
    CHECK(level == 1);
}

TEST_CASE("detectQuoteBlock returns false for non-quote lines") {
    std::string content;
    int level = 0;
    CHECK(detectQuoteBlock("", content, level) == false);
    CHECK(detectQuoteBlock("plain text", content, level) == false);
}

// detectHorizontalRule

TEST_CASE("detectHorizontalRule returns true for --- and *** lines") {
    CHECK(detectHorizontalRule("---") == true);
    CHECK(detectHorizontalRule("***") == true);
    CHECK(detectHorizontalRule("---  ") == true);
    CHECK(detectHorizontalRule("***   ") == true);
}

TEST_CASE("detectHorizontalRule returns false for non-matching lines") {
    CHECK(detectHorizontalRule("") == false);
    CHECK(detectHorizontalRule("--") == false);
    CHECK(detectHorizontalRule("**") == false);
    CHECK(detectHorizontalRule("plain text") == false);
    CHECK(detectHorizontalRule("---a") == false);
    CHECK(detectHorizontalRule("*** text") == false);
    CHECK(detectHorizontalRule("- - -") == false);
}

// parseBlocks

TEST_CASE("parseBlocks produces a single paragraph block") {
    auto blocks = parseBlocks({"Hello world"});
    REQUIRE(blocks.size() == 1);
    CHECK(blocks[0].type == BlockType::Paragraph);
    REQUIRE(blocks[0].lines.size() == 1);
    CHECK(blocks[0].lines[0] == "Hello world");
}

TEST_CASE("parseBlocks groups consecutive lines into one paragraph") {
    auto blocks = parseBlocks({"line one", "line two", "line three"});
    REQUIRE(blocks.size() == 1);
    CHECK(blocks[0].type == BlockType::Paragraph);
    CHECK(blocks[0].lines.size() == 3);
}

TEST_CASE("parseBlocks splits paragraphs on blank lines") {
    auto blocks = parseBlocks({"first", "", "second"});
    REQUIRE(blocks.size() == 2);
    CHECK(blocks[0].lines[0] == "first");
    CHECK(blocks[1].lines[0] == "second");
}

TEST_CASE("parseBlocks produces a heading block") {
    auto blocks = parseBlocks({"# Title"});
    REQUIRE(blocks.size() == 1);
    CHECK(blocks[0].type == BlockType::Heading);
    CHECK(blocks[0].headingLevel == 1);
    CHECK(blocks[0].lines[0] == "Title");
}

TEST_CASE("parseBlocks produces a code block") {
    auto blocks = parseBlocks({"```", "int x = 1;", "```"});
    REQUIRE(blocks.size() == 1);
    CHECK(blocks[0].type == BlockType::CodeBlock);
    REQUIRE(blocks[0].lines.size() == 1);
    CHECK(blocks[0].lines[0] == "int x = 1;");
}

TEST_CASE("parseBlocks handles mixed content") {
    auto blocks = parseBlocks({"# Heading", "paragraph text", "", "```", "code", "```"});
    REQUIRE(blocks.size() == 3);
    CHECK(blocks[0].type == BlockType::Heading);
    CHECK(blocks[1].type == BlockType::Paragraph);
    CHECK(blocks[2].type == BlockType::CodeBlock);
}

TEST_CASE("parseBlocks flushes unclosed paragraph at end of input") {
    auto blocks = parseBlocks({"no trailing blank line"});
    REQUIRE(blocks.size() == 1);
    CHECK(blocks[0].type == BlockType::Paragraph);
}

TEST_CASE("parseBlocks returns empty vector for empty input") {
    auto blocks = parseBlocks({});
    CHECK(blocks.empty());
}

TEST_CASE("parseBlocks returns empty vector for all-blank input") {
    auto blocks = parseBlocks({"", "", ""});
    CHECK(blocks.empty());
}
