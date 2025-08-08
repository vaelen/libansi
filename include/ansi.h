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

#ifndef ANSI_H
#define ANSI_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Color constants for first 16 colors */
#define ANSI_COLOR_BLACK    0
#define ANSI_COLOR_RED      1
#define ANSI_COLOR_GREEN    2
#define ANSI_COLOR_YELLOW   3
#define ANSI_COLOR_BLUE     4
#define ANSI_COLOR_MAGENTA  5
#define ANSI_COLOR_CYAN     6
#define ANSI_COLOR_WHITE    7
#define ANSI_COLOR_BRIGHT_BLACK    8
#define ANSI_COLOR_BRIGHT_RED      9
#define ANSI_COLOR_BRIGHT_GREEN    10
#define ANSI_COLOR_BRIGHT_YELLOW   11
#define ANSI_COLOR_BRIGHT_BLUE     12
#define ANSI_COLOR_BRIGHT_MAGENTA  13
#define ANSI_COLOR_BRIGHT_CYAN     14
#define ANSI_COLOR_BRIGHT_WHITE    15

/* ANSI escape sequence functions */

/* Reset and basic attributes */

/**
 * @brief Reset all ANSI attributes to their default values.
 * @param file The file stream to write to.
 * @return The number of characters written, or negative on error.
 */
int ansi_reset(FILE *file);

/**
 * @brief Reset all ANSI attributes to their default values (buffer version).
 * @param buffer The buffer to write the escape sequence to.
 * @param bufsize The size of the buffer.
 * @return The number of characters written, or negative on error.
 */
int ansi_reset_buffer(char *buffer, int bufsize);

/* Text attribute functions */

/**
 * @brief Enable bold text attribute.
 * @param file The file stream to write to.
 * @return The number of characters written, or negative on error.
 */
int ansi_bold(FILE *file);

/**
 * @brief Enable bold text attribute (buffer version).
 * @param buffer The buffer to write the escape sequence to.
 * @param bufsize The size of the buffer.
 * @return The number of characters written, or negative on error.
 */
int ansi_bold_buffer(char *buffer, int bufsize);

/**
 * @brief Disable bold text attribute.
 * @param file The file stream to write to.
 * @return The number of characters written, or negative on error.
 */
int ansi_bold_off(FILE *file);

/**
 * @brief Disable bold text attribute (buffer version).
 * @param buffer The buffer to write the escape sequence to.
 * @param bufsize The size of the buffer.
 * @return The number of characters written, or negative on error.
 */
int ansi_bold_off_buffer(char *buffer, int bufsize);

/** @brief Enable italic text attribute. */
int ansi_italic(FILE *file);
/** @brief Enable italic text attribute (buffer version). */
int ansi_italic_buffer(char *buffer, int bufsize);
/** @brief Disable italic text attribute. */
int ansi_italic_off(FILE *file);
/** @brief Disable italic text attribute (buffer version). */
int ansi_italic_off_buffer(char *buffer, int bufsize);

/** @brief Enable underline text attribute. */
int ansi_underline(FILE *file);
/** @brief Enable underline text attribute (buffer version). */
int ansi_underline_buffer(char *buffer, int bufsize);
/** @brief Disable underline text attribute. */
int ansi_underline_off(FILE *file);
/** @brief Disable underline text attribute (buffer version). */
int ansi_underline_off_buffer(char *buffer, int bufsize);

/** @brief Enable strikethrough text attribute. */
int ansi_strikethrough(FILE *file);
/** @brief Enable strikethrough text attribute (buffer version). */
int ansi_strikethrough_buffer(char *buffer, int bufsize);
/** @brief Disable strikethrough text attribute. */
int ansi_strikethrough_off(FILE *file);
/** @brief Disable strikethrough text attribute (buffer version). */
int ansi_strikethrough_off_buffer(char *buffer, int bufsize);

