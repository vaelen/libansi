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
#include <stdlib.h>

/* Helper function to safely append string to buffer */
static int append_to_buffer(char *buffer, int bufsize, const char *str) {
    int len = strlen(str);
    if (len + 1 > bufsize) {  /* +1 for null terminator */
        return -1; /* Buffer too small */
    }
    strcpy(buffer, str);
    return len;
}

/* Reset functions */
int ansi_reset_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[0m");
}

int ansi_reset(FILE *file) {
    return fprintf(file, "\033[0m");
}

/* Bold functions */
int ansi_bold_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[1m");
}

int ansi_bold(FILE *file) {
    return fprintf(file, "\033[1m");
}

int ansi_bold_off_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[22m");
}

int ansi_bold_off(FILE *file) {
    return fprintf(file, "\033[22m");
}

/* Italic functions */
int ansi_italic_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[3m");
}

int ansi_italic(FILE *file) {
    return fprintf(file, "\033[3m");
}

int ansi_italic_off_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[23m");
}

int ansi_italic_off(FILE *file) {
    return fprintf(file, "\033[23m");
}

/* Underline functions */
int ansi_underline_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[4m");
}

int ansi_underline(FILE *file) {
    return fprintf(file, "\033[4m");
}

int ansi_underline_off_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[24m");
}

int ansi_underline_off(FILE *file) {
    return fprintf(file, "\033[24m");
}

/* Strikethrough functions */
int ansi_strikethrough_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[9m");
}

int ansi_strikethrough(FILE *file) {
    return fprintf(file, "\033[9m");
}

int ansi_strikethrough_off_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[29m");
}

int ansi_strikethrough_off(FILE *file) {
    return fprintf(file, "\033[29m");
}

/* Blink functions */
int ansi_blink_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[5m");
}

int ansi_blink(FILE *file) {
    return fprintf(file, "\033[5m");
}

int ansi_blink_off_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[25m");
}

int ansi_blink_off(FILE *file) {
    return fprintf(file, "\033[25m");
}

/* Reverse functions */
int ansi_reverse_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[7m");
}

int ansi_reverse(FILE *file) {
    return fprintf(file, "\033[7m");
}

int ansi_reverse_off_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[27m");
}

int ansi_reverse_off(FILE *file) {
    return fprintf(file, "\033[27m");
}

/* Hidden functions */
int ansi_hidden_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[8m");
}

int ansi_hidden(FILE *file) {
    return fprintf(file, "\033[8m");
}

int ansi_hidden_off_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[28m");
}

int ansi_hidden_off(FILE *file) {
    return fprintf(file, "\033[28m");
}

/* Foreground color functions */
int ansi_fg_buffer(char *buffer, int bufsize, int color) {
    char sequence[16];
    
    if (color < 0 || color > 255) {
        return -1; /* Invalid color */
    }
    
    if (color <= 7) {
        /* Basic colors (0-7) with dim attribute for compatibility */
        sprintf(sequence, "\033[2;%dm", 30 + color);
    } else if (color <= 15) {
        /* Bright colors (8-15) with bright attribute for compatibility */
        sprintf(sequence, "\033[1;%dm", 30 + (color - 8));
    } else {
        /* 256 colors */
        sprintf(sequence, "\033[38;5;%dm", color);
    }
    
    return append_to_buffer(buffer, bufsize, sequence);
}

int ansi_fg(FILE *file, int color) {
    if (color < 0 || color > 255) {
        return -1; /* Invalid color */
    }
    
    if (color <= 7) {
        /* Basic colors (0-7) with dim attribute for compatibility */
        return fprintf(file, "\033[2;%dm", 30 + color);
    } else if (color <= 15) {
        /* Bright colors (8-15) with bright attribute for compatibility */
        return fprintf(file, "\033[1;%dm", 30 + (color - 8));
    } else {
        /* 256 colors */
        return fprintf(file, "\033[38;5;%dm", color);
    }
}

int ansi_fg_reset_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[39m");
}

