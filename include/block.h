#pragma once

#include <string>
#include <vector>

enum class BlockType { Heading, Paragraph, CodeBlock, UnorderedList, OrderedList, QuoteBlock, HorizontalRule };

enum class State { Normal, InParagraph, InCodeFence, InUnorderedList, InOrderedList, InQuoteBlock };

struct Block {
  BlockType type;
  int headingLevel;
  std::vector<std::string> lines;
};