/** @brief Enable blinking text attribute. */
int ansi_blink(FILE *file);
/** @brief Enable blinking text attribute (buffer version). */
int ansi_blink_buffer(char *buffer, int bufsize);
/** @brief Disable blinking text attribute. */
int ansi_blink_off(FILE *file);
/** @brief Disable blinking text attribute (buffer version). */
int ansi_blink_off_buffer(char *buffer, int bufsize);

/** @brief Enable reverse/inverse text attribute. */
int ansi_reverse(FILE *file);
/** @brief Enable reverse/inverse text attribute (buffer version). */
int ansi_reverse_buffer(char *buffer, int bufsize);
/** @brief Disable reverse/inverse text attribute. */
int ansi_reverse_off(FILE *file);
/** @brief Disable reverse/inverse text attribute (buffer version). */
int ansi_reverse_off_buffer(char *buffer, int bufsize);

/** @brief Enable hidden/invisible text attribute. */
int ansi_hidden(FILE *file);
/** @brief Enable hidden/invisible text attribute (buffer version). */
int ansi_hidden_buffer(char *buffer, int bufsize);
/** @brief Disable hidden/invisible text attribute. */
int ansi_hidden_off(FILE *file);
/** @brief Disable hidden/invisible text attribute (buffer version). */
int ansi_hidden_off_buffer(char *buffer, int bufsize);

/* Color functions */

/**
 * @brief Set foreground color (0-255).
 * @param file The file stream to write to.
 * @param color Color value (0-7: basic, 8-15: bright, 16-255: extended).
 * @return The number of characters written, or negative on error.
 */
int ansi_fg(FILE *file, int color);

/**
 * @brief Set foreground color (buffer version).
 * @param buffer The buffer to write the escape sequence to.
 * @param bufsize The size of the buffer.
 * @param color Color value (0-7: basic, 8-15: bright, 16-255: extended).
 * @return The number of characters written, or negative on error.
 */
int ansi_fg_buffer(char *buffer, int bufsize, int color);

/** @brief Reset foreground color to default. */
int ansi_fg_reset(FILE *file);
/** @brief Reset foreground color to default (buffer version). */
int ansi_fg_reset_buffer(char *buffer, int bufsize);

/**
 * @brief Set background color (0-255).
 * @param file The file stream to write to.
 * @param color Color value (0-7: basic, 8-15: bright, 16-255: extended).
 * @return The number of characters written, or negative on error.
 */
int ansi_bg(FILE *file, int color);

/**
 * @brief Set background color (buffer version).
 * @param buffer The buffer to write the escape sequence to.
 * @param bufsize The size of the buffer.
 * @param color Color value (0-7: basic, 8-15: bright, 16-255: extended).
 * @return The number of characters written, or negative on error.
 */
int ansi_bg_buffer(char *buffer, int bufsize, int color);

/** @brief Reset background color to default. */
int ansi_bg_reset(FILE *file);
/** @brief Reset background color to default (buffer version). */
int ansi_bg_reset_buffer(char *buffer, int bufsize);

/**
 * @brief Set both foreground and background colors in one escape sequence.
 * @param file The file stream to write to.
 * @param fg_color Foreground color value (0-7: basic, 8-15: bright, 16-255: extended).
 * @param bg_color Background color value (0-7: basic, 8-15: bright, 16-255: extended).
 * @return The number of characters written, or negative on error.
 */
int ansi_color(FILE *file, int fg_color, int bg_color);

/**
 * @brief Set both foreground and background colors in one escape sequence (buffer version).
 * @param buffer The buffer to write the escape sequence to.
 * @param bufsize The size of the buffer.
 * @param fg_color Foreground color value (0-7: basic, 8-15: bright, 16-255: extended).
 * @param bg_color Background color value (0-7: basic, 8-15: bright, 16-255: extended).
 * @return The number of characters written, or negative on error.
 */
int ansi_color_buffer(char *buffer, int bufsize, int fg_color, int bg_color);

/* Cursor control functions */