int ansi_fg_reset(FILE *file) {
    return fprintf(file, "\033[39m");
}

/* Background color functions */
int ansi_bg_buffer(char *buffer, int bufsize, int color) {
    char sequence[16];
    
    if (color < 0 || color > 255) {
        return -1; /* Invalid color */
    }
    
    if (color <= 7) {
        /* Basic colors (0-7) with dim attribute for compatibility */
        sprintf(sequence, "\033[2;%dm", 40 + color);
    } else if (color <= 15) {
        /* Bright colors (8-15) using aixterm codes (100-107) */
        sprintf(sequence, "\033[%dm", 100 + (color - 8));
    } else {
        /* 256 colors */
        sprintf(sequence, "\033[48;5;%dm", color);
    }
    
    return append_to_buffer(buffer, bufsize, sequence);
}

int ansi_bg(FILE *file, int color) {
    if (color < 0 || color > 255) {
        return -1; /* Invalid color */
    }
    
    if (color <= 7) {
        /* Basic colors (0-7) with dim attribute for compatibility */
        return fprintf(file, "\033[2;%dm", 40 + color);
    } else if (color <= 15) {
        /* Bright colors (8-15) using aixterm codes (100-107) */
        return fprintf(file, "\033[%dm", 100 + (color - 8));
    } else {
        /* 256 colors */
        return fprintf(file, "\033[48;5;%dm", color);
    }
}

int ansi_bg_reset_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[49m");
}

int ansi_bg_reset(FILE *file) {
    return fprintf(file, "\033[49m");
}

/* Combined color functions */
int ansi_color(FILE *file, int fg_color, int bg_color) {
    char fg_part[16], bg_part[16];
    
    if (fg_color < 0 || fg_color > 255 || bg_color < 0 || bg_color > 255) {
        return -1; /* Invalid color */
    }
    
    /* Generate foreground part */
    if (fg_color <= 7) {
        sprintf(fg_part, "2;%d", 30 + fg_color);
    } else if (fg_color <= 15) {
        sprintf(fg_part, "1;%d", 30 + (fg_color - 8));
    } else {
        sprintf(fg_part, "38;5;%d", fg_color);
    }
    
    /* Generate background part */
    if (bg_color <= 7) {
        sprintf(bg_part, "2;%d", 40 + bg_color);
    } else if (bg_color <= 15) {
        sprintf(bg_part, "%d", 100 + (bg_color - 8));
    } else {
        sprintf(bg_part, "48;5;%d", bg_color);
    }
    
    return fprintf(file, "\033[%s;%sm", fg_part, bg_part);
}

int ansi_color_buffer(char *buffer, int bufsize, int fg_color, int bg_color) {
    char fg_part[16], bg_part[16];
    char sequence[64];
    
    if (fg_color < 0 || fg_color > 255 || bg_color < 0 || bg_color > 255) {
        return -1; /* Invalid color */
    }
    
    /* Generate foreground part */
    if (fg_color <= 7) {
        sprintf(fg_part, "2;%d", 30 + fg_color);
    } else if (fg_color <= 15) {
        sprintf(fg_part, "1;%d", 30 + (fg_color - 8));
    } else {
        sprintf(fg_part, "38;5;%d", fg_color);
    }
    
    /* Generate background part */
    if (bg_color <= 7) {
        sprintf(bg_part, "2;%d", 40 + bg_color);
    } else if (bg_color <= 15) {
        sprintf(bg_part, "%d", 100 + (bg_color - 8));
    } else {
        sprintf(bg_part, "48;5;%d", bg_color);
    }
    
    sprintf(sequence, "\033[%s;%sm", fg_part, bg_part);
    return append_to_buffer(buffer, bufsize, sequence);
}

/* Cursor control functions */
int ansi_move_buffer(char *buffer, int bufsize, int line, int column) {
    char sequence[32];
    sprintf(sequence, "\033[%d;%dH", line, column);
    return append_to_buffer(buffer, bufsize, sequence);
}

int ansi_move(FILE *file, int line, int column) {
    return fprintf(file, "\033[%d;%dH", line, column);
}

