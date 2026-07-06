#include "parser.h"
#include "renderer.h"
#include "debug.h"
#include "block.h"

#include <iostream>
#include <fstream>

std::vector<Block> readMDFile(const std::string& filePath, std::vector<Block>& blocks) {
  std::ifstream fIn(filePath);
  if (!fIn) {
    std::cout << "Failed to open file: " << filePath << "\n";
    return {};
  }

  std::cout << "Reading file: " << filePath << "\n";
  std::string line;
  std::vector<std::string> lines;
  while (std::getline(fIn, line)) {
    lines.push_back(line);
  }

  fIn.close();

  blocks = parseBlocks(lines);
  return blocks;
}

int writeHtmlFile(std::string& html, std::string& path) {
  std::ofstream fOut(path);

  if (!fOut) {
    std::cerr << "Could not open";
    return 1;
  }

  fOut << html;
  fOut.close();
  return 0;
}

int main (int argc, char* argv[]) {
  if (argc < 3) {
    std::cerr << "Usage: " << argv[0] << " <input.md> <output.html>\n";
    return 1;
  }

  std::cout << "\n";
  std::vector<Block> blocks;
  readMDFile(argv[1], blocks);
  std::string htmlOut = renderHTML(blocks);
  std::string outPath = argv[2];
  writeHtmlFile(htmlOut, outPath);
  return 0;
}