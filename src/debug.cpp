#include "debug.h"
#include <iostream>

/**
 * @brief Prints the BlockType of a single block to stdout, for debugging.
 *
 * Only recognizes Heading, CodeBlock, and Paragraph explicitly; all other
 * types (including UnorderedList, OrderedList, QuoteBlock) print as
 * "BlockType not detected".
 *
 * @param block The block whose type to print.
 */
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

/**
 * @brief Prints each block's type and raw lines to stdout, for debugging.
 *
 * @param blocks The blocks to print, in order.
 */
void printBlocks(std::vector<Block>& blocks) {
  for (const Block& block : blocks) {
    printBlockType(block);
    for (const std::string& line : block.lines) {
      std::cout << line << "\n";
    }
    std::cout << "\n";
  }
}