int ansi_move_column_buffer(char *buffer, int bufsize, int column) {
    char sequence[16];
    sprintf(sequence, "\033[%dG", column);
    return append_to_buffer(buffer, bufsize, sequence);
}

int ansi_move_column(FILE *file, int column) {
    return fprintf(file, "\033[%dG", column);
}

int ansi_home_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[H");
}

int ansi_home(FILE *file) {
    return fprintf(file, "\033[H");
}

/* Screen erase functions */
int ansi_clear_screen_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[2J");
}

int ansi_clear_screen(FILE *file) {
    return fprintf(file, "\033[2J");
}

int ansi_clear_line_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[2K");
}

int ansi_clear_line(FILE *file) {
    return fprintf(file, "\033[2K");
}

int ansi_clear_right_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[0K");
}

int ansi_clear_right(FILE *file) {
    return fprintf(file, "\033[0K");
}

int ansi_clear_left_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[1K");
}

int ansi_clear_left(FILE *file) {
    return fprintf(file, "\033[1K");
}

int ansi_clear_above_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[1J");
}

int ansi_clear_above(FILE *file) {
    return fprintf(file, "\033[1J");
}

int ansi_clear_below_buffer(char *buffer, int bufsize) {
    return append_to_buffer(buffer, bufsize, "\033[0J");
}

int ansi_clear_below(FILE *file) {
    return fprintf(file, "\033[0J");
}

/* Helper function to generate combined color escape sequence */
static int generate_color_sequence(char *escape_seq, int fg_color, int bg_color) {
    char fg_part[16], bg_part[16];
    
    if (fg_color < 0 || fg_color > 255 || bg_color < 0 || bg_color > 255) {
        escape_seq[0] = '\0';
        return -1;
    }
    
    /* Generate foreground part */
    if (fg_color <= 7) {
        sprintf(fg_part, "2;%d", 30 + fg_color);
    } else if (fg_color <= 15) {
        sprintf(fg_part, "1;%d", 30 + (fg_color - 8));
    } else {
        sprintf(fg_part, "38;5;%d", fg_color);
    }
    
    /* Generate background part */
    if (bg_color <= 7) {
        sprintf(bg_part, "2;%d", 40 + bg_color);
    } else if (bg_color <= 15) {
        sprintf(bg_part, "%d", 100 + (bg_color - 8));
    } else {
        sprintf(bg_part, "48;5;%d", bg_color);
    }
    
    sprintf(escape_seq, "\033[%s;%sm", fg_part, bg_part);
    return 0;
}

/* Helper function to process escape sequences */
static int process_escape_sequence(const char *src, char *dst, int *bytes_consumed) {
    if (src[0] != '\\') {
        *bytes_consumed = 1;
        *dst = src[0];
        return 1;
    }
    
    *bytes_consumed = 2; /* Default: backslash + one character */
    
    switch (src[1]) {
        case '\\': *dst = '\\'; return 1;
        case '[':  *dst = '[';  return 1;
        case 'n':  *dst = '\n'; return 1;
        case 't':  *dst = '\t'; return 1;
        case 'r':  *dst = '\r'; return 1;
        case 'a':  *dst = '\a'; return 1;
        case 'b':  *dst = '\b'; return 1;
        case 'f':  *dst = '\f'; return 1;
        case 'v':  *dst = '\v'; return 1;
        case '0': case '1': case '2': case '3':
        case '4': case '5': case '6': case '7': {
            /* Octal notation: \123 */
            int octal_val = 0;
            int i;
            *bytes_consumed = 1; /* Start with just the backslash */
            
            for (i = 1; i <= 3 && src[i] >= '0' && src[i] <= '7'; i++) {
                octal_val = octal_val * 8 + (src[i] - '0');
                (*bytes_consumed)++;
            }
            
            *dst = (char)octal_val;
            return 1;
        }
        case 'x': {
            /* Hexadecimal notation: \x41 */
            int hex_val = 0;
            int i;
            *bytes_consumed = 2; /* Backslash + x */
            
            for (i = 2; i <= 3; i++) {
                char c = src[i];
                if (c >= '0' && c <= '9') {
                    hex_val = hex_val * 16 + (c - '0');
                    (*bytes_consumed)++;
                } else if (c >= 'a' && c <= 'f') {
                    hex_val = hex_val * 16 + (c - 'a' + 10);
                    (*bytes_consumed)++;
                } else if (c >= 'A' && c <= 'F') {
                    hex_val = hex_val * 16 + (c - 'A' + 10);
                    (*bytes_consumed)++;
                } else {
                    break;
                }
            }
            
            if (*bytes_consumed > 2) {
                *dst = (char)hex_val;
                return 1;
            } else {
                /* Invalid hex sequence, treat as literal */
                *dst = '\\';
                *bytes_consumed = 1;
                return 1;
            }
        }
        default:
            /* Unknown escape, treat as literal backslash */
            *dst = '\\';
            *bytes_consumed = 1;
            return 1;
    }
}