/** @brief Move cursor to specified line and column. */
int ansi_move(FILE *file, int line, int column);
/** @brief Move cursor to specified line and column (buffer version). */
int ansi_move_buffer(char *buffer, int bufsize, int line, int column);
/** @brief Move cursor to specified column on current line. */
int ansi_move_column(FILE *file, int column);
/** @brief Move cursor to specified column on current line (buffer version). */
int ansi_move_column_buffer(char *buffer, int bufsize, int column);
/** @brief Move cursor to home position (0,0). */
int ansi_home(FILE *file);
/** @brief Move cursor to home position (buffer version). */
int ansi_home_buffer(char *buffer, int bufsize);

/* Screen erase functions */

/** @brief Clear the entire screen. */
int ansi_clear_screen(FILE *file);
/** @brief Clear the entire screen (buffer version). */
int ansi_clear_screen_buffer(char *buffer, int bufsize);
/** @brief Clear the current line. */
int ansi_clear_line(FILE *file);
/** @brief Clear the current line (buffer version). */
int ansi_clear_line_buffer(char *buffer, int bufsize);
/** @brief Clear from cursor to end of line. */
int ansi_clear_right(FILE *file);
/** @brief Clear from cursor to end of line (buffer version). */
int ansi_clear_right_buffer(char *buffer, int bufsize);
/** @brief Clear from cursor to beginning of line. */
int ansi_clear_left(FILE *file);
/** @brief Clear from cursor to beginning of line (buffer version). */
int ansi_clear_left_buffer(char *buffer, int bufsize);
/** @brief Clear from cursor to beginning of screen. */
int ansi_clear_above(FILE *file);
/** @brief Clear from cursor to beginning of screen (buffer version). */
int ansi_clear_above_buffer(char *buffer, int bufsize);
/** @brief Clear from cursor to end of screen. */
int ansi_clear_below(FILE *file);
/** @brief Clear from cursor to end of screen (buffer version). */
int ansi_clear_below_buffer(char *buffer, int bufsize);

/* Tag parsing function */

/**
 * @brief Parse ANSI tags from input file and write escape sequences to output file.
 * @param input_file The input file containing tagged text.
 * @param output_file The output file to write processed text with ANSI codes.
 * @return The total number of characters written, or negative on error.
 */
int ansi_parse_tags(FILE *input_file, FILE *output_file);

/**
 * @brief Parse ANSI tags in a string buffer and convert to escape sequences.
 * @param input Input string containing tags like [[b]], [[fg 1]], etc.
 * @param output Output buffer to write processed text with ANSI codes.
 * @param output_size Size of the output buffer.
 * @return The number of characters written to output buffer, or negative on error.
 */
int ansi_parse_tags_buffer(const char *input, char *output, int output_size);

/* Stateful tag parsing */

/**
 * @brief Parser state structure for stateful tag parsing.
 */
typedef struct {
    char partial_tag[256];  /**< Buffer for partial tag data */
    int partial_len;        /**< Length of partial tag data */
    int in_tag;             /**< Whether we're currently inside a tag */
    int in_escape;          /**< Whether we're currently processing an escape sequence */
    char escape_buffer[4];  /**< Buffer for partial escape sequence */
    int escape_len;         /**< Length of partial escape sequence */
} ansi_parse_state_t;

/**
 * @brief Initialize parser state.
 * @param state Pointer to parser state structure.
 */
void ansi_parse_state_init(ansi_parse_state_t *state);

/**
 * @brief Parse ANSI tags with state management for streaming data.
 * @param state Parser state to maintain between calls.
 * @param input Input string chunk containing tags.
 * @param input_len Length of input chunk.
 * @param output Output buffer to write processed text with ANSI codes.
 * @param output_size Size of the output buffer.
 * @param bytes_consumed Pointer to store number of input bytes consumed.
 * @return The number of characters written to output buffer, or negative on error.
 */
int ansi_parse_tags_stateful(ansi_parse_state_t *state, const char *input, int input_len, 
                              char *output, int output_size, int *bytes_consumed);

#ifdef __cplusplus
}
#endif

#endif /* ANSI_H */
