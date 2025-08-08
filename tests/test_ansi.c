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
#include <string.h>
#include <assert.h>

#define TEST_BUFFER_SIZE 256

/* Test counter */
static int tests_run = 0;
static int tests_passed = 0;

/* Test helper macros */
#define RUN_TEST(test_func) do { \
    printf("Running " #test_func "... "); \
    tests_run++; \
    if (test_func()) { \
        printf("PASSED\n"); \
        tests_passed++; \
    } else { \
        printf("FAILED\n"); \
    } \
} while(0)

#define ASSERT_STR_EQ(expected, actual) do { \
    if (strcmp(expected, actual) != 0) { \
        printf("Expected: '%s', Got: '%s'\n", expected, actual); \
        return 0; \
    } \
} while(0)

#define ASSERT_EQ(expected, actual) do { \
    if (expected != actual) { \
        printf("Expected: %d, Got: %d\n", expected, actual); \
        return 0; \
    } \
} while(0)

/* Test functions */

int test_ansi_reset(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_reset_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[0m", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_bold(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_bold_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[1m", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_bold_off(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_bold_off_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[22m", buffer);
    ASSERT_EQ(5, result);
    return 1;
}

int test_ansi_italic(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_italic_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[3m", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_italic_off(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_italic_off_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[23m", buffer);
    ASSERT_EQ(5, result);
    return 1;
}

int test_ansi_underline(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_underline_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[4m", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_underline_off(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_underline_off_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[24m", buffer);
    ASSERT_EQ(5, result);
    return 1;
}

int test_ansi_strikethrough(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_strikethrough_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[9m", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_strikethrough_off(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_strikethrough_off_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[29m", buffer);
    ASSERT_EQ(5, result);
    return 1;
}

int test_ansi_blink(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_blink_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[5m", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_blink_off(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_blink_off_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[25m", buffer);
    ASSERT_EQ(5, result);
    return 1;
}

int test_ansi_reverse(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_reverse_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[7m", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_reverse_off(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_reverse_off_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[27m", buffer);
    ASSERT_EQ(5, result);
    return 1;
}

int test_ansi_hidden(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_hidden_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[8m", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_hidden_off(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_hidden_off_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[28m", buffer);
    ASSERT_EQ(5, result);
    return 1;
}

int test_ansi_fg_basic_color(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_fg_buffer(buffer, TEST_BUFFER_SIZE, ANSI_COLOR_RED);
    ASSERT_STR_EQ("\033[2;31m", buffer);
    ASSERT_EQ(7, result);
    return 1;
}

int test_ansi_fg_bright_color(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_fg_buffer(buffer, TEST_BUFFER_SIZE, ANSI_COLOR_BRIGHT_RED);
    ASSERT_STR_EQ("\033[1;31m", buffer);
    ASSERT_EQ(7, result);
    return 1;
}

int test_ansi_fg_256_color(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_fg_buffer(buffer, TEST_BUFFER_SIZE, 100);
    ASSERT_STR_EQ("\033[38;5;100m", buffer);
    ASSERT_EQ(11, result);
    return 1;
}

int test_ansi_fg_reset(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_fg_reset_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[39m", buffer);
    ASSERT_EQ(5, result);
    return 1;
}

int test_ansi_bg_basic_color(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_bg_buffer(buffer, TEST_BUFFER_SIZE, ANSI_COLOR_BLUE);
    ASSERT_STR_EQ("\033[2;44m", buffer);
    ASSERT_EQ(7, result);
    return 1;
}

int test_ansi_bg_reset(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_bg_reset_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[49m", buffer);
    ASSERT_EQ(5, result);
    return 1;
}

int test_ansi_move(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_move_buffer(buffer, TEST_BUFFER_SIZE, 10, 20);
    ASSERT_STR_EQ("\033[10;20H", buffer);
    ASSERT_EQ(8, result);
    return 1;
}

int test_ansi_move_column(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_move_column_buffer(buffer, TEST_BUFFER_SIZE, 15);
    ASSERT_STR_EQ("\033[15G", buffer);
    ASSERT_EQ(5, result);
    return 1;
}

int test_ansi_home(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_home_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[H", buffer);
    ASSERT_EQ(3, result);
    return 1;
}

int test_ansi_clear_screen(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_clear_screen_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[2J", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_clear_line(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_clear_line_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[2K", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_clear_right(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_clear_right_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[0K", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_clear_left(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_clear_left_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[1K", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_clear_above(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_clear_above_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[1J", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_clear_below(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_clear_below_buffer(buffer, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[0J", buffer);
    ASSERT_EQ(4, result);
    return 1;
}

int test_ansi_parse_tags_bold(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[b]]Hello[[!b]] World";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[1mHello\033[22m World", output);
    return 1;
}

int test_ansi_parse_tags_color(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[fg 1]]Red text[[!fg]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[2;31mRed text\033[39m", output);
    return 1;
}

int test_ansi_parse_tags_move(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[move 5,10]]Positioned text";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[5;10HPositioned text", output);
    return 1;
}

int test_ansi_parse_tags_clear(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[clear screen]]Cleared";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[2JCleared", output);
    return 1;
}

int test_buffer_too_small(void) {
    char buffer[4];  /* Too small buffer for "\033[0m" (4 chars + null = 5 bytes needed) */
    int result = ansi_reset_buffer(buffer, 4);
    ASSERT_EQ(-1, result);  /* Should return error */
    return 1;
}

int test_invalid_color(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_fg_buffer(buffer, TEST_BUFFER_SIZE, -1);
    ASSERT_EQ(-1, result);  /* Should return error */
    
    result = ansi_fg_buffer(buffer, TEST_BUFFER_SIZE, 256);
    ASSERT_EQ(-1, result);  /* Should return error */
    return 1;
}

int test_ansi_fg_color_0_7_dim(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_fg_buffer(buffer, TEST_BUFFER_SIZE, 0);  /* Black with dim */
    ASSERT_STR_EQ("\033[2;30m", buffer);
    ASSERT_EQ(7, result);
    return 1;
}

int test_ansi_fg_color_8_15_bright(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_fg_buffer(buffer, TEST_BUFFER_SIZE, 8);  /* Bright black */
    ASSERT_STR_EQ("\033[1;30m", buffer);
    ASSERT_EQ(7, result);
    return 1;
}

int test_ansi_bg_color_0_7_dim(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_bg_buffer(buffer, TEST_BUFFER_SIZE, 0);  /* Black background with dim */
    ASSERT_STR_EQ("\033[2;40m", buffer);
    ASSERT_EQ(7, result);
    return 1;
}

int test_ansi_bg_color_8_15_bright(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_bg_buffer(buffer, TEST_BUFFER_SIZE, 8);  /* Bright black background */
    ASSERT_STR_EQ("\033[100m", buffer);
    ASSERT_EQ(6, result);
    return 1;
}

int test_ansi_parse_tags_color_name_red(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[fg red]]Red text[[!fg]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[2;31mRed text\033[39m", output);
    return 1;
}

int test_ansi_parse_tags_color_name_bright_blue(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[fg bright_blue]]Blue text[[!fg]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[1;34mBlue text\033[39m", output);
    return 1;
}

int test_ansi_parse_tags_bg_color_name(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[bg green]]Green background[[!bg]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[2;42mGreen background\033[49m", output);
    return 1;
}

int test_ansi_parse_tags_bg_bright_color_name(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[bg bright_red]]Bright red background[[!bg]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[101mBright red background\033[49m", output);
    return 1;
}

int test_ansi_parse_tags_invalid_color_name(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[fg invalid_color]]No color change[[!fg]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("No color change\033[39m", output);
    return 1;
}

int test_ansi_parse_tags_stateful_split_tag(void) {
    ansi_parse_state_t state;
    char output[TEST_BUFFER_SIZE];
    char total_output[TEST_BUFFER_SIZE];
    int bytes_consumed;
    int total_output_len = 0;
    
    const char *input = "Normal [[b]]Bold";
    int input_len = strlen(input);
    int chunk_size = 9; /* This will split the tag "[[b]]" across calls */
    int pos = 0;
    
    ansi_parse_state_init(&state);
    total_output[0] = '\0';
    
    while (pos < input_len) {
        int remaining = input_len - pos;
        int this_chunk = (remaining < chunk_size) ? remaining : chunk_size;
        
        int output_len = ansi_parse_tags_stateful(&state, input + pos, this_chunk, 
                                                   output, TEST_BUFFER_SIZE, &bytes_consumed);
        
        if (output_len > 0) {
            strcat(total_output, output);
            total_output_len += output_len;
        }
        
        pos += bytes_consumed;
        
        /* Prevent infinite loop if no progress */
        if (bytes_consumed == 0) {
            break;
        }
    }
    
    ASSERT_STR_EQ("Normal \033[1mBold", total_output);
    return 1;
}

int test_ansi_parse_tags_stateful_complete_tag(void) {
    ansi_parse_state_t state;
    char output[TEST_BUFFER_SIZE];
    int bytes_consumed;
    const char *input = "[[fg red]]Red text[[!fg]]";
    
    ansi_parse_state_init(&state);
    
    ansi_parse_tags_stateful(&state, input, strlen(input), 
                             output, TEST_BUFFER_SIZE, &bytes_consumed);
    
    ASSERT_STR_EQ("\033[2;31mRed text\033[39m", output);
    ASSERT_EQ((int)strlen(input), bytes_consumed);
    return 1;
}

int test_ansi_color_basic_colors(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_color_buffer(buffer, TEST_BUFFER_SIZE, ANSI_COLOR_RED, ANSI_COLOR_BLUE);
    ASSERT_STR_EQ("\033[2;31;2;44m", buffer);
    ASSERT_EQ(12, result);
    return 1;
}

int test_ansi_color_bright_colors(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_color_buffer(buffer, TEST_BUFFER_SIZE, ANSI_COLOR_BRIGHT_GREEN, ANSI_COLOR_BRIGHT_YELLOW);
    ASSERT_STR_EQ("\033[1;32;103m", buffer);
    ASSERT_EQ(11, result);
    return 1;
}

int test_ansi_color_256_colors(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_color_buffer(buffer, TEST_BUFFER_SIZE, 100, 200);
    ASSERT_STR_EQ("\033[38;5;100;48;5;200m", buffer);
    ASSERT_EQ(20, result);
    return 1;
}

int test_ansi_color_mixed_ranges(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_color_buffer(buffer, TEST_BUFFER_SIZE, ANSI_COLOR_RED, ANSI_COLOR_BRIGHT_WHITE);
    ASSERT_STR_EQ("\033[2;31;107m", buffer);
    ASSERT_EQ(11, result);
    return 1;
}

int test_ansi_color_invalid_colors(void) {
    char buffer[TEST_BUFFER_SIZE];
    int result = ansi_color_buffer(buffer, TEST_BUFFER_SIZE, -1, 5);
    ASSERT_EQ(-1, result);
    
    result = ansi_color_buffer(buffer, TEST_BUFFER_SIZE, 5, 256);
    ASSERT_EQ(-1, result);
    return 1;
}

int test_ansi_parse_tags_color_tag_numbers(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[color 1,4]]Red on blue[[reset]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[2;31;2;44mRed on blue\033[0m", output);
    return 1;
}

int test_ansi_parse_tags_color_tag_names(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[color red,bright_green]]Text[[reset]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[2;31;102mText\033[0m", output);
    return 1;
}

int test_ansi_parse_tags_color_tag_mixed(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[color 100,bright_white]]Extended fg, bright bg[[reset]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("\033[38;5;100;107mExtended fg, bright bg\033[0m", output);
    return 1;
}

int test_ansi_parse_tags_color_tag_invalid(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "[[color invalid]]No change[[reset]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("No change\033[0m", output);
    return 1;
}

int test_ansi_parse_escape_sequences_basic(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "Line 1\\nLine 2\\tTabbed\\\\Backslash";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("Line 1\nLine 2\tTabbed\\Backslash", output);
    return 1;
}

int test_ansi_parse_escape_sequences_bracket(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "\\[[b]]Not a tag[[b]]Real tag[[!b]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("[[b]]Not a tag\033[1mReal tag\033[22m", output);
    return 1;
}

int test_ansi_parse_escape_sequences_hex(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "Hex: \\x41\\x42\\x43";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("Hex: ABC", output);
    return 1;
}

int test_ansi_parse_escape_sequences_octal(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "Octal: \\101\\102\\103";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("Octal: ABC", output);
    return 1;
}

int test_ansi_parse_escape_sequences_mixed(void) {
    char output[TEST_BUFFER_SIZE];
    const char *input = "\\[[fg red]]Escaped tag\\x20and\\x20hex\\n[[fg blue]]Real tag[[!fg]]";
    ansi_parse_tags_buffer(input, output, TEST_BUFFER_SIZE);
    ASSERT_STR_EQ("[[fg red]]Escaped tag and hex\n\033[2;34mReal tag\033[39m", output);
    return 1;
}

/* Main test runner */
int main(void) {
    printf("Running libANSI tests...\n\n");
    
    /* Text attribute tests */
    RUN_TEST(test_ansi_reset);
    RUN_TEST(test_ansi_bold);
    RUN_TEST(test_ansi_bold_off);
    RUN_TEST(test_ansi_italic);
    RUN_TEST(test_ansi_italic_off);
    RUN_TEST(test_ansi_underline);
    RUN_TEST(test_ansi_underline_off);
    RUN_TEST(test_ansi_strikethrough);
    RUN_TEST(test_ansi_strikethrough_off);
    RUN_TEST(test_ansi_blink);
    RUN_TEST(test_ansi_blink_off);
    RUN_TEST(test_ansi_reverse);
    RUN_TEST(test_ansi_reverse_off);
    RUN_TEST(test_ansi_hidden);
    RUN_TEST(test_ansi_hidden_off);
    
    /* Color tests */
    RUN_TEST(test_ansi_fg_basic_color);
    RUN_TEST(test_ansi_fg_bright_color);
    RUN_TEST(test_ansi_fg_256_color);
    RUN_TEST(test_ansi_fg_reset);
    RUN_TEST(test_ansi_bg_basic_color);
    RUN_TEST(test_ansi_bg_reset);
    
    /* Cursor control tests */
    RUN_TEST(test_ansi_move);
    RUN_TEST(test_ansi_move_column);
    RUN_TEST(test_ansi_home);
    
    /* Screen erase tests */
    RUN_TEST(test_ansi_clear_screen);
    RUN_TEST(test_ansi_clear_line);
    RUN_TEST(test_ansi_clear_right);
    RUN_TEST(test_ansi_clear_left);
    RUN_TEST(test_ansi_clear_above);
    RUN_TEST(test_ansi_clear_below);
    
    /* Tag parsing tests */
    RUN_TEST(test_ansi_parse_tags_bold);
    RUN_TEST(test_ansi_parse_tags_color);
    RUN_TEST(test_ansi_parse_tags_move);
    RUN_TEST(test_ansi_parse_tags_clear);
    
    /* Error handling tests */
    RUN_TEST(test_buffer_too_small);
    RUN_TEST(test_invalid_color);
    
    /* Color range tests */
    RUN_TEST(test_ansi_fg_color_0_7_dim);
    RUN_TEST(test_ansi_fg_color_8_15_bright);
    RUN_TEST(test_ansi_bg_color_0_7_dim);
    RUN_TEST(test_ansi_bg_color_8_15_bright);
    
    /* Color name tests */
    RUN_TEST(test_ansi_parse_tags_color_name_red);
    RUN_TEST(test_ansi_parse_tags_color_name_bright_blue);
    RUN_TEST(test_ansi_parse_tags_bg_color_name);
    RUN_TEST(test_ansi_parse_tags_bg_bright_color_name);
    RUN_TEST(test_ansi_parse_tags_invalid_color_name);
    
    /* Stateful parsing tests */
    RUN_TEST(test_ansi_parse_tags_stateful_split_tag);
    RUN_TEST(test_ansi_parse_tags_stateful_complete_tag);
    
    /* Combined color tests */
    RUN_TEST(test_ansi_color_basic_colors);
    RUN_TEST(test_ansi_color_bright_colors);
    RUN_TEST(test_ansi_color_256_colors);
    RUN_TEST(test_ansi_color_mixed_ranges);
    RUN_TEST(test_ansi_color_invalid_colors);
    
    /* Color tag tests */
    RUN_TEST(test_ansi_parse_tags_color_tag_numbers);
    RUN_TEST(test_ansi_parse_tags_color_tag_names);
    RUN_TEST(test_ansi_parse_tags_color_tag_mixed);
    RUN_TEST(test_ansi_parse_tags_color_tag_invalid);
    
    /* Escape sequence tests */
    RUN_TEST(test_ansi_parse_escape_sequences_basic);
    RUN_TEST(test_ansi_parse_escape_sequences_bracket);
    RUN_TEST(test_ansi_parse_escape_sequences_hex);
    RUN_TEST(test_ansi_parse_escape_sequences_octal);
    RUN_TEST(test_ansi_parse_escape_sequences_mixed);
    
    /* Print results */
    printf("\n=== Test Results ===\n");
    printf("Tests run: %d\n", tests_run);
    printf("Tests passed: %d\n", tests_passed);
    printf("Tests failed: %d\n", tests_run - tests_passed);
    
    if (tests_passed == tests_run) {
        printf("All tests PASSED!\n");
        return 0;
    } else {
        printf("Some tests FAILED!\n");
        return 1;
    }
}