/* Helper function to get color value from name */
static int get_color_from_name(const char *name) {
    if (strcmp(name, "black") == 0) return 0;
    if (strcmp(name, "red") == 0) return 1;
    if (strcmp(name, "green") == 0) return 2;
    if (strcmp(name, "yellow") == 0) return 3;
    if (strcmp(name, "blue") == 0) return 4;
    if (strcmp(name, "magenta") == 0) return 5;
    if (strcmp(name, "cyan") == 0) return 6;
    if (strcmp(name, "white") == 0) return 7;
    if (strcmp(name, "bright_black") == 0) return 8;
    if (strcmp(name, "bright_red") == 0) return 9;
    if (strcmp(name, "bright_green") == 0) return 10;
    if (strcmp(name, "bright_yellow") == 0) return 11;
    if (strcmp(name, "bright_blue") == 0) return 12;
    if (strcmp(name, "bright_magenta") == 0) return 13;
    if (strcmp(name, "bright_cyan") == 0) return 14;
    if (strcmp(name, "bright_white") == 0) return 15;
    return -1; /* Unknown color name */
}

/* Tag parsing functions */
int ansi_parse_tags_buffer(const char *input, char *output, int output_size) {
    const char *src = input;
    char *dst = output;
    int remaining = output_size - 1; /* Save space for null terminator */
    
    while (*src && remaining > 0) {
        if (*src == '\\') {
            /* Handle escape sequences */
            char escaped_char;
            int bytes_consumed;
            int chars_written = process_escape_sequence(src, &escaped_char, &bytes_consumed);
            
            if (chars_written > 0 && remaining > 0) {
                *dst++ = escaped_char;
                remaining--;
            }
            src += bytes_consumed;
        } else if (strncmp(src, "[[", 2) == 0) {
            /* Found start of tag */
            const char *tag_start = src + 2;
            const char *tag_end = strstr(tag_start, "]]");
            
            if (tag_end) {
                /* Extract tag content */
                int tag_len = tag_end - tag_start;
                char tag[256];
                char escape_seq[32];
                
                if (tag_len < (int)sizeof(tag)) {
                    strncpy(tag, tag_start, tag_len);
                    tag[tag_len] = '\0';
                    
                    /* Parse the tag and generate appropriate escape sequence */
                    if (strcmp(tag, "reset") == 0) {
                        strcpy(escape_seq, "\033[0m");
                    } else if (strcmp(tag, "b") == 0) {
                        strcpy(escape_seq, "\033[1m");
                    } else if (strcmp(tag, "!b") == 0) {
                        strcpy(escape_seq, "\033[22m");
                    } else if (strcmp(tag, "i") == 0) {
                        strcpy(escape_seq, "\033[3m");
                    } else if (strcmp(tag, "!i") == 0) {
                        strcpy(escape_seq, "\033[23m");
                    } else if (strcmp(tag, "u") == 0) {
                        strcpy(escape_seq, "\033[4m");
                    } else if (strcmp(tag, "!u") == 0) {
                        strcpy(escape_seq, "\033[24m");
                    } else if (strcmp(tag, "s") == 0) {
                        strcpy(escape_seq, "\033[9m");
                    } else if (strcmp(tag, "!s") == 0) {
                        strcpy(escape_seq, "\033[29m");
                    } else if (strcmp(tag, "blink") == 0) {
                        strcpy(escape_seq, "\033[5m");
                    } else if (strcmp(tag, "!blink") == 0) {
                        strcpy(escape_seq, "\033[25m");
                    } else if (strcmp(tag, "reverse") == 0) {
                        strcpy(escape_seq, "\033[7m");
                    } else if (strcmp(tag, "!reverse") == 0) {
                        strcpy(escape_seq, "\033[27m");
                    } else if (strcmp(tag, "hidden") == 0) {
                        strcpy(escape_seq, "\033[8m");
                    } else if (strcmp(tag, "!hidden") == 0) {
                        strcpy(escape_seq, "\033[28m");
                    } else if (strncmp(tag, "fg ", 3) == 0) {
                        int color;
                        const char* color_str = tag + 3;
                        /* Try to parse as number first */
                        color = atoi(color_str);
                        /* If atoi returns 0, check if it's actually "0" or a color name */
                        if (color == 0 && strcmp(color_str, "0") != 0) {
                            color = get_color_from_name(color_str);
                        }
                        if (color >= 0 && color <= 255) {
                            if (color <= 7) {
                                sprintf(escape_seq, "\033[2;%dm", 30 + color);
                            } else if (color <= 15) {
                                sprintf(escape_seq, "\033[1;%dm", 30 + (color - 8));
                            } else {
                                sprintf(escape_seq, "\033[38;5;%dm", color);
                            }
                        } else {
                            escape_seq[0] = '\0'; /* Invalid color, output nothing */
                        }
                    } else if (strcmp(tag, "!fg") == 0) {
                        strcpy(escape_seq, "\033[39m");
                    } else if (strncmp(tag, "bg ", 3) == 0) {
                        int color;
                        const char* color_str = tag + 3;
                        /* Try to parse as number first */
                        color = atoi(color_str);
                        /* If atoi returns 0, check if it's actually "0" or a color name */
                        if (color == 0 && strcmp(color_str, "0") != 0) {
                            color = get_color_from_name(color_str);
                        }
                        if (color >= 0 && color <= 255) {
                            if (color <= 7) {
                                sprintf(escape_seq, "\033[2;%dm", 40 + color);
                            } else if (color <= 15) {
                                sprintf(escape_seq, "\033[%dm", 100 + (color - 8));
                            } else {
                                sprintf(escape_seq, "\033[48;5;%dm", color);
                            }
                        } else {
                            escape_seq[0] = '\0'; /* Invalid color, output nothing */
                        }
                    } else if (strcmp(tag, "!bg") == 0) {
                        strcpy(escape_seq, "\033[49m");
                    } else if (strncmp(tag, "color ", 6) == 0) {
                        /* Parse [[color fg,bg]] tag */
                        const char* color_params = tag + 6;
                        char fg_str[32], bg_str[32];
                        int fg_color = -1, bg_color = -1;
                        
                        /* Parse fg,bg parameters */
                        if (sscanf(color_params, "%31[^,],%31s", fg_str, bg_str) == 2) {
                            /* Parse foreground color */
                            fg_color = atoi(fg_str);
                            if (fg_color == 0 && strcmp(fg_str, "0") != 0) {
                                fg_color = get_color_from_name(fg_str);
                            }
                            
                            /* Parse background color */
                            bg_color = atoi(bg_str);
                            if (bg_color == 0 && strcmp(bg_str, "0") != 0) {
                                bg_color = get_color_from_name(bg_str);
                            }
                            
                            /* Generate combined color sequence */
                            if (generate_color_sequence(escape_seq, fg_color, bg_color) != 0) {
                                escape_seq[0] = '\0';
                            }
                        } else {
                            escape_seq[0] = '\0'; /* Invalid format */
                        }
                    } else if (strncmp(tag, "move ", 5) == 0) {
                        int line, column;
                        if (sscanf(tag + 5, "%d,%d", &line, &column) == 2) {
                            sprintf(escape_seq, "\033[%d;%dH", line, column);
                        } else if (sscanf(tag + 5, "%d", &column) == 1) {
                            sprintf(escape_seq, "\033[%dG", column);
                        } else {
                            escape_seq[0] = '\0';
                        }
                    } else if (strcmp(tag, "home") == 0) {
                        strcpy(escape_seq, "\033[H");
                    } else if (strcmp(tag, "clear screen") == 0) {
                        strcpy(escape_seq, "\033[2J");
                    } else if (strcmp(tag, "clear line") == 0) {
                        strcpy(escape_seq, "\033[2K");
                    } else if (strcmp(tag, "clear right") == 0) {
                        strcpy(escape_seq, "\033[0K");
                    } else if (strcmp(tag, "clear left") == 0) {
                        strcpy(escape_seq, "\033[1K");
                    } else if (strcmp(tag, "clear above") == 0) {
                        strcpy(escape_seq, "\033[1J");
                    } else if (strcmp(tag, "clear below") == 0) {
                        strcpy(escape_seq, "\033[0J");
                    } else {
                        /* Unknown tag, ignore */
                        escape_seq[0] = '\0';
                    }
                    
                    /* Copy escape sequence to output */
                    {
                        int seq_len = strlen(escape_seq);
                        if (seq_len <= remaining) {
                            strcpy(dst, escape_seq);
                            dst += seq_len;
                            remaining -= seq_len;
                        }
                    }
                    
                    src = tag_end + 2; /* Skip past "]]" */
                } else {
                    /* Tag too long, treat as literal text */
                    *dst++ = *src++;
                    remaining--;
                }
            } else {
                /* No closing "]]", treat as literal text */
                *dst++ = *src++;
                remaining--;
            }
        } else {
            /* Regular character */
            *dst++ = *src++;
            remaining--;
        }
    }
    
    *dst = '\0';
    return dst - output;
}

