#include "parser.h"
#include "renderer.h"
#include "debug.h"
#include "block.h"

#include <iostream>
#include <fstream>

/**
 * @brief Reads a Markdown file and parses it into Blocks.
 *
 * @param filePath Path to the input `.md` file.
 * @param blocks   Out param set to the parsed blocks on success.
 * @return The parsed blocks (same as `blocks`), or an empty vector if the
 *         file could not be opened.
 */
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

/**
 * @brief Writes rendered HTML content to a file.
 *
 * @param html The HTML content to write.
 * @param path Path to the output file (created/truncated if it exists).
 * @return 0 on success, 1 if the output file could not be opened.
 */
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

/**
 * @brief Entry point: reads a Markdown file and writes the converted HTML.
 *
 * Usage: `mark-convert <input.md> <output.html>`.
 *
 * @param argc Argument count; must be at least 3 (program, input, output).
 * @param argv Argument vector; argv[1] is the input path, argv[2] the output path.
 * @return 0 on success, 1 if usage is invalid.
 */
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