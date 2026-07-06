#include "debug.h"
#include <iostream>

void printBlockType(const Block& block) {
  if (block.type == BlockType::Heading) {
    std::cout << "Heading\n";
  } else if (block.type == BlockType::CodeBlock) {
    std::cout << "CodeBlock\n";
  } else if (block.type == BlockType::Paragraph) {
    std::cout << "Paragraph\n";
  } else {
    std::cout << "BlockType not detected\n";
  }
}

void printBlocks(std::vector<Block>& blocks) {
  for (const Block& block : blocks) {
    printBlockType(block);
    for (const std::string& line : block.lines) {
      std::cout << line << "\n";
    }
    std::cout << "\n";
  }
}