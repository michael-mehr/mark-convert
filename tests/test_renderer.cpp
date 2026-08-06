#include <catch2/catch_test_macros.hpp>
#include "renderer.h"
#include "block.h"

static Block makeHeading(int level, const std::string& text) {
    Block b;
    b.type = BlockType::Heading;
    b.headingLevel = level;
    b.lines = {text};
    return b;
}

static Block makeParagraph(std::vector<std::string> lines) {
    Block b;
    b.type = BlockType::Paragraph;
    b.lines = std::move(lines);
    return b;
}

static Block makeCodeBlock(std::vector<std::string> lines) {
    Block b;
    b.type = BlockType::CodeBlock;
    b.lines = std::move(lines);
    return b;
}

static Block makeUnorderedList(std::vector<std::string> lines) {
    Block b;
    b.type = BlockType::UnorderedList;
    b.lines = std::move(lines);
    return b;
}

static Block makeOrderedList(std::vector<std::string> lines) {
    Block b;
    b.type = BlockType::OrderedList;
    b.lines = std::move(lines);
    return b;
}

static Block makeQuoteBlock(std::vector<std::string> lines) {
    Block b;
    b.type = BlockType::QuoteBlock;
    b.lines = std::move(lines);
    return b;
}

// escapeHTML

TEST_CASE("escapeHTML escapes &, <, >") {
    CHECK(escapeHTML("a & b") == "a &amp; b");
    CHECK(escapeHTML("<tag>") == "&lt;tag&gt;");
    CHECK(escapeHTML("a < b > c") == "a &lt; b &gt; c");
}

TEST_CASE("escapeHTML leaves plain text unchanged") {
    CHECK(escapeHTML("hello world") == "hello world");
    CHECK(escapeHTML("") == "");
}

// inlineFormat

TEST_CASE("inlineFormat renders inline code with backticks") {
    CHECK(inlineFormat("`code`") == "<code>code</code>");
}

TEST_CASE("inlineFormat renders bold with **") {
    CHECK(inlineFormat("**bold**") == "<strong>bold</strong>");
}

TEST_CASE("inlineFormat renders italic with *") {
    CHECK(inlineFormat("*italic*") == "<em>italic</em>");
}

TEST_CASE("inlineFormat renders links") {
    CHECK(inlineFormat("[text](http://example.com)") == "<a href=\"http://example.com\">text</a>");
}

TEST_CASE("inlineFormat leaves plain text unchanged") {
    CHECK(inlineFormat("hello") == "hello");
    CHECK(inlineFormat("") == "");
}

TEST_CASE("inlineFormat escapes HTML inside inline code") {
    CHECK(inlineFormat("`a < b`") == "<code>a &lt; b</code>");
}

TEST_CASE("inlineFormat handles mixed inline elements") {
    CHECK(inlineFormat("**bold** and *italic*") == "<strong>bold</strong> and <em>italic</em>");
}

// renderHeading

TEST_CASE("renderHeading wraps content in the correct hN tags") {
    CHECK(renderHeading(makeHeading(1, "Title")) == "<h1>Title</h1> \n");
    CHECK(renderHeading(makeHeading(2, "Sub")) == "<h2>Sub</h2> \n");
    CHECK(renderHeading(makeHeading(3, "Sub")) == "<h3>Sub</h3> \n");
}

TEST_CASE("renderHeading applies inline formatting") {
    CHECK(renderHeading(makeHeading(1, "Hello **world**")) == "<h1>Hello <strong>world</strong></h1> \n");
}

// renderParagraph

TEST_CASE("renderParagraph wraps single line in <p>") {
    CHECK(renderParagraph(makeParagraph({"Hello"})) == "<p>Hello </p> \n");
}

TEST_CASE("renderParagraph joins multiple lines with spaces") {
    auto result = renderParagraph(makeParagraph({"line one", "line two"}));
    CHECK(result == "<p>line one line two </p> \n");
}

TEST_CASE("renderParagraph applies inline formatting to each line") {
    CHECK(renderParagraph(makeParagraph({"**bold**"})) == "<p><strong>bold</strong> </p> \n");
}

// renderCodeBlock

TEST_CASE("renderCodeBlock wraps lines in <pre><code>") {
    auto result = renderCodeBlock(makeCodeBlock({"int x = 1;"}));
    CHECK(result == "<pre><code>\nint x = 1;\n</code></pre> \n");
}

TEST_CASE("renderCodeBlock preserves multiple lines") {
    auto result = renderCodeBlock(makeCodeBlock({"line1", "line2"}));
    CHECK(result == "<pre><code>\nline1\nline2\n</code></pre> \n");
}

//  renderUnorderedList

TEST_CASE("renderUnorderedList wraps block in <ul> and wraps each line in <li>") {
    auto result = renderUnorderedList(makeUnorderedList({"list1", "list2", "list3"}));
    CHECK(result == "<ul>\n<li>list1</li>\n<li>list2</li>\n<li>list3</li>\n</ul> \n");
}



// renderOrderedList

TEST_CASE("renderOrderedList wraps block in <ol> and wraps each line in <li>") {
    auto result = renderOrderedList(makeOrderedList({"list1", "list2", "list3"}));
    CHECK(result == "<ol>\n<li>list1</li>\n<li>list2</li>\n<li>list3</li>\n</ol>\n");
}

TEST_CASE("renderOrderedList handles a single item") {
    auto result = renderOrderedList(makeOrderedList({"only"}));
    CHECK(result == "<ol>\n<li>only</li>\n</ol>\n");
}

// renderQuoteBlock

TEST_CASE("renderQuoteBlock wraps block in <blockquote> and wraps each line in <p> with inline formatting") {
    auto result = renderQuoteBlock(makeQuoteBlock({"quote1", "quote2"}));
    CHECK(result == "<blockquote>\n<p>quote1</p>\n<p>quote2</p>\n</blockquote> \n");
}

TEST_CASE("renderQuoteBlock applies inline formatting to each line") {
    auto result = renderQuoteBlock(makeQuoteBlock({"**bold**"}));
    CHECK(result == "<blockquote>\n<p><strong>bold</strong></p>\n</blockquote> \n");
}

// renderHorizontalRule

TEST_CASE("renderHorizontalRule returns an <hr> tag") {
    CHECK(renderHorizontalRule() == "<hr>\n");
}

// renderHTML

TEST_CASE("renderHTML concatenates rendered blocks") {
    std::vector<Block> blocks = {
        makeHeading(1, "Title"),
        makeParagraph({"Some text"}),
    };
    auto result = renderHTML(blocks);
    CHECK(result == "<h1>Title</h1> \n<p>Some text </p> \n");
}

TEST_CASE("renderHTML returns empty string for empty input") {
    CHECK(renderHTML({}) == "");
}
