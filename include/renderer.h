#pragma once

#include <string>
#include <vector>

#include "block.h"

std::string escapeHTML(const std::string s);
std::string inlineFormat(const std::string& s);
std::string renderHeading(const Block& block);
std::string renderParagraph(const Block& block);
std::string renderCodeBlock(const Block& block);
std::string renderBlock(const Block& block);
std::string renderHTML(const std::vector<Block>& blocks);
