#pragma once

#include <string>
#include <vector>

#include "block.h"

std::string trim(const std::string &line);
int detectHeading(const std::string &line, std::string &content);
bool detectCodeBlock(const std::string &line);
bool detectUnorderedListItem(const std::string &line);
bool detectOrderedListItem(const std::string &line, std::string &content);
bool detectQuoteBlock(const std::string &line, std::string& content, int &level);
bool detectHorizontalRule(const std::string& line);
std::vector<Block> parseBlocks(const std::vector<std::string> &lines);
