#pragma once

#include <string>
#include <vector>

#include "block.h"

int detectHeading(const std::string& line, std::string& content);
bool detectCodeBlock(const std::string& line);
std::vector<Block> parseBlocks(const std::vector<std::string>& lines);
