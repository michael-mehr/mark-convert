#include "parser.h"

/**
 * @brief Strips leading and trailing whitespace (spaces and tabs) from a line.
 *
 * @param line The raw input line.
 * @return The line with leading/trailing whitespace removed.
 */
std::string trim(const std::string &line)
{
  size_t start = line.find_first_not_of(" \t");
  if (start == std::string::npos)
  {
    return "";
  }
  size_t end = line.find_last_not_of(" \t");
  return line.substr(start, end - start + 1);
}

/**
 * @brief Detects whether a line is an ATX-style heading (`#` through `######`).
 *
 * @param line    The raw input line.
 * @param content Out param set to the heading text (with the leading `#`s and
 *                separating space stripped) when a heading is detected.
 * @return The heading level (1-6), or 0 if the line is not a valid heading.
 */
int detectHeading(const std::string &line, std::string &content)
{
  int level = 0;
  for (size_t i = 0; i < line.size(); i++)
  {
    if (line[i] == '#' && level < 6)
    {
      level++;
    }
    else if (level > 0 && line[i] == ' ')
    {
      content = line.substr(i + 1, line.size() - i - 1);
      return level;
    }
    else
    {
      return 0;
    }
  }
  return 0;
}

/**
 * @brief Detects a fenced code block delimiter line (starts with ` ``` `).
 *
 * Used both to open and to close a code fence; the parser toggles state
 * each time this returns true.
 *
 * @param line The raw input line.
 * @return true if the line begins with a triple-backtick fence.
 */
bool detectCodeBlock(const std::string &line)
{
  size_t lineSize = line.size();
  if (lineSize < 3)
  {
    return false;
  }
  else if (line.substr(0, 3) == "```")
  {
    return true;
  }
  else
  {
    return false;
  }
}

/**
 * @brief Detects an unordered list item (`- ` or `* ` prefix).
 *
 * @param line The raw input line.
 * @return true if the line starts with a list marker followed by a space.
 */
bool detectUnorderedListItem(const std::string &line)
{
  if (line.size() < 2)
  {
    return false;
  }
  else if (line[0] == '-' || line[0] == '*')
  {
    if (line[1] == ' ')
    {
      return true;
    }
  }
  return false;
}

/**
 * @brief Detects an ordered list item (e.g. `1. text`).
 *
 * @param line    The raw input line.
 * @param content Out param set to the item text following the `N. ` marker
 *                when a match is found.
 * @return true if the line is a valid `<digits>. ` list item.
 */
bool detectOrderedListItem(const std::string &line, std::string &content)
{
  size_t i = 0;
  while (i < line.size() && isdigit(static_cast<unsigned char>(line[i])))
  {
    i++;
  }
  if (i == 0 || i + 1 >= line.size())
  {
    return false;
  }
  if (line[i] != '.' || line[i + 1] != ' ')
  {
    return false;
  }
  content = line.substr(i + 2);
  return true;
}

/**
 * @brief Detects a blockquote line (one or more leading `>` markers).
 *
 * @param line    The raw input line.
 * @param content Out param set to the quoted text following the `>` markers
 *                (and a single separating space, if present).
 * @param level   Out param set to the number of leading `>` markers (nesting depth).
 * @return true if the line is a valid blockquote line (at least one leading `>`).
 */
bool detectQuoteBlock(const std::string &line, std::string& content, int& level) {
  level = 0;
  size_t i = 0;
  while (i < line.size() && line[i] == '>') {
    level++;
    i++;
  }
  if (level == 0) {
    return false;
  }
  if (i < line.size() && line[i] == ' ') {
    i++;
  }
  content = line.substr(i);
  return true;
}

/**
 * @brief detects if a line is a horizontal rule ("***" or "---")
 * @param line raw line input
 * @return true if the line content is "***" or "---" without leading characters 
 *         or any non-space characters following 
 */