int ansi_parse_tags(FILE *input_file, FILE *output_file) {
    char input_buffer[4096];
    char output_buffer[8192];
    size_t bytes_read;
    int total_written = 0;
    
    while ((bytes_read = fread(input_buffer, 1, sizeof(input_buffer) - 1, input_file)) > 0) {
        int output_len;
        input_buffer[bytes_read] = '\0';
        
        output_len = ansi_parse_tags_buffer(input_buffer, output_buffer, sizeof(output_buffer));
        if (output_len > 0) {
            size_t written = fwrite(output_buffer, 1, output_len, output_file);
            total_written += written;
        }
    }
    
    return total_written;
}

/* Stateful tag parsing functions */

void ansi_parse_state_init(ansi_parse_state_t *state) {
    state->partial_len = 0;
    state->in_tag = 0;
    state->in_escape = 0;
    state->escape_len = 0;
    state->partial_tag[0] = '\0';
    state->escape_buffer[0] = '\0';
}

int ansi_parse_tags_stateful(ansi_parse_state_t *state, const char *input, int input_len, 
                              char *output, int output_size, int *bytes_consumed) {
    int input_pos = 0;
    int output_pos = 0;
    int remaining_output = output_size - 1; /* Save space for null terminator */
    
    *bytes_consumed = 0;
    
    while (input_pos < input_len && remaining_output > 0) {
        char ch = input[input_pos];
        
        if (!state->in_tag) {
            /* Not currently in a tag */
            if (ch == '[' && input_pos + 1 < input_len && input[input_pos + 1] == '[') {
                /* Start of tag found */
                state->in_tag = 1;
                state->partial_len = 2;
                state->partial_tag[0] = '[';
                state->partial_tag[1] = '[';
                state->partial_tag[2] = '\0';
                input_pos += 2;
                *bytes_consumed += 2;
            } else if (ch == '[' && input_pos + 1 >= input_len) {
                /* Potential start of tag at end of input, need more data */
                break;
            } else {
                /* Regular character, copy to output */
                output[output_pos++] = ch;
                remaining_output--;
                input_pos++;
                (*bytes_consumed)++;
            }
        } else {
            /* Currently inside a tag */
            if (state->partial_len < (int)sizeof(state->partial_tag) - 1) {
                state->partial_tag[state->partial_len] = ch;
                state->partial_tag[state->partial_len + 1] = '\0';
                state->partial_len++;
            }
            
            input_pos++;
            (*bytes_consumed)++;
            
            /* Check if tag is complete */
            if (ch == ']' && state->partial_len >= 4 && 
                state->partial_tag[state->partial_len - 2] == ']') {
                /* Tag is complete, process it */
                char tag_content[256];
                char escape_seq[32];
                int tag_content_len = state->partial_len - 4; /* Remove [[ and ]] */
                
                if (tag_content_len > 0 && tag_content_len < (int)sizeof(tag_content)) {
                    strncpy(tag_content, state->partial_tag + 2, tag_content_len);
                    tag_content[tag_content_len] = '\0';
                    
                    /* Process the tag (reuse logic from ansi_parse_tags_buffer) */
                    if (strcmp(tag_content, "reset") == 0) {
                        strcpy(escape_seq, "\033[0m");
                    } else if (strcmp(tag_content, "b") == 0) {
                        strcpy(escape_seq, "\033[1m");
                    } else if (strcmp(tag_content, "!b") == 0) {
                        strcpy(escape_seq, "\033[22m");
                    } else if (strcmp(tag_content, "i") == 0) {
                        strcpy(escape_seq, "\033[3m");
                    } else if (strcmp(tag_content, "!i") == 0) {
                        strcpy(escape_seq, "\033[23m");
                    } else if (strcmp(tag_content, "u") == 0) {
                        strcpy(escape_seq, "\033[4m");
                    } else if (strcmp(tag_content, "!u") == 0) {
                        strcpy(escape_seq, "\033[24m");
                    } else if (strcmp(tag_content, "s") == 0) {
                        strcpy(escape_seq, "\033[9m");
                    } else if (strcmp(tag_content, "!s") == 0) {
                        strcpy(escape_seq, "\033[29m");
                    } else if (strcmp(tag_content, "blink") == 0) {
                        strcpy(escape_seq, "\033[5m");
                    } else if (strcmp(tag_content, "!blink") == 0) {
                        strcpy(escape_seq, "\033[25m");
                    } else if (strcmp(tag_content, "reverse") == 0) {
                        strcpy(escape_seq, "\033[7m");
                    } else if (strcmp(tag_content, "!reverse") == 0) {
                        strcpy(escape_seq, "\033[27m");
                    } else if (strcmp(tag_content, "hidden") == 0) {
                        strcpy(escape_seq, "\033[8m");
                    } else if (strcmp(tag_content, "!hidden") == 0) {
                        strcpy(escape_seq, "\033[28m");
                    } else if (strncmp(tag_content, "fg ", 3) == 0) {
                        int color;
                        const char* color_str = tag_content + 3;
                        color = atoi(color_str);
                        if (color == 0 && strcmp(color_str, "0") != 0) {
                            color = get_color_from_name(color_str);
                        }
                        if (color >= 0 && color <= 255) {
                            if (color <= 7) {
                                sprintf(escape_seq, "\033[2;%dm", 30 + color);
                            } else if (color <= 15) {
                                sprintf(escape_seq, "\033[1;%dm", 30 + (color - 8));
                            } else {
                                sprintf(escape_seq, "\033[38;5;%dm", color);
                            }
                        } else {
                            escape_seq[0] = '\0';
                        }
                    } else if (strcmp(tag_content, "!fg") == 0) {
                        strcpy(escape_seq, "\033[39m");
                    } else if (strncmp(tag_content, "bg ", 3) == 0) {
                        int color;
                        const char* color_str = tag_content + 3;
                        color = atoi(color_str);
                        if (color == 0 && strcmp(color_str, "0") != 0) {
                            color = get_color_from_name(color_str);
                        }
                        if (color >= 0 && color <= 255) {
                            if (color <= 7) {
                                sprintf(escape_seq, "\033[2;%dm", 40 + color);
                            } else if (color <= 15) {
                                sprintf(escape_seq, "\033[%dm", 100 + (color - 8));
                            } else {
                                sprintf(escape_seq, "\033[48;5;%dm", color);
                            }
                        } else {
                            escape_seq[0] = '\0';
                        }
                    } else if (strcmp(tag_content, "!bg") == 0) {
                        strcpy(escape_seq, "\033[49m");
                    } else if (strncmp(tag_content, "color ", 6) == 0) {
                        /* Parse [[color fg,bg]] tag */
                        const char* color_params = tag_content + 6;
                        char fg_str[32], bg_str[32];
                        int fg_color = -1, bg_color = -1;
                        
                        /* Parse fg,bg parameters */
                        if (sscanf(color_params, "%31[^,],%31s", fg_str, bg_str) == 2) {
                            /* Parse foreground color */
                            fg_color = atoi(fg_str);
                            if (fg_color == 0 && strcmp(fg_str, "0") != 0) {
                                fg_color = get_color_from_name(fg_str);
                            }
                            
                            /* Parse background color */
                            bg_color = atoi(bg_str);
                            if (bg_color == 0 && strcmp(bg_str, "0") != 0) {
                                bg_color = get_color_from_name(bg_str);
                            }
                            
                            /* Generate combined color sequence */
                            if (generate_color_sequence(escape_seq, fg_color, bg_color) != 0) {
                                escape_seq[0] = '\0';
                            }
                        } else {
                            escape_seq[0] = '\0'; /* Invalid format */
                        }
                    } else if (strncmp(tag_content, "move ", 5) == 0) {
                        int line, column;
                        if (sscanf(tag_content + 5, "%d,%d", &line, &column) == 2) {
                            sprintf(escape_seq, "\033[%d;%dH", line, column);
                        } else if (sscanf(tag_content + 5, "%d", &column) == 1) {
                            sprintf(escape_seq, "\033[%dG", column);
                        } else {
                            escape_seq[0] = '\0';
                        }
                    } else if (strcmp(tag_content, "home") == 0) {
                        strcpy(escape_seq, "\033[H");
                    } else if (strcmp(tag_content, "clear screen") == 0) {
                        strcpy(escape_seq, "\033[2J");
                    } else if (strcmp(tag_content, "clear line") == 0) {
                        strcpy(escape_seq, "\033[2K");
                    } else if (strcmp(tag_content, "clear right") == 0) {
                        strcpy(escape_seq, "\033[0K");
                    } else if (strcmp(tag_content, "clear left") == 0) {
                        strcpy(escape_seq, "\033[1K");
                    } else if (strcmp(tag_content, "clear above") == 0) {
                        strcpy(escape_seq, "\033[1J");
                    } else if (strcmp(tag_content, "clear below") == 0) {
                        strcpy(escape_seq, "\033[0J");
                    } else {
                        escape_seq[0] = '\0'; /* Unknown tag */
                    }
                    
                    /* Copy escape sequence to output */
                    {
                        int seq_len = strlen(escape_seq);
                        if (seq_len <= remaining_output) {
                            strcpy(output + output_pos, escape_seq);
                            output_pos += seq_len;
                            remaining_output -= seq_len;
                        }
                    }
                }
                
                /* Reset tag state */
                state->in_tag = 0;
                state->partial_len = 0;
            } else if (state->partial_len >= (int)sizeof(state->partial_tag) - 1) {
                /* Tag too long, treat as literal text */
                if (state->partial_len <= remaining_output) {
                    strcpy(output + output_pos, state->partial_tag);
                    output_pos += state->partial_len;
                    remaining_output -= state->partial_len;
                }
                state->in_tag = 0;
                state->partial_len = 0;
            }
        }
    }
    
    output[output_pos] = '\0';
    return output_pos;
}
