#include "parser.h"

int detectHeading(const std::string& line, std::string& content) {
  int level = 0;
  for (size_t i = 0; i < line.size(); i++) {
    if (level < 6) {
      return 0;
    } else if (line[i] == '#') {
      level++;
    } else if (line[i] != '#' && line[i] != ' ') {
      return 0;
    } else if (level > 0 && line[i] == ' ') {
      content = line.substr(i + 1, line.size() - i - 1);
      return level;
    }
  }
  return 0;
}

bool detectCodeBlock(const std::string& line) {
  size_t lineSize = line.size();
  if (lineSize < 3) {
    return false;
  } else if (line.substr(0, 3) == "```") {
    return true;
  } else {
    return false;
  }
}

std::vector<Block> parseBlocks(const std::vector<std::string>& lines) {
  State state = State::Normal;
  std::vector<Block> blocks;
  Block b;
  for (const std::string& l : lines) {
    std::string content = l;
    int level = 0;
    if (!content.empty()) {
      level = detectHeading(l, content);
      // std::cout << content << "\n";
    }
    
    if (state == State::Normal) {
      if (!l.empty()) {
        if (level > 0) {
          b.lines.push_back(content);
          b.headingLevel = level;
          b.type = BlockType::Heading;
          blocks.push_back(b);
          b = Block{};
        } else if (detectCodeBlock(l)) {
          state = State::InCodeFence;
          b.type = BlockType::CodeBlock;
        } else {
          state = State::InParagraph;
          b.lines.push_back(l);
          b.type = BlockType::Paragraph;
        }
      }
    } else if (state == State::InParagraph) {
      if (l.empty()) {
        blocks.push_back(b);
        b = Block{};
        state = State::Normal;
      } else {
        if (level > 0) {
          blocks.push_back(b);
          b = Block{};
          b.lines.push_back(content);
          b.headingLevel = level;
          b.type = BlockType::Heading;
          blocks.push_back(b);
          b = Block{};
          state = State::Normal;
        } else {
          b.lines.push_back(l);
        }
      }
    } else if (state == State::InCodeFence) {
      if (detectCodeBlock(l)) {
        blocks.push_back(b);
        b = Block{};
        state = State::Normal;
      } else {
        b.lines.push_back(l);
      }
    }
  }

  if (state != State::Normal && !b.lines.empty()) {
    blocks.push_back(b);
  }

  return blocks;
}
