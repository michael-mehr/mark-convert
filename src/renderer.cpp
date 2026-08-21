#include "renderer.h"

/**
 * @brief Escapes HTML-significant characters (`&`, `<`, `>`) in plain text.
 *
 * @param s The raw text to escape.
 * @return The escaped text, safe to embed in HTML.
 */
std::string escapeHTML(const std::string s)
{
  std::string out;
  for (char c : s)
  {
    switch (c)
    {
    case '&':
      out += "&amp;";
      break;
    case '<':
      out += "&lt;";
      break;
    case '>':
      out += "&gt;";
      break;
    case '"':
      out += "&quot;";
      break;
    default:
      out += c;
    }
  }
  return out;
}

/**
 * @brief Applies inline Markdown formatting to a single line of text.
 *
 * Scans left to right converting inline code spans (`` `code` ``), bold
 * (`**text**`), italics (`*text*`), and links (`[text](url)`) into their
 * HTML equivalents. Only the contents of inline code spans are
 * HTML-escaped; other text is passed through as-is. Unmatched delimiters
 * are left in the output verbatim.
 *
 * @param s The raw line of text (already block-level parsed).
 * @return The line with inline formatting converted to HTML.
 */
std::string inlineFormat(const std::string &s)
{
  std::string out;
  size_t i = 0;
  while (i < s.size())
  {
    if (s[i] == '`')
    {
      size_t end = s.find('`', i + 1);
      if (end != std::string::npos)
      {
        out += "<code>" + escapeHTML(s.substr(i + 1, end - i - 1)) + "</code>";
        i = end + 1;
        continue;
      }
    }
    else if (s[i] == '*' && i + 1 < s.size() && s[i + 1] == '*')
    {
      size_t end = s.find("**", i + 2);
      if (end != std::string::npos)
      {
        out += "<strong>" + escapeHTML(s.substr(i + 2, end - i - 2)) + "</strong>";
        i = end + 2;
        continue;
      }
    }
    else if (s[i] == '*')
    {
      size_t end = s.find('*', i + 1);
      if (end != std::string::npos)
      {
        out += "<em>" + escapeHTML(s.substr(i + 1, end - i - 1)) + "</em>";
        i = end + 1;
        continue;
      }
    }
    else if (s[i] == '_' && i + 1 < s.size() && s[i + 1] == '_')
    {
      size_t end = s.find("__", i + 2);
      if (end != std::string::npos)
      {
        out += "<strong>" + escapeHTML(s.substr(i + 2, end - i - 2)) + "</strong>";
        i = end + 2;
        continue;
      }
    }
    else if (s[i] == '_')
    {
      size_t end = s.find('_', i + 1);
      if (end != std::string::npos)
      {
        out += "<em>" + escapeHTML(s.substr(i + 1, end - i - 1)) + "</em>";
        i = end + 1;
        continue;
      }
    }
    else if (s[i] == '!' && i + 1 < s.size() && s[i + 1] == '[')
    {
      size_t textEnd = s.find(']', i + 2);
      if (textEnd != std::string::npos && textEnd + 1 < s.size() && s[textEnd + 1] == '(')
      {
        size_t urlEnd = s.find(')', textEnd + 2);
        if (urlEnd != std::string::npos)
        {
          std::string alt = escapeHTML(s.substr(i + 2, textEnd - i - 2));
          std::string src = escapeHTML(s.substr(textEnd + 2, urlEnd - textEnd - 2));
          out += "<img src=\"" + src + "\" alt=\"" + alt + "\">";
          i = urlEnd + 1;
          continue;
        }
      }
    }
    else if (s[i] == '[')
    {
      size_t textEnd = s.find(']', i + 1);
      if (textEnd != std::string::npos && textEnd + 1 < s.size() && s[textEnd + 1] == '(')
      {
        size_t urlEnd = s.find(')', textEnd + 2);
        if (urlEnd != std::string::npos)
        {
          std::string text = escapeHTML(s.substr(i + 1, textEnd - i - 1));
          std::string url = escapeHTML(s.substr(textEnd + 2, urlEnd - textEnd - 2));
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

/**
 * @brief Renders a Heading block as an `<h1>`-`<h6>` element.
 *
 * @param block A Block of type Heading; uses block.headingLevel and the
 *              single line in block.lines.
 * @return The rendered heading HTML.
 */
std::string renderHeading(const Block &block)
{
  std::string out = "";
  out += "<h" + std::to_string(block.headingLevel) + ">" + inlineFormat(block.lines[0]) + "</h" + std::to_string(block.headingLevel) + "> \n";
  return out;
}

/**
 * @brief Renders a Paragraph block as a `<p>` element.
 *
 * Joins the block's lines with spaces and applies inline formatting to
 * each before wrapping in `<p>` tags.
 *
 * @param block A Block of type Paragraph.
 * @return The rendered paragraph HTML.
 */
std::string renderParagraph(const Block &block)
{
  std::string out = "";
  out += "<p>";
  for (const std::string &l : block.lines)
  {
    out += inlineFormat(l) + " ";
  }
  out += "</p> \n";
  return out;
}

/**
 * @brief Renders a CodeBlock block as a `<pre><code>` element.
 *
 * Lines are emitted verbatim (not HTML-escaped, no inline formatting
 * applied) inside the `<pre><code>` wrapper.
 *
 * @param block A Block of type CodeBlock.
 * @return The rendered code block HTML.
 */
std::string renderCodeBlock(const Block &block)
{
  std::string out = "";
  out += "<pre><code>\n";
  for (const std::string &l : block.lines)
  {
    out += escapeHTML(l) + "\n";
  }
  out += "</code></pre> \n";
  return out;
}

/**
 * @brief Renders an UnorderedList block as a `<ul>` element.
 *
 * Each line becomes an `<li>` item; note that inline formatting is not
 * applied to list item text (unlike headings/paragraphs).
 *
 * @param block A Block of type UnorderedList.
 * @return The rendered list HTML.
 */
std::string renderUnorderedList(const Block &block)
{
  std::string out = "";
  out += "<ul>\n";
  for (const std::string &l : block.lines)
  {
    out += "<li>" + inlineFormat(l) + "</li>\n";
  }
  out += "</ul> \n";
  return out;
}

/**
 * @brief Renders an OrderedList block as an `<ol>` element.
 *
 * Each line becomes an `<li>` item; note that inline formatting is not
 * applied to list item text (unlike headings/paragraphs).
 *
 * @param block A Block of type OrderedList.
 * @return The rendered list HTML.
 */
std::string renderOrderedList(const Block &block)
{
  std::string out = "";
  out += "<ol>\n";
  for (const std::string &l : block.lines)
  {
    out += "<li>" + inlineFormat(l) + "</li>\n";
  }
  out += "</ol>\n";
  return out;
}

/**
 * @brief Renders a QuoteBlock block as a `<blockquote>` element.
 *
 * Each line becomes a `<p>` inside the `<blockquote>`, with inline
 * formatting applied.
 *
 * @param block A Block of type QuoteBlock.
 * @return The rendered blockquote HTML.
 */
std::string renderQuoteBlock(const Block &block)
{
  std::string out = "";
  out += "<blockquote>\n";
  for (const std::string &l : block.lines)
  {
    out += "<p>" + inlineFormat(l) + "</p>\n";
  }
  out += "</blockquote> \n";
  return out;
}

std::string renderHorizontalRule() {
  std::string out = "<hr>\n";
  return out;
}

/**
 * @brief Dispatches a single Block to its type-specific render function.
 *
 * @param block The block to render.
 * @return The rendered HTML, or an empty string for unhandled block types
 *         (e.g. QuoteBlock, which currently has no renderer).
 */
std::string renderBlock(const Block &block)
{
  switch (block.type)
  {
  case BlockType::Heading:
  {
    return renderHeading(block);
  }
  case BlockType::Paragraph:
  {
    return renderParagraph(block);
  }
  case BlockType::CodeBlock:
  {
    return renderCodeBlock(block);
  }
  case BlockType::UnorderedList:
  {
    return renderUnorderedList(block);
  }
  case BlockType::OrderedList:
  {
    return renderOrderedList(block);
  }
  case BlockType::QuoteBlock:
  {
    return renderQuoteBlock(block);
  }
  case BlockType::HorizontalRule:
  {
    return renderHorizontalRule();
  }
  default:
  {
    return "";
  }
  }
}

/**
 * @brief Renders a full document's blocks into a single HTML string.
 *
 * @param blocks The parsed blocks, in document order.
 * @return The concatenated HTML for the whole document.
 */
std::string renderHTML(const std::vector<Block> &blocks)
{
  std::string out;
  for (const Block &b : blocks)
  {
    out += renderBlock(b);
  }
  return out;
}
