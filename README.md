# mark-convert

A small C++ command-line tool that parses Markdown into structural blocks (headings, paragraphs, code blocks) as a step toward converting Markdown to HTML.

## Status

Currently the parser reads a Markdown file, splits it into blocks, and prints the detected block type and contents to stdout. It does **not** yet emit HTML.

## Build

```bash
cmake -S . -B build
cmake --build build
```

## Usage

```bash
./build/mark-convert sample.md sample.html
./build/mark-convert sample.md sample.html --verbose  # print parsed blocks to stdout
```

## TODO

- [x] Emit actual HTML output instead of just printing block types (e.g. `<h1>`, `<p>`, `<pre><code>`)
- [x] Write output to a file or stdout as HTML (`-o` flag or stdout redirection)
- [x] Support inline formatting: bold (`**text**`), italics (`*text*`), inline code (`` `code` ``), links (`[text](url)`)
- [x] Support unordered and ordered lists
- [x] Support blockquotes (`>`)
- [x] Support horizontal rules (`---`, `***`)
- [x] Support images (`![alt](src)`)
- [x] Fix `detectHeading`: heading level check (`level > 6`) happens one iteration too late, so `#######` is detected as a heading instead of being rejected
- [x] Fix `detectHeading`: `content.substr(i + 1, line.size())` should use `line.size() - i - 1` for the length argument
- [x] Fix unclosed code fences: trailing block is only kept if `!b.lines.empty()`, so an unclosed ` ``` ` with no content silently drops the block type
- [x] Add `main`-level error handling for missing/invalid `argv[1]` (currently undefined behavior if no file is passed)
- [x] Add unit tests (the `tests/` directory currently exists but is empty)
- [x] Add a header (`include/`) for shared declarations instead of keeping everything in `main.cpp`
- [x] Remove debug `std::cout` calls (`printBlocks`, "Reading file...") once HTML generation is wired up, or gate them behind a `--verbose` flag
- [x] Handle trailing/leading whitespace trimming in paragraph lines
- [ ] Decide on and document supported Markdown dialect (CommonMark subset vs. custom)

## Supported Markdown dialect

mark-convert implements a small custom subset of Markdown, not full CommonMark. Supported syntax:

- ATX headings `#` through `######` (no Setext-style `===`/`---` underlined headings)
- Paragraphs (blank-line separated; leading/trailing whitespace on each line is trimmed)
- Fenced code blocks delimited by ` ``` ` (no syntax highlighting via language hints; content is emitted verbatim, unescaped)
- Unordered lists (`-` or `*` marker followed by a space; no nesting)
- Ordered lists (`N. ` marker; no nesting, and list numbers are not preserved/renumbered in output)
- Blockquotes (`>` prefix, with nesting level tracked but not reflected differently in output)
- Horizontal rules (`---` or `***`, optionally followed by trailing spaces)
- Images `![alt](src)`, links `[text](url)`, inline code `` `code` ``, bold `**text**`, italics `*text*`

Not supported: Setext headings, nested lists, reference-style links, tables, task lists, HTML passthrough, line breaks via trailing double-space, or escaping of Markdown special characters with `\`.
