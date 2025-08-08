/*
 * MIT License
 * 
 * Copyright 2025, Andrew C. Young <andrew@vaelen.org>
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "../include/ansi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VERSION "1.0.0"
#define PROGRAM_NAME "ansi_parser"

static void print_usage(const char *program_name) {
    printf("Usage: %s [OPTIONS] [input_file] [output_file]\n", program_name);
    printf("\n");
    printf("Parse ANSI tags in text and convert them to ANSI escape sequences.\n");
    printf("\n");
    printf("OPTIONS:\n");
    printf("  -h, --help     Show this help message and exit\n");
    printf("  -v, --version  Show version information and exit\n");
    printf("  -i, --input    Specify input file (default: stdin)\n");
    printf("  -o, --output   Specify output file (default: stdout)\n");
    printf("\n");
    printf("EXAMPLES:\n");
    printf("  %s                           # Read from stdin, write to stdout\n", program_name);
    printf("  %s input.txt                 # Read from input.txt, write to stdout\n", program_name);
    printf("  %s input.txt output.txt      # Read from input.txt, write to output.txt\n", program_name);
    printf("  %s -i input.txt -o output.txt # Same as above using flags\n", program_name);
    printf("  echo '[[b]]Bold[[!b]]' | %s  # Parse tags from pipeline\n", program_name);
    printf("\n");
    printf("SUPPORTED TAGS:\n");
    printf("  Text attributes: [[b]], [[i]], [[u]], [[s]], [[blink]], [[reverse]], [[hidden]]\n");
    printf("  Disable with !: [[!b]], [[!i]], [[!u]], [[!s]], [[!blink]], [[!reverse]], [[!hidden]]\n");
    printf("  Colors: [[fg COLOR]], [[bg COLOR]], [[color FG,BG]]\n");
    printf("  Color reset: [[!fg]], [[!bg]]\n");
    printf("  Cursor: [[move LINE,COL]], [[move COL]], [[home]]\n");
    printf("  Clear: [[clear screen]], [[clear line]], [[clear right]], [[clear left]],\n");
    printf("         [[clear above]], [[clear below]]\n");
    printf("  Reset all: [[reset]]\n");
    printf("\n");
    printf("COLOR VALUES:\n");
    printf("  Numbers: 0-255 (0-7: basic, 8-15: bright, 16-255: extended)\n");
    printf("  Names: black, red, green, yellow, blue, magenta, cyan, white\n");
    printf("  Bright names: bright_black, bright_red, bright_green, etc.\n");
    printf("\n");
    printf("ESCAPE SEQUENCES:\n");
    printf("  \\\\  literal backslash    \\n  newline       \\t  tab\n");
    printf("  \\[  literal [           \\r  carriage return\n");
    printf("  \\123  octal notation     \\x41  hexadecimal notation\n");
}

static void print_version(void) {
    printf("%s version %s\n", PROGRAM_NAME, VERSION);
    printf("libANSI - A portable C library for handling ANSI escape sequences\n");
    printf("Copyright 2025, Andrew C. Young <andrew@vaelen.org>\n");
    printf("License: MIT\n");
}

int main(int argc, char *argv[]) {
    const char *input_filename = NULL;
    const char *output_filename = NULL;
    FILE *input_file = NULL;
    FILE *output_file = NULL;
    int i;
    int result = 0;
    
    /* Parse command line arguments */
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            print_version();
            return 0;
        } else if (strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--input") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: %s requires an argument\n", argv[i]);
                return 1;
            }
            input_filename = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: %s requires an argument\n", argv[i]);
                return 1;
            }
            output_filename = argv[++i];
        } else if (argv[i][0] == '-') {
            fprintf(stderr, "Error: Unknown option '%s'\n", argv[i]);
            fprintf(stderr, "Use '%s --help' for usage information.\n", argv[0]);
            return 1;
        } else {
            /* Positional arguments: input_file [output_file] */
            if (input_filename == NULL) {
                input_filename = argv[i];
            } else if (output_filename == NULL) {
                output_filename = argv[i];
            } else {
                fprintf(stderr, "Error: Too many arguments\n");
                fprintf(stderr, "Use '%s --help' for usage information.\n", argv[0]);
                return 1;
            }
        }
    }
    
    /* Open input file or use stdin */
    if (input_filename) {
        input_file = fopen(input_filename, "r");
        if (!input_file) {
            fprintf(stderr, "Error: Cannot open input file '%s'\n", input_filename);
            return 1;
        }
    } else {
        input_file = stdin;
    }
    
    /* Open output file or use stdout */
    if (output_filename) {
        output_file = fopen(output_filename, "w");
        if (!output_file) {
            fprintf(stderr, "Error: Cannot open output file '%s'\n", output_filename);
            if (input_file != stdin) {
                fclose(input_file);
            }
            return 1;
        }
    } else {
        output_file = stdout;
    }
    
    /* Process the input using the ANSI tag parser */
    if (ansi_parse_tags(input_file, output_file) < 0) {
        fprintf(stderr, "Error: Failed to process input\n");
        result = 1;
    }
    
    /* Clean up */
    if (input_file != stdin) {
        fclose(input_file);
    }
    if (output_file != stdout) {
        fclose(output_file);
    }
    
    return result;
}
