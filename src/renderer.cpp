#include "renderer.h"

std::string escapeHTML(const std::string s) {
  std::string out;
  for (char c : s) {
    switch (c) {
      case '&': out += "&amp;"; break;
      case '<': out += "&lt;"; break;
      case '>': out += "&gt;"; break;
      default: out += c;
    }
  }
  return out;
}

std::string inlineFormat(const std::string& s) {
    std::string out;
    size_t i = 0;
    while (i < s.size()) {
        if (s[i] == '`') {
            size_t end = s.find('`', i + 1);
            if (end != std::string::npos) {
                out += "<code>" + escapeHTML(s.substr(i + 1, end - i - 1)) + "</code>";
                i = end + 1;
                continue;
            }
        } else if (s[i] == '*' && i + 1 < s.size() && s[i+1] == '*') {
            size_t end = s.find("**", i + 2);
            if (end != std::string::npos) {
                out += "<strong>" + s.substr(i + 2, end - i - 2) + "</strong>";
                i = end + 2;
                continue;
            }
        } else if (s[i] == '*') {
            size_t end = s.find('*', i + 1);
            if (end != std::string::npos) {
                out += "<em>" + s.substr(i + 1, end - i - 1) + "</em>";
                i = end + 1;
                continue;
            }
        } else if (s[i] == '[') {
            size_t textEnd = s.find(']', i + 1);
            if (textEnd != std::string::npos && textEnd + 1 < s.size() && s[textEnd+1] == '(') {
                size_t urlEnd = s.find(')', textEnd + 2);
                if (urlEnd != std::string::npos) {
                    std::string text = s.substr(i + 1, textEnd - i - 1);
                    std::string url = s.substr(textEnd + 2, urlEnd - textEnd - 2);
                    out += "<a href=\"" + url + "\">" + text + "</a>";
                    i = urlEnd + 1;
                    continue;
                }
            }
        }
        out += s[i++];
    }
    return out;
}

std::string renderHeading(const Block& block) {
  std::string out = "";
  out += "<h" + std::to_string(block.headingLevel) + ">" + inlineFormat(block.lines[0]) + "</h" + std::to_string(block.headingLevel) + "> \n";
  return out;
}

std::string renderParagraph(const Block& block) {
  std::string out = "";
  out += "<p>";
  for (const std::string& l : block.lines) {
    out += inlineFormat(l) + " ";
  }
  out += "</p> \n";
  return out;
}

std::string renderCodeBlock(const Block& block) {
  std::string out = "";
  out += "<pre><code>\n";
  for (const std::string& l : block.lines) {
    out += l + "\n";
  }
  out += "</code></pre> \n";
  return out;
}

std::string renderBlock(const Block& block) {
  switch (block.type) {
    case BlockType::Heading: {
      return renderHeading(block);
    }
    case BlockType::Paragraph: {
      return renderParagraph(block);
    }
    case BlockType::CodeBlock: {
      return renderCodeBlock(block);
    }
    default: {
      return "";
    }
  }
}

std::string renderHTML(const std::vector<Block>& blocks) {
  std::string out;
  for (const Block& b : blocks) {
    out += renderBlock(b);
  }
  return out;
}
