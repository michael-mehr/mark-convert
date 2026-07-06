#pragma once

#include <string>
#include <vector>

enum class BlockType { Heading, Paragraph, CodeBlock};

enum class State { Normal, InParagraph, InCodeFence };

struct Block {
  BlockType type;
  int headingLevel;
  std::vector<std::string> lines;
};