bool detectHorizontalRule(const std::string& line) {
  if (line.size() < 3) {
    return false;
  }
  if (line.substr(0, 3) == "---" || line.substr(0, 3) == "***") {
    size_t i = 3;
    while (i < line.size()) {
      if (line[i] != ' ') {
        return false;
      }
      i++;
    }
    return true;
  }
  return false;
}



/**
 * @brief Groups raw file lines into a sequence of structural Markdown Blocks.
 *
 * Runs a single-pass state machine over the input lines, using the
 * `detect*` helpers to recognize block starts (headings, code fences,
 * unordered/ordered lists) and blank lines or type changes to close the
 * current block. Paragraphs accumulate lines until a blank line or a
 * heading interrupts them.
 *
 * @param lines The file contents, split into individual lines.
 * @return The parsed blocks in document order.
 */
std::vector<Block> parseBlocks(const std::vector<std::string> &lines)
{
  State state = State::Normal;
  std::vector<Block> blocks;
  Block b;
  for (const std::string &l : lines)
  {
    std::string content = l;
    int level = 0;
    int quoteLevel = 0;
    if (!content.empty())
    {
      level = detectHeading(l, content);
    }

    if (state == State::Normal)
    {
      if (!l.empty())
      {
        if (level > 0)
        {
          b.lines.push_back(content);
          b.headingLevel = level;
          b.type = BlockType::Heading;
          blocks.push_back(b);
          b = Block{};
        }
        else if (detectCodeBlock(l))
        {
          state = State::InCodeFence;
          b.type = BlockType::CodeBlock;
        }
        else if (detectUnorderedListItem(l))
        {
          state = State::InUnorderedList;
          b.lines.push_back(l.substr(2));
          b.type = BlockType::UnorderedList;
        }
        else if (detectOrderedListItem(l, content))
        {
          state = State::InOrderedList;
          b.lines.push_back(content);
          b.type = BlockType::OrderedList;
        }
        else if (detectQuoteBlock(l, content, quoteLevel))
        {
          state = State::InQuoteBlock;
          b.lines.push_back(content);
          b.type = BlockType::QuoteBlock;
        }
        else if (detectHorizontalRule(l)) {
          b.type = BlockType::HorizontalRule;
          blocks.push_back(b);
          b = Block{};
          state = State::Normal;
        }
        else
        {
          state = State::InParagraph;
          b.lines.push_back(trim(l));
          b.type = BlockType::Paragraph;
        }
      }
    }
    else if (state == State::InParagraph)
    {
      if (l.empty())
      {
        blocks.push_back(b);
        b = Block{};
        state = State::Normal;
      }
      else
      {
        if (level > 0)
        {
          blocks.push_back(b);
          b = Block{};
          b.lines.push_back(content);
          b.headingLevel = level;
          b.type = BlockType::Heading;
          blocks.push_back(b);
          b = Block{};
          state = State::Normal;
        }
        else
        {
          b.lines.push_back(trim(l));
        }
      }
    }
    else if (state == State::InCodeFence)
    {
      if (detectCodeBlock(l))
      {
        blocks.push_back(b);
        b = Block{};
        state = State::Normal;
      }
      else
      {
        b.lines.push_back(l);
      }
    }
    else if (state == State::InUnorderedList) {
      if (detectUnorderedListItem(l)) {
        b.lines.push_back(l.substr(2));
      } else {
        blocks.push_back(b);
        b = Block{};
        state = State::Normal;
      }
    }
    else if (state == State::InOrderedList) {
      if (detectOrderedListItem(l, content)) {
        b.lines.push_back(content);
      } else {
        blocks.push_back(b);
        b = Block{};
        state = State::Normal;
      }
    }
    else if (state == State::InQuoteBlock) {
      if (detectQuoteBlock(l, content, quoteLevel)) {
        b.lines.push_back(content);
      } else {
        blocks.push_back(b);
        b = Block{};
        state = State::Normal;
      }
    }
  }

  if (state != State::Normal)
  {
    blocks.push_back(b);
  }

  return blocks;
}
