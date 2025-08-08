# libANSI 

## Overview

libANSI is a portable C library for handling ANSI escape sequences.
It is written in ANSI/ISO C ('89) and should be compilable on any operating system with an ANSI C compiler.
It relies on no external libraries and performs no dynamic memory allocation.

## Features

1. Helper methods for writing ANSI escape codes to either a character array or a file.
2. Supports 8, 16, and 256 color mode.
3. A method for parsing input from either a character array or a file and replacing tags with ANSI escape codes.
  - This allows users of the library to define an entire screen or document with markup in a text file without needing to put ANSI escape codes in the file directly.
4. Can be compiled by any C89 compiler on any UNIX or UNIX-like operating system. (Tested on Linux, FreeBSD, and A/UX with gcc and clang compilers.)
5. Can also be used from C++ code.

## Tags

Tags are surrounded by double brackets, like this: `[[tag_name params...]]`.
For tags that set a text attribute there is also a corresponding tag that unsets that attribute.
For example: `[[b]]` enables the bold attribute and `[[!b]]` disables it.

#### Text Attributes

- `[[reset]]` - Reset all attributes to their defaults.
- `[[b]]` - Enable bold mode.
- `[[!b]]` - Disable bold mode.
- `[[i]]` - Enable italic mode.
- `[[!i]]` - Disable italic mode.
- `[[u]]` - Enable underline mode.
- `[[!u]]` - Disable underline mode.
- `[[s]]` - Enable strikethrough mode.
- `[[!s]]` - Disable strikethrough mode.
- `[[blink]]` - Enable blinking mode.
- `[[!blink]]` - Disable blinking mode.
- `[[reverse]]` - Enable inverse/reverse mode.
- `[[!reverse]]` - Disable inverse/reverse mode.
- `[[hidden]]` - Enable hidden/invisible mode.
- `[[!hidden]]` - Disable hidden/invisible mode.
- `[[fg x]]` - Set the foreground color to `x`, where `x` is a number from 0 to 255.
- `[[!fg]]` - Clear foreground color. (Return to default foreground color.)
- `[[bg x]]` - Set the background color to `x`, where `x` is a number from 0 to 255.
- `[[!bg]]` - Clear background color. (Return to default background color.)
- `[[color fg,bg]]` - Set both the foreground and background color at the same time.

#### Cursor Controls

- `[[move x,y]]` - Move the cursor to line `x` and column `y`. For example: `[[move 1,15]]` moves to line 1 column 15.
- `[[move y]]` - Move the cursor to column `y`. For example: `[[move 15]]` moves to column 15 on the current line.
- `[[home]]` - Move the cursor to the home position (0,0).

#### Erase Functions

- `[[clear screen]]` - Clear the screen.
- `[[clear line]]` - Erase the current line.
- `[[clear right]]` - Erase from the cursor to the end of the current line.
- `[[clear left]]` - Erase from the cursor to the beginning of the current line.
- `[[clear above]]` - Erase from the cursor to the beginning of the screen.
- `[[clear below]]` - Erase from the cursor to the end of the screen.

## Function Examples

- `ansi_clear_screen()` - Clear the screen.
- `ansi_reset()` - Resets all attributes to their default values.
- `ansi_fg(0)` - Sets the foreground color to black.

## Project Directory Structure

- `src` - Source files
- `include` - Header files
- `tests` - Test files
- `obj` - Compiled object files
- `lib` - Compiled library files
- `bin` - Compiled binaries.
- `Makefile` - Contains the commands to build the project.

## Compilation Instructions

To build:
```
make
```

## Implementation Notes:

- The code defines named constants for the first 16 colors.
- When setting the foreground or background color to one of the first 16 colors, the library will output the older ANSI color codes instead of the new 256 color codes.
  - For maximum compatibility, the library also does not use the `aixterm` color codes but instead sends either the `bright` or `dim` code before sending one of the basic 8 color codes.
- When setting the foreground or background color to a value above 15, the library will use the newer 256 color escape codes.
- The library does not support setting the screen mode or using the alternative screen buffer.

## License (MIT)

Copyright 2025, Andrew C. Young <andrew@vaelen.org>

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.