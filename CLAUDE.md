# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project overview

mark-convert is a small C++20 command-line tool that converts a Markdown file into HTML. It reads a `.md` file, splits it into structural blocks (headings, paragraphs, code blocks, lists, blockquotes, horizontal rules), applies inline formatting, and writes an `.html` file.

## Build

```bash
cmake -S . -B build
cmake --build build
```

CMake fetches Catch2 v3.7.0 via `FetchContent` for the test target, so the first configure requires network access.

## Run

```bash
./build/mark-convert <input.md> <output.html>
```

Both arguments are required; `main` enforces the `.md` / `.html` extensions via `checkFileExts` (`src/main.cpp`) and exits with usage text otherwise.

## Test

Tests use Catch2 and are registered with CTest via `catch_discover_tests`.

```bash
cd build && ctest
```

Run a single test case directly through the `tests` binary (supports Catch2 CLI filtering):

```bash
./build/tests "parseBlocks handles mixed content"
./build/tests "[tag]"          # if tags are added
./build/tests --list-tests     # list all test names
```

## Architecture

The pipeline is a straightforward two-stage transform: `parseBlocks` (text → `Block` list) then `renderHTML` (`Block` list → HTML string). `src/main.cpp` wires the stages together and does file I/O.

- **`include/block.h`** — shared data model. `Block` holds a `BlockType`, an optional `headingLevel`, and its raw `lines`. `State` is the parser's internal state-machine enum (not exposed outside `parser.cpp`).
- **`src/parser.cpp`** (`include/parser.h`) — `parseBlocks` runs a single-pass state machine over input lines. Each `detect*` function (`detectHeading`, `detectCodeBlock`, `detectUnorderedListItem`, `detectOrderedListItem`, `detectQuoteBlock`, `detectHorizontalRule`) both recognizes a block-start line and extracts its content into an out-param. The state machine transitions between `Normal` and per-block-type states (`InParagraph`, `InCodeFence`, `InUnorderedList`, `InOrderedList`, `InQuoteBlock`); a state ends when a line stops matching its `detect*` function or (for paragraphs) on a blank line.
- **`src/renderer.cpp`** (`include/renderer.h`) — `renderHTML` maps each `Block` through `renderBlock`, which dispatches on `BlockType` to a per-type render function (`renderHeading`, `renderParagraph`, `renderCodeBlock`, `renderUnorderedList`, `renderOrderedList`, `renderQuoteBlock`, `renderHorizontalRule`). `inlineFormat` handles inline spans (code, bold, italic, links) within a line and is applied by headings, paragraphs, and blockquotes, but *not* by list items or code blocks. `escapeHTML` is only applied inside inline code spans — other text is emitted unescaped.
- **`src/debug.cpp`** (`include/debug.h`) — `printBlocks`/`printBlockType` print parsed blocks to stdout for debugging; not part of the conversion pipeline itself.
- **`src/main.cpp`** — reads the input file into lines, calls `parseBlocks`, calls `renderHTML`, writes the result to the output file.

When adding a new block type: add it to `BlockType` (and `State` if it needs multi-line accumulation) in `block.h`, add a `detect*` function and a state-machine branch in `parser.cpp`, add a `render*` function and a `renderBlock` case in `renderer.cpp`.

## Known issues / gaps (see README TODO for the full list)

- No support for images (`![alt](src)`).
- Unclosed code fences with no content between the fences silently drop the block (`state != State::Normal && !b.lines.empty()` guard in `parseBlocks`).
- No `main`-level handling for missing/invalid `argv[1]`/`argv[2]` beyond the argc/extension checks.
- List item and code block rendering does not HTML-escape content (only inline-code spans are escaped).
