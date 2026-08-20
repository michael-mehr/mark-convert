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
 * @param verbose  When true, prints progress and parsed blocks to stdout.
 * @return The parsed blocks (same as `blocks`), or an empty vector if the
 *         file could not be opened.
 */
std::vector<Block> readMDFile(const std::string& filePath, std::vector<Block>& blocks, bool verbose) {
  std::ifstream fIn(filePath);
  if (!fIn) {
    std::cerr << "Failed to open file: " << filePath << "\n";
    return {};
  }

  if (verbose) {
    std::cout << "Reading file: " << filePath << "\n";
  }
  std::string line;
  std::vector<std::string> lines;
  while (std::getline(fIn, line)) {
    lines.push_back(line);
  }

  fIn.close();

  blocks = parseBlocks(lines);
  if (verbose) {
    printBlocks(blocks);
  }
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

bool checkFileExts(std::string mdPath, std::string htmlPath) {
  if (mdPath.size() > 3 && htmlPath.size() > 5) {
    if (mdPath.substr(mdPath.size() - 3) == ".md" && htmlPath.substr(htmlPath.size() - 5) == ".html") {
      return true;
    } else {
      std::cerr << "Incorrect file extensions\n";
      return false;
    }
  } else {
    std::cerr << "Incompatible filenames\n";
    return false;
  }
}

/**
 * @brief Entry point: reads a Markdown file and writes the converted HTML.
 *
 * Usage: `mark-convert <input.md> <output.html> [--verbose]`.
 *
 * @param argc Argument count; must be 3 or 4 (program, input, output, and
 *             an optional `--verbose` flag).
 * @param argv Argument vector; argv[1] is the input path, argv[2] the
 *             output path, argv[3] (if present) must be `--verbose`.
 * @return 0 on success, 1 if usage is invalid.
 */
int main (int argc, char* argv[]) {
  if (argc != 3 && argc != 4) {
    std::cerr << "Usage: " << argv[0] << " <input.md> <output.html> [--verbose]\n";
    return 1;
  }

  std::string mdFilePath = argv[1];
  std::string htmlFilePath = argv[2];
  bool verbose = false;
  if (argc == 4) {
    if (std::string(argv[3]) != "--verbose") {
      std::cerr << "Usage: " << argv[0] << " <input.md> <output.html> [--verbose]\n";
      return 1;
    }
    verbose = true;
  }

  if (!checkFileExts(mdFilePath, htmlFilePath)) {
    std::cerr << "Usage: " << argv[0] << " <input.md> <output.html> [--verbose]\n";
    return 1;
  }

  std::vector<Block> blocks;
  readMDFile(mdFilePath, blocks, verbose);
  std::string htmlOut = renderHTML(blocks);
  std::string outPath = htmlFilePath;
  writeHtmlFile(htmlOut, outPath);
  return 0;
}