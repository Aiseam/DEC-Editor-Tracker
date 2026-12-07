#define _USE_MATH_DEFINES
#include <SDL2/SDL.h>
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <mutex>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ============================================================================
// 1. AMIGA TOPAZ / MED 1.12 PIXEL FONT (8x8)
// ============================================================================
static const uint8_t TOPAZ8_FONT[96][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // 32 ' '
    {0x18,0x18,0x18,0x18,0x18,0x00,0x18,0x00}, // 33 '!'
    {0x6C,0x6C,0x24,0x00,0x00,0x00,0x00,0x00}, // 34 '"'
    {0x24,0x7E,0x24,0x24,0x7E,0x24,0x00,0x00}, // 35 '#'
    {0x18,0x3E,0x60,0x3C,0x06,0x7C,0x18,0x00}, // 36 '$'
    {0x62,0x64,0x08,0x10,0x26,0x46,0x00,0x00}, // 37 '%'
    {0x38,0x44,0x38,0x54,0x48,0x34,0x00,0x00}, // 38 '&'
    {0x18,0x18,0x30,0x00,0x00,0x00,0x00,0x00}, // 39 apostrophe
    {0x0C,0x18,0x30,0x30,0x30,0x18,0x0C,0x00}, // 40 '('
    {0x30,0x18,0x0C,0x0C,0x0C,0x18,0x30,0x00}, // 41 ')'
    {0x00,0x24,0x18,0x7E,0x18,0x24,0x00,0x00}, // 42 '*'
    {0x00,0x18,0x18,0x7E,0x18,0x18,0x00,0x00}, // 43 '+'
    {0x00,0x00,0x00,0x00,0x18,0x18,0x30,0x00}, // 44 ','
    {0x00,0x00,0x00,0x7E,0x00,0x00,0x00,0x00}, // 45 '-'
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00}, // 46 '.'
    {0x02,0x04,0x08,0x10,0x20,0x40,0x00,0x00}, // 47 '/'
    {0x3C,0x66,0x76,0x6E,0x66,0x3C,0x00,0x00}, // 48 '0'
    {0x38,0x18,0x18,0x18,0x18,0x7E,0x00,0x00}, // 49 '1'
    {0x3C,0x66,0x0C,0x18,0x30,0x7E,0x00,0x00}, // 50 '2'
    {0x7C,0x06,0x3C,0x06,0x06,0x7C,0x00,0x00}, // 51 '3'
    {0x0C,0x1C,0x3C,0x6C,0x7E,0x0C,0x00,0x00}, // 52 '4'
    {0x7E,0x60,0x7C,0x06,0x66,0x3C,0x00,0x00}, // 53 '5'
    {0x3C,0x60,0x7C,0x66,0x66,0x3C,0x00,0x00}, // 54 '6'
    {0x7E,0x06,0x0C,0x18,0x18,0x18,0x00,0x00}, // 55 '7'
    {0x3C,0x66,0x3C,0x66,0x66,0x3C,0x00,0x00}, // 56 '8'
    {0x3C,0x66,0x3E,0x06,0x0C,0x38,0x00,0x00}, // 57 '9'
    {0x00,0x18,0x18,0x00,0x18,0x18,0x00,0x00}, // 58 ':'
    {0x00,0x18,0x18,0x00,0x18,0x18,0x30,0x00}, // 59 ';'
    {0x06,0x0C,0x18,0x30,0x18,0x0C,0x06,0x00}, // 60 '<'
    {0x00,0x00,0x7E,0x00,0x7E,0x00,0x00,0x00}, // 61 '='
    {0x30,0x18,0x0C,0x06,0x0C,0x18,0x30,0x00}, // 62 '>'
    {0x3C,0x66,0x0C,0x18,0x00,0x18,0x00,0x00}, // 63 '?'
    {0x3C,0x66,0x6E,0x6A,0x6E,0x60,0x3C,0x00}, // 64 '@'
    {0x3C,0x66,0x66,0x7E,0x66,0x66,0x00,0x00}, // 65 'A'
    {0x7C,0x66,0x7C,0x66,0x66,0x7C,0x00,0x00}, // 66 'B'
    {0x3C,0x66,0x60,0x60,0x66,0x3C,0x00,0x00}, // 67 'C'
    {0x78,0x6C,0x66,0x66,0x6C,0x78,0x00,0x00}, // 68 'D'
    {0x7E,0x60,0x7C,0x60,0x60,0x7E,0x00,0x00}, // 69 'E'
    {0x7E,0x60,0x7C,0x60,0x60,0x60,0x00,0x00}, // 70 'F'
    {0x3C,0x66,0x60,0x6E,0x66,0x3E,0x00,0x00}, // 71 'G'
    {0x66,0x66,0x7E,0x66,0x66,0x66,0x00,0x00}, // 72 'H'
    {0x7E,0x18,0x18,0x18,0x18,0x7E,0x00,0x00}, // 73 'I'
    {0x1E,0x0C,0x0C,0x0C,0x6C,0x38,0x00,0x00}, // 74 'J'
    {0x66,0x6C,0x78,0x6C,0x66,0x66,0x00,0x00}, // 75 'K'
    {0x60,0x60,0x60,0x60,0x60,0x7E,0x00,0x00}, // 76 'L'
    {0x63,0x77,0x7F,0x6B,0x63,0x63,0x00,0x00}, // 77 'M'
    {0x66,0x76,0x7E,0x6E,0x66,0x66,0x00,0x00}, // 78 'N'
    {0x3C,0x66,0x66,0x66,0x66,0x3C,0x00,0x00}, // 79 'O'
    {0x7C,0x66,0x66,0x7C,0x60,0x60,0x00,0x00}, // 80 'P'
    {0x3C,0x66,0x66,0x66,0x6C,0x36,0x00,0x00}, // 81 'Q'
    {0x7C,0x66,0x66,0x7C,0x6C,0x66,0x00,0x00}, // 82 'R'
    {0x3C,0x60,0x3C,0x06,0x66,0x3C,0x00,0x00}, // 83 'S'
    {0x7E,0x18,0x18,0x18,0x18,0x18,0x00,0x00}, // 84 'T'
    {0x66,0x66,0x66,0x66,0x66,0x3C,0x00,0x00}, // 85 'U'
    {0x66,0x66,0x66,0x66,0x3C,0x18,0x00,0x00}, // 86 'V'
    {0x63,0x63,0x6B,0x7F,0x77,0x63,0x00,0x00}, // 87 'W'
    {0x66,0x3C,0x18,0x3C,0x66,0x66,0x00,0x00}, // 88 'X'
    {0x66,0x66,0x3C,0x18,0x18,0x18,0x00,0x00}, // 89 'Y'
    {0x7E,0x0C,0x18,0x30,0x60,0x7E,0x00,0x00}, // 90 'Z'
    {0x3C,0x30,0x30,0x30,0x30,0x3C,0x00,0x00}, // 91 '['
    {0x40,0x20,0x10,0x08,0x04,0x02,0x00,0x00}, // 92 '\'
    {0x3C,0x0C,0x0C,0x0C,0x0C,0x3C,0x00,0x00}, // 93 ']'
    {0x18,0x3C,0x66,0x00,0x00,0x00,0x00,0x00}, // 94 '^'
    {0x00,0x00,0x00,0x00,0x00,0x00,0x7E,0x00}, // 95 '_'
    {0x30,0x18,0x0C,0x00,0x00,0x00,0x00,0x00}, // 96 '`'
    {0x00,0x00,0x3C,0x06,0x3E,0x66,0x3E,0x00}, // 97 'a'
    {0x60,0x60,0x7C,0x66,0x66,0x66,0x7C,0x00}, // 98 'b'
    {0x00,0x00,0x3C,0x60,0x60,0x60,0x3C,0x00}, // 99 'c'
    {0x06,0x06,0x3E,0x66,0x66,0x66,0x3E,0x00}, // 100 'd'
    {0x00,0x00,0x3C,0x66,0x7E,0x60,0x3C,0x00}, // 101 'e'
    {0x1C,0x30,0x7C,0x30,0x30,0x30,0x30,0x00}, // 102 'f'
    {0x00,0x00,0x3E,0x66,0x66,0x3E,0x06,0x3C}, // 103 'g'
    {0x60,0x60,0x7C,0x66,0x66,0x66,0x66,0x00}, // 104 'h'
    {0x18,0x00,0x38,0x18,0x18,0x18,0x3C,0x00}, // 105 'i'
    {0x0C,0x00,0x1C,0x0C,0x0C,0x0C,0x6C,0x38}, // 106 'j'
    {0x60,0x60,0x66,0x6C,0x78,0x6C,0x66,0x00}, // 107 'k'
    {0x38,0x18,0x18,0x18,0x18,0x18,0x3C,0x00}, // 108 'l'
    {0x00,0x00,0x66,0x7F,0x7F,0x6B,0x63,0x00}, // 109 'm'
    {0x00,0x00,0x7C,0x66,0x66,0x66,0x66,0x00}, // 110 'n'
    {0x00,0x00,0x3C,0x66,0x66,0x66,0x3C,0x00}, // 111 'o'
    {0x00,0x00,0x7C,0x66,0x66,0x7C,0x60,0x60}, // 112 'p'
    {0x00,0x00,0x3E,0x66,0x66,0x3E,0x06,0x06}, // 113 'q'
    {0x00,0x00,0x6E,0x70,0x60,0x60,0x60,0x00}, // 114 'r'
    {0x00,0x00,0x3E,0x60,0x3C,0x06,0x7C,0x00}, // 115 's'
    {0x30,0x30,0x7C,0x30,0x30,0x34,0x18,0x00}, // 116 't'
    {0x00,0x00,0x66,0x66,0x66,0x66,0x3E,0x00}, // 117 'u'
    {0x00,0x00,0x66,0x66,0x66,0x3C,0x18,0x00}, // 118 'v'
    {0x00,0x00,0x63,0x6B,0x7F,0x3E,0x36,0x00}, // 119 'w'
    {0x00,0x00,0x66,0x3C,0x18,0x3C,0x66,0x00}, // 120 'x'
    {0x00,0x00,0x66,0x66,0x66,0x3E,0x06,0x3C}, // 121 'y'
    {0x00,0x00,0x7E,0x0C,0x18,0x30,0x7E,0x00}, // 122 'z'
    {0x0E,0x18,0x18,0x70,0x18,0x18,0x0E,0x00}, // 123 '{'
    {0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, // 124 '|'
    {0x70,0x18,0x18,0x0E,0x18,0x18,0x70,0x00}, // 125 '}'
    {0x32,0x4C,0x00,0x00,0x00,0x00,0x00,0x00}, // 126 '~'
    {0x3C,0x42,0x99,0xA1,0xA1,0x99,0x42,0x3C}  // 127 (c)
};

static const uint8_t TOPAZ8_20_FONT[96][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // 32 ' '
    {0x18,0x18,0x18,0x18,0x18,0x00,0x18,0x00}, // 33 '!'
    {0x6C,0x6C,0x24,0x00,0x00,0x00,0x00,0x00}, // 34 '"'
    {0x24,0x7E,0x24,0x24,0x7E,0x24,0x00,0x00}, // 35 '#'
    {0x18,0x3E,0x60,0x3C,0x06,0x7C,0x18,0x00}, // 36 '$'
    {0x62,0x64,0x08,0x10,0x26,0x46,0x00,0x00}, // 37 '%'
    {0x38,0x44,0x38,0x54,0x48,0x34,0x00,0x00}, // 38 '&'
    {0x18,0x18,0x30,0x00,0x00,0x00,0x00,0x00}, // 39 apostrophe
    {0x0C,0x18,0x30,0x30,0x30,0x18,0x0C,0x00}, // 40 '('
    {0x30,0x18,0x0C,0x0C,0x0C,0x18,0x30,0x00}, // 41 ')'
    {0x00,0x24,0x18,0x7E,0x18,0x24,0x00,0x00}, // 42 '*'
    {0x00,0x18,0x18,0x7E,0x18,0x18,0x00,0x00}, // 43 '+'
    {0x00,0x00,0x00,0x00,0x18,0x18,0x30,0x00}, // 44 ','
    {0x00,0x00,0x00,0x7E,0x00,0x00,0x00,0x00}, // 45 '-'
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00}, // 46 '.'
    {0x02,0x04,0x08,0x10,0x20,0x40,0x00,0x00}, // 47 '/'
    {0x3C,0x66,0x6E,0x76,0x66,0x3C,0x00,0x00}, // 48 '0'
    {0x18,0x38,0x18,0x18,0x18,0x18,0x00,0x00}, // 49 '1'
    {0x3C,0x66,0x0C,0x18,0x30,0x7E,0x00,0x00}, // 50 '2'
    {0x3C,0x66,0x1C,0x06,0x66,0x3C,0x00,0x00}, // 51 '3'
    {0x0C,0x1C,0x3C,0x6C,0x7E,0x0C,0x00,0x00}, // 52 '4'
    {0x7E,0x60,0x7C,0x06,0x66,0x3C,0x00,0x00}, // 53 '5'
    {0x3C,0x60,0x7C,0x66,0x66,0x3C,0x00,0x00}, // 54 '6'
    {0x7E,0x66,0x0C,0x18,0x18,0x18,0x00,0x00}, // 55 '7'
    {0x3C,0x66,0x3C,0x66,0x66,0x3C,0x00,0x00}, // 56 '8'
    {0x3C,0x66,0x3E,0x06,0x06,0x3C,0x00,0x00}, // 57 '9'
    {0x00,0x18,0x18,0x00,0x18,0x18,0x00,0x00}, // 58 ':'
    {0x00,0x18,0x18,0x00,0x18,0x18,0x30,0x00}, // 59 ';'
    {0x06,0x0C,0x18,0x30,0x18,0x0C,0x06,0x00}, // 60 '<'
    {0x00,0x00,0x7E,0x00,0x7E,0x00,0x00,0x00}, // 61 '='
    {0x30,0x18,0x0C,0x06,0x0C,0x18,0x30,0x00}, // 62 '>'
    {0x3C,0x66,0x0C,0x18,0x00,0x18,0x00,0x00}, // 63 '?'
    {0x3C,0x66,0x6E,0x6A,0x6E,0x60,0x3C,0x00}, // 64 '@'
    {0x3C,0x66,0x66,0x7E,0x66,0x66,0x00,0x00}, // 65 'A'
    {0x7C,0x66,0x7C,0x66,0x66,0x7C,0x00,0x00}, // 66 'B'
    {0x3C,0x66,0x60,0x60,0x66,0x3C,0x00,0x00}, // 67 'C'
    {0x78,0x6C,0x66,0x66,0x6C,0x78,0x00,0x00}, // 68 'D'
    {0x7E,0x60,0x78,0x60,0x60,0x7E,0x00,0x00}, // 69 'E'
    {0x7E,0x60,0x78,0x60,0x60,0x60,0x00,0x00}, // 70 'F'
    {0x3C,0x66,0x60,0x6E,0x66,0x3E,0x00,0x00}, // 71 'G'
    {0x66,0x66,0x7E,0x66,0x66,0x66,0x00,0x00}, // 72 'H'
    {0x18,0x18,0x18,0x18,0x18,0x18,0x00,0x00}, // 73 'I'
    {0x06,0x06,0x06,0x06,0x66,0x3C,0x00,0x00}, // 74 'J'
    {0x66,0x6C,0x78,0x6C,0x66,0x66,0x00,0x00}, // 75 'K'
    {0x60,0x60,0x60,0x60,0x60,0x7E,0x00,0x00}, // 76 'L'
    {0x63,0x77,0x7F,0x6B,0x63,0x63,0x00,0x00}, // 77 'M'
    {0x66,0x76,0x7E,0x6E,0x66,0x66,0x00,0x00}, // 78 'N'
    {0x3C,0x66,0x66,0x66,0x66,0x3C,0x00,0x00}, // 79 'O'
    {0x7C,0x66,0x66,0x7C,0x60,0x60,0x00,0x00}, // 80 'P'
    {0x3C,0x66,0x66,0x66,0x6C,0x36,0x00,0x00}, // 81 'Q'
    {0x7C,0x66,0x66,0x7C,0x6C,0x66,0x00,0x00}, // 82 'R'
    {0x3C,0x60,0x3C,0x06,0x66,0x3C,0x00,0x00}, // 83 'S'
    {0x7E,0x18,0x18,0x18,0x18,0x18,0x00,0x00}, // 84 'T'
    {0x66,0x66,0x66,0x66,0x66,0x3C,0x00,0x00}, // 85 'U'
    {0x66,0x66,0x66,0x66,0x3C,0x18,0x00,0x00}, // 86 'V'
    {0x63,0x63,0x6B,0x7F,0x77,0x63,0x00,0x00}, // 87 'W'
    {0x66,0x3C,0x18,0x3C,0x66,0x66,0x00,0x00}, // 88 'X'
    {0x66,0x66,0x3C,0x18,0x18,0x18,0x00,0x00}, // 89 'Y'
    {0x7E,0x0C,0x18,0x30,0x60,0x7E,0x00,0x00}, // 90 'Z'
    {0x3C,0x30,0x30,0x30,0x30,0x3C,0x00,0x00}, // 91 '['
    {0x40,0x20,0x10,0x08,0x04,0x02,0x00,0x00}, // 92 '\'
    {0x3C,0x0C,0x0C,0x0C,0x0C,0x3C,0x00,0x00}, // 93 ']'
    {0x18,0x3C,0x66,0x00,0x00,0x00,0x00,0x00}, // 94 '^'
    {0x00,0x00,0x00,0x00,0x00,0x00,0x7E,0x00}, // 95 '_'
    {0x30,0x18,0x0C,0x00,0x00,0x00,0x00,0x00}, // 96 '`'
    {0x00,0x00,0x3C,0x06,0x3E,0x66,0x3E,0x00}, // 97 'a'
    {0x60,0x60,0x7C,0x66,0x66,0x66,0x7C,0x00}, // 98 'b'
    {0x00,0x00,0x3C,0x60,0x60,0x60,0x3C,0x00}, // 99 'c'
    {0x06,0x06,0x3E,0x66,0x66,0x66,0x3E,0x00}, // 100 'd'
    {0x00,0x00,0x3C,0x66,0x7E,0x60,0x3C,0x00}, // 101 'e'
    {0x1C,0x30,0x7C,0x30,0x30,0x30,0x30,0x00}, // 102 'f'
    {0x00,0x00,0x3E,0x66,0x66,0x3E,0x06,0x3C}, // 103 'g'
    {0x60,0x60,0x7C,0x66,0x66,0x66,0x66,0x00}, // 104 'h'
    {0x18,0x00,0x18,0x18,0x18,0x18,0x18,0x00}, // 105 'i'
    {0x0C,0x00,0x0C,0x0C,0x0C,0x0C,0x6C,0x38}, // 106 'j'
    {0x60,0x60,0x66,0x6C,0x78,0x6C,0x66,0x00}, // 107 'k'
    {0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, // 108 'l'
    {0x00,0x00,0x66,0x7F,0x7F,0x6B,0x63,0x00}, // 109 'm'
    {0x00,0x00,0x7C,0x66,0x66,0x66,0x66,0x00}, // 110 'n'
    {0x00,0x00,0x3C,0x66,0x66,0x66,0x3C,0x00}, // 111 'o'
    {0x00,0x00,0x7C,0x66,0x66,0x7C,0x60,0x60}, // 112 'p'
    {0x00,0x00,0x3E,0x66,0x66,0x3E,0x06,0x06}, // 113 'q'
    {0x00,0x00,0x6E,0x70,0x60,0x60,0x60,0x00}, // 114 'r'
    {0x00,0x00,0x3E,0x60,0x3C,0x06,0x7C,0x00}, // 115 's'
    {0x30,0x30,0x7C,0x30,0x30,0x34,0x18,0x00}, // 116 't'
    {0x00,0x00,0x66,0x66,0x66,0x66,0x3E,0x00}, // 117 'u'
    {0x00,0x00,0x66,0x66,0x66,0x3C,0x18,0x00}, // 118 'v'
    {0x00,0x00,0x63,0x6B,0x7F,0x3E,0x36,0x00}, // 119 'w'
    {0x00,0x00,0x66,0x3C,0x18,0x3C,0x66,0x00}, // 120 'x'
    {0x00,0x00,0x66,0x66,0x66,0x3E,0x06,0x3C}, // 121 'y'
    {0x00,0x00,0x7E,0x0C,0x18,0x30,0x7E,0x00}, // 122 'z'
    {0x0E,0x18,0x18,0x70,0x18,0x18,0x0E,0x00}, // 123 '{'
    {0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, // 124 '|'
    {0x70,0x18,0x18,0x0E,0x18,0x18,0x70,0x00}, // 125 '}'
    {0x32,0x4C,0x00,0x00,0x00,0x00,0x00,0x00}, // 126 '~'
    {0x3C,0x42,0x99,0xA1,0xA1,0x99,0x42,0x3C}  // 127 (c)
};

// ============================================================================
// 2. TRACKER CORE (DATA STRUCTURES, PATTERNS, POS/LEN & BLOCK LINES)
// ============================================================================
constexpr int MAX_CHANNELS = 4;
constexpr int MAX_SAMPLES = 31;
constexpr int MAX_SONG_POS = 101;
constexpr int MIN_BLOCK_LINES = 1;
constexpr int MAX_BLOCK_LINES = 256;
constexpr int DEFAULT_BLOCK_LINES = 64;

struct Cell {
    uint8_t note = 0;       // 0 = ---, 1..96 (C-1 to B-8)
    uint8_t sample = 0;     // 0 = none, 1..31
    uint8_t volume = 64;    // First 2 digits of 0000 field: Volume 00 to 64
    bool has_volume = false;
    uint8_t fx_cmd = 0;     // Last 2 digits of 0000 field: high nibble FX (0..F)
    uint8_t fx_param = 0;   // Last 2 digits of 0000 field: low nibble FX (0..F) -> 00..FF
};

struct Block {
    std::string name;
    int num_lines = DEFAULT_BLOCK_LINES; // Pattern row length (01 to 256, default 64)
    std::vector<std::array<Cell, MAX_CHANNELS>> lines;

    Block(int len = DEFAULT_BLOCK_LINES) : num_lines(len), lines(len) {}
    void resize(int new_len) {
        new_len = std::clamp(new_len, MIN_BLOCK_LINES, MAX_BLOCK_LINES);
        num_lines = new_len;
        lines.resize(new_len);
    }
};

struct Sample {
    std::string name;
    std::vector<int16_t> data;
    uint32_t sample_rate = 44100;
    uint32_t loop_start = 0;
    uint32_t loop_length = 0;
    uint8_t default_vol = 64; // 00 to 64
    int8_t tune = 0;          // -24 to +24
    uint8_t base_oct = 2;     // 0 to 8
    int8_t pan = 0;           // -64 (Left) to +64 (Right), 0 = Center (Mono)
};

struct RGBColor {
    uint8_t r, g, b;
};

struct ThemePalette {
    RGBColor colors[4] = {
        {149, 149, 149},
        {0, 0, 0},
        {255, 255, 255},
        {51, 85, 170}
    };
};

enum class PlayMode {
    STOPPED,
    PLAY_SONG,
    PLAY_BLOCK
};

struct ClipboardBlock {
    bool has_data = false;
    int channel = 0;
    std::vector<Cell> cells;
};

struct TrackerState {
    std::string song_title = "DEC-editor 1989";
    std::vector<Block> blocks;
    std::array<Sample, MAX_SAMPLES + 1> samples;

    int song_pos = 0;
    int song_len = 1;
    std::array<uint8_t, MAX_SONG_POS> order_list{};

    PlayMode play_mode = PlayMode::STOPPED;
    int current_block = 0;
    int current_line = 0;
    int bpm = 125;
    int speed_ss = 6;
    bool hw_filter = false;

    bool edit_mode = true;
    int edit_step = 1;
    int base_octave = 1;
    int current_sample = 1;
    int cursor_channel = 0;
    int cursor_col = 0;
    std::array<bool, MAX_CHANNELS> channel_muted = {false, false, false, false};

    bool sel_active = false;
    int sel_channel = 0;
    int sel_start_line = 0;
    int sel_end_line = 0;
    ClipboardBlock clipboard;

    bool top_menu_visible = false;
    int active_menu_dropdown = -1;
    bool show_sample_editor = false;
    bool show_prefs_modal = false;
    bool show_help_modal = false;
    bool spectrum_enabled = false;
    bool topaz_13_serif = true;
    ThemePalette palette;

    void save_prefs() const {
        std::ofstream out("dec_editor.cfg");
        if (!out) return;
        out << (spectrum_enabled ? 1 : 0) << " " << (topaz_13_serif ? 1 : 0) << "\n";
        for (int i = 0; i < 4; ++i) {
            out << (int)palette.colors[i].r << " "
                << (int)palette.colors[i].g << " "
                << (int)palette.colors[i].b << "\n";
        }
    }

    void load_prefs() {
        std::ifstream in("dec_editor.cfg");
        if (!in) return;
        int spec = 0, topaz = 1;
        if (in >> spec >> topaz) {
            spectrum_enabled = (spec != 0);
            topaz_13_serif = (topaz != 0);
        }
        for (int i = 0; i < 4; ++i) {
            int r, g, b;
            if (in >> r >> g >> b) {
                palette.colors[i] = {(uint8_t)std::clamp(r, 0, 255),
                                     (uint8_t)std::clamp(g, 0, 255),
                                     (uint8_t)std::clamp(b, 0, 255)};
            }
        }
    }

    TrackerState() { init_default(); load_prefs(); }

    void init_default() {
        blocks.clear();
        blocks.emplace_back(DEFAULT_BLOCK_LINES);
        blocks[0].name = "BLOCK 00";
        order_list.fill(0);
        song_pos = 0;
        song_len = 1;
        current_block = 0;
        current_line = 0;
        bpm = 125;
        speed_ss = 6;
        edit_mode = true;
        edit_step = 1;
        base_octave = 1;
        current_sample = 1;
        cursor_channel = 0;
        cursor_col = 0;
        channel_muted = {false, false, false, false};
        sel_active = false;

        samples[1].name = "SYNTH_LEAD.WAV";
        samples[1].sample_rate = 44100;
        samples[1].default_vol = 64;
        samples[1].tune = 0;
        samples[1].base_oct = 2;
        samples[1].pan = 0;
        samples[1].data.resize(4096);
        for (size_t i = 0; i < samples[1].data.size(); ++i) {
            double env = 1.0 - (double)i / 4096.0;
            double val = ((i % 128) < 64 ? 1.0 : -1.0) * env * 24000.0;
            samples[1].data[i] = static_cast<int16_t>(val);
        }
        samples[1].loop_start = 0;
        samples[1].loop_length = 0;
    }

    void new_block() {
        if (blocks.size() < 100) {
            Block b(DEFAULT_BLOCK_LINES);
            char buf[32];
            std::snprintf(buf, sizeof(buf), "BLOCK %02d", (int)blocks.size());
            b.name = buf;
            blocks.push_back(std::move(b));
            current_block = (int)blocks.size() - 1;
            current_line = 0;
            sel_active = false;
        }
    }

    void prev_block() {
        if (current_block > 0) {
            current_block--;
            current_line = std::min(current_line, blocks[current_block].num_lines - 1);
            sel_active = false;
        }
    }

    void next_block() {
        if (current_block + 1 < (int)blocks.size()) {
            current_block++;
            current_line = std::min(current_line, blocks[current_block].num_lines - 1);
            sel_active = false;
        }
    }

    void first_block() {
        current_block = 0;
        current_line = 0;
        sel_active = false;
    }

    void last_block() {
        if (!blocks.empty()) {
            current_block = (int)blocks.size() - 1;
            current_line = 0;
            sel_active = false;
        }
    }

    void set_pos(int p) {
        song_pos = std::clamp(p, 0, 99);
        if (song_pos >= song_len) {
            song_len = std::clamp(song_pos + 1, 1, 100);
        }
        current_block = order_list[song_pos];
        if (current_block >= (int)blocks.size()) current_block = 0;
        current_line = 0;
    }

    void set_len(int l) {
        song_len = std::clamp(l, 1, 100);
        if (song_pos >= song_len) {
            song_pos = song_len - 1;
        }
    }

    void add_block_lines(int delta) {
        Block& b = blocks[current_block];
        b.resize(b.num_lines + delta);
        if (current_line >= b.num_lines) current_line = b.num_lines - 1;
    }

    void move_cursor_up() {
        sel_active = false;
        int max_l = blocks[current_block].num_lines;
        current_line = (current_line - 1 + max_l) % max_l;
    }

    void move_cursor_down() {
        sel_active = false;
        int max_l = blocks[current_block].num_lines;
        current_line = (current_line + 1) % max_l;
    }

    void move_cursor_left() {
        sel_active = false;
        if (cursor_col > 0) {
            cursor_col--;
        } else {
            cursor_channel = (cursor_channel - 1 + MAX_CHANNELS) % MAX_CHANNELS;
            cursor_col = 2;
        }
    }

    void move_cursor_right() {
        sel_active = false;
        if (cursor_col < 2) {
            cursor_col++;
        } else {
            cursor_channel = (cursor_channel + 1) % MAX_CHANNELS;
            cursor_col = 0;
        }
    }

    void page_up() {
        sel_active = false;
        current_line = 0;
    }

    void page_down() {
        sel_active = false;
        current_line = blocks[current_block].num_lines - 1;
    }

    void tab_next_channel(bool reverse) {
        sel_active = false;
        if (reverse) {
            cursor_channel = (cursor_channel - 1 + MAX_CHANNELS) % MAX_CHANNELS;
        } else {
            cursor_channel = (cursor_channel + 1) % MAX_CHANNELS;
        }
        cursor_col = 0;
    }

    void select_vertical(int delta) {
        int max_l = blocks[current_block].num_lines;
        if (!sel_active) {
            sel_active = true;
            sel_channel = cursor_channel;
            sel_start_line = current_line;
            sel_end_line = current_line;
        }
        current_line = std::clamp(current_line + delta, 0, max_l - 1);
        sel_end_line = current_line;
    }

    void copy_selection() {
        if (!sel_active) return;
        int a = std::min(sel_start_line, sel_end_line);
        int b = std::max(sel_start_line, sel_end_line);
        clipboard.has_data = true;
        clipboard.channel = sel_channel;
        clipboard.cells.clear();
        for (int i = a; i <= b; ++i) {
            clipboard.cells.push_back(blocks[current_block].lines[i][sel_channel]);
        }
        sel_active = false;
    }

    void paste_clipboard() {
        if (!clipboard.has_data || clipboard.cells.empty()) return;
        int max_l = blocks[current_block].num_lines;
        for (size_t i = 0; i < clipboard.cells.size(); ++i) {
            int dst = current_line + (int)i;
            if (dst >= max_l) break;
            blocks[current_block].lines[dst][cursor_channel] = clipboard.cells[i];
        }
        sel_active = false;
    }

    void delete_action() {
        if (sel_active) {
            int a = std::min(sel_start_line, sel_end_line);
            int b = std::max(sel_start_line, sel_end_line);
            for (int i = a; i <= b; ++i) {
                blocks[current_block].lines[i][sel_channel] = Cell{};
            }
            sel_active = false;
        } else {
            Cell& c = blocks[current_block].lines[current_line][cursor_channel];
            if (cursor_col == 0) {
                c = Cell{};
            } else if (cursor_col == 1) {
                c.volume = 0;
                c.has_volume = false;
            } else {
                c.fx_cmd = 0;
                c.fx_param = 0;
            }
        }
    }

    void transpose_note_at_cursor(int semitones) {
        Cell& c = blocks[current_block].lines[current_line][cursor_channel];
        if (c.note >= 1 && c.note <= 96) {
            int n = (int)c.note + semitones;
            c.note = (uint8_t)std::clamp(n, 1, 96);
        }
    }

    static std::string note_to_string(uint8_t note) {
        if (note == 0 || note > 96) return "---";
        static const char* names[12] = {
            "C-", "C#", "D-", "D#", "E-", "F-",
            "F#", "G-", "G#", "A-", "A#", "B-"
        };
        int idx = (note - 1) % 12;
        int oct = (note - 1) / 12 + 1;
        char buf[8];
        std::snprintf(buf, sizeof(buf), "%s%d", names[idx], oct);
        return std::string(buf);
    }

    static std::string cell_vol_to_string(const Cell& c) {
        char buf[4];
        int v = c.has_volume ? std::clamp((int)c.volume, 0, 64) : 0;
        std::snprintf(buf, sizeof(buf), "%02d", v);
        return std::string(buf);
    }

    static std::string cell_fx_to_string(const Cell& c) {
        char buf[4];
        uint8_t fx_byte = ((c.fx_cmd & 0x0F) << 4) | (c.fx_param & 0x0F);
        std::snprintf(buf, sizeof(buf), "%02X", fx_byte);
        return std::string(buf);
    }

    bool save_project(const std::string& filepath) {
        std::ofstream out(filepath, std::ios::binary);
        if (!out) return false;

        std::string ext = ".med";
        auto dot = filepath.find_last_of('.');
        if (dot != std::string::npos) ext = filepath.substr(dot);

        char magic[8] = {'D','E','C','8','9','1','1','2'};
        if (ext == ".mod") std::memcpy(magic, "M.K.DEC1", 8);
        else if (ext == ".xm") std::memcpy(magic, "XM_DEC12", 8);
        else if (ext == ".if") std::memcpy(magic, "IF_DEC12", 8);
        else std::memcpy(magic, "MMD0DEC1", 8);

        out.write(magic, 8);
        uint16_t u_pos = (uint16_t)song_pos;
        uint16_t u_len = (uint16_t)song_len;
        uint16_t u_bpm = (uint16_t)bpm;
        uint16_t u_ss  = (uint16_t)speed_ss;
        uint16_t u_blk_count = (uint16_t)blocks.size();

        out.write((char*)&u_pos, 2);
        out.write((char*)&u_len, 2);
        out.write((char*)&u_bpm, 2);
        out.write((char*)&u_ss, 2);
        out.write((char*)&u_blk_count, 2);
        out.write((char*)order_list.data(), MAX_SONG_POS);

        for (const auto& b : blocks) {
            uint16_t nl = (uint16_t)b.num_lines;
            out.write((char*)&nl, 2);
            for (int l = 0; l < b.num_lines; ++l) {
                for (int ch = 0; ch < MAX_CHANNELS; ++ch) {
                    const Cell& c = b.lines[l][ch];
                    uint8_t raw[6] = {
                        c.note, c.sample, c.volume,
                        (uint8_t)(c.has_volume ? 1 : 0),
                        c.fx_cmd, c.fx_param
                    };
                    out.write((char*)raw, 6);
                }
            }
        }

        for (int s = 1; s <= MAX_SAMPLES; ++s) {
            const Sample& smp = samples[s];
            uint32_t data_len = (uint32_t)smp.data.size();
            uint32_t sr = smp.sample_rate;
            uint32_t ls = smp.loop_start;
            uint32_t ll = smp.loop_length;
            uint8_t dv = smp.default_vol;
            int8_t tn = smp.tune;
            uint8_t bo = smp.base_oct;
            int8_t pn = smp.pan;
            uint16_t name_len = (uint16_t)smp.name.size();

            out.write((char*)&name_len, 2);
            if (name_len > 0) out.write(smp.name.data(), name_len);
            out.write((char*)&sr, 4);
            out.write((char*)&ls, 4);
            out.write((char*)&ll, 4);
            out.write((char*)&dv, 1);
            out.write((char*)&tn, 1);
            out.write((char*)&bo, 1);
            out.write((char*)&pn, 1);
            out.write((char*)&data_len, 4);
            if (data_len > 0) {
                out.write((char*)smp.data.data(), data_len * sizeof(int16_t));
            }
        }
        return true;
    }

    bool load_project(const std::string& filepath) {
        std::ifstream in(filepath, std::ios::binary);
        if (!in) return false;

        char magic[8];
        in.read(magic, 8);
        if (!in) return false;

        if (std::memcmp(magic, "MMD0DEC1", 8) == 0 ||
            std::memcmp(magic, "M.K.DEC1", 8) == 0 ||
            std::memcmp(magic, "XM_DEC12", 8) == 0 ||
            std::memcmp(magic, "IF_DEC12", 8) == 0 ||
            std::memcmp(magic, "DEC89112", 8) == 0) {

            uint16_t u_pos, u_len, u_bpm, u_ss, u_blk_count;
            in.read((char*)&u_pos, 2);
            in.read((char*)&u_len, 2);
            in.read((char*)&u_bpm, 2);
            in.read((char*)&u_ss, 2);
            in.read((char*)&u_blk_count, 2);
            in.read((char*)order_list.data(), MAX_SONG_POS);

            song_pos = std::clamp((int)u_pos, 0, 99);
            song_len = std::clamp((int)u_len, 1, 100);
            bpm = std::clamp((int)u_bpm, 32, 255);
            speed_ss = std::clamp((int)u_ss, 1, 31);

            blocks.clear();
            for (uint16_t b = 0; b < u_blk_count; ++b) {
                uint16_t nl = 64;
                in.read((char*)&nl, 2);
                Block blk(std::clamp((int)nl, MIN_BLOCK_LINES, MAX_BLOCK_LINES));
                char bname[32];
                std::snprintf(bname, sizeof(bname), "BLOCK %02d", (int)b);
                blk.name = bname;
                for (int l = 0; l < blk.num_lines; ++l) {
                    for (int ch = 0; ch < MAX_CHANNELS; ++ch) {
                        uint8_t raw[6];
                        in.read((char*)raw, 6);
                        Cell c;
                        c.note = raw[0];
                        c.sample = raw[1];
                        c.volume = std::clamp((int)raw[2], 0, 64);
                        c.has_volume = (raw[3] != 0);
                        c.fx_cmd = raw[4];
                        c.fx_param = raw[5];
                        blk.lines[l][ch] = c;
                    }
                }
                blocks.push_back(std::move(blk));
            }

            for (int s = 1; s <= MAX_SAMPLES; ++s) {
                uint16_t name_len = 0;
                in.read((char*)&name_len, 2);
                samples[s].name.resize(name_len);
                if (name_len > 0) in.read(&samples[s].name[0], name_len);
                uint32_t data_len = 0;
                in.read((char*)&samples[s].sample_rate, 4);
                in.read((char*)&samples[s].loop_start, 4);
                in.read((char*)&samples[s].loop_length, 4);
                in.read((char*)&samples[s].default_vol, 1);
                in.read((char*)&samples[s].tune, 1);
                in.read((char*)&samples[s].base_oct, 1);
                in.read((char*)&samples[s].pan, 1);
                in.read((char*)&data_len, 4);
                samples[s].data.resize(data_len);
                if (data_len > 0) {
                    in.read((char*)samples[s].data.data(), data_len * sizeof(int16_t));
                }
            }
            current_block = order_list[song_pos];
            if (current_block >= (int)blocks.size()) current_block = 0;
            current_line = 0;
            return true;
        }

        in.seekg(1080, std::ios::beg);
        char mod_tag[4];
        in.read(mod_tag, 4);
        if (in && (std::memcmp(mod_tag, "M.K.", 4) == 0 || std::memcmp(mod_tag, "4CHN", 4) == 0)) {
            in.seekg(20, std::ios::beg);
            for (int s = 1; s <= 31; ++s) {
                char sname[23] = {0};
                in.read(sname, 22);
                samples[s].name = sname;
                uint8_t len_hi, len_lo, fine, vol, rstart_hi, rstart_lo, rlen_hi, rlen_lo;
                in.read((char*)&len_hi, 1); in.read((char*)&len_lo, 1);
                in.read((char*)&fine, 1);   in.read((char*)&vol, 1);
                in.read((char*)&rstart_hi, 1); in.read((char*)&rstart_lo, 1);
                in.read((char*)&rlen_hi, 1);   in.read((char*)&rlen_lo, 1);
                uint32_t slen = ((len_hi << 8) | len_lo) * 2;
                samples[s].data.resize(slen);
                samples[s].default_vol = std::clamp((int)vol, 0, 64);
                samples[s].tune = (fine & 0x08) ? (int8_t)(fine - 16) : (int8_t)fine;
                samples[s].pan = 0;
                samples[s].loop_start = ((rstart_hi << 8) | rstart_lo) * 2;
                uint32_t rlen = ((rlen_hi << 8) | rlen_lo) * 2;
                samples[s].loop_length = (rlen > 2) ? rlen : 0;
                samples[s].sample_rate = 8287;
            }
            uint8_t slen_byte, restart_byte;
            in.read((char*)&slen_byte, 1);
            in.read((char*)&restart_byte, 1);
            song_len = std::clamp((int)slen_byte, 1, 100);
            song_pos = 0;
            uint8_t orders[128];
            in.read((char*)orders, 128);
            int max_pat = 0;
            for (int i = 0; i < 128; ++i) {
                if (i < MAX_SONG_POS) order_list[i] = orders[i];
                if (orders[i] > max_pat) max_pat = orders[i];
            }
            in.seekg(1084, std::ios::beg);
            blocks.clear();
            for (int p = 0; p <= max_pat; ++p) {
                Block blk(64);
                for (int l = 0; l < 64; ++l) {
                    for (int ch = 0; ch < 4; ++ch) {
                        uint8_t b[4];
                        in.read((char*)b, 4);
                        uint8_t smp = (b[0] & 0xF0) | (b[2] >> 4);
                        uint16_t period = ((b[0] & 0x0F) << 8) | b[1];
                        uint8_t fx = b[2] & 0x0F;
                        uint8_t fxp = b[3];
                        Cell c;
                        c.sample = smp;
                        c.fx_cmd = fx;
                        c.fx_param = fxp;
                        if (period > 0) {
                            double midi = 69.0 + 12.0 * std::log2(7093789.2 / (2.0 * period * 440.0));
                            int n = (int)std::round(midi) - 11;
                            c.note = (uint8_t)std::clamp(n, 1, 96);
                        }
                        blk.lines[l][ch] = c;
                    }
                }
                blocks.push_back(std::move(blk));
            }
            for (int s = 1; s <= 31; ++s) {
                for (size_t i = 0; i < samples[s].data.size(); ++i) {
                    int8_t pcm8 = 0;
                    in.read((char*)&pcm8, 1);
                    samples[s].data[i] = (int16_t)pcm8 * 256;
                }
            }
            current_block = order_list[0];
            current_line = 0;
            return true;
        }
        return false;
    }
};

// ============================================================================
// 3. AUDIO ENGINE (44100 HZ - BUFFER 1024
// ============================================================================
struct ChannelVoice {
    bool active = false;
    int sample_idx = 0;
    double position = 0.0;
    double step = 0.0;
    double base_freq = 440.0;
    int volume = 64;
    uint8_t base_note = 0;

    uint8_t fx_cmd = 0;
    uint8_t fx_param = 0;
    double target_freq = 440.0;
    int vibrato_phase = 0;
    uint8_t last_porta_speed = 0;
    uint8_t last_vib_param = 0;
};

class AudioEngine {
public:
    static constexpr int OUTPUT_RATE = 44100;
    static constexpr int AUDIO_BUFFER_SIZE = 1024;

    AudioEngine(TrackerState* state) : state_(state) {}
    ~AudioEngine() { shutdown(); }

    static void sdl_callback(void* userdata, Uint8* stream, int len) {
        auto* engine = static_cast<AudioEngine*>(userdata);
        int num_frames = len / (2 * sizeof(int16_t));
        engine->mix_buffer(reinterpret_cast<int16_t*>(stream), num_frames);
    }

    bool init() {
        SDL_AudioSpec desired{}, obtained{};
        desired.freq = OUTPUT_RATE;
        desired.format = AUDIO_S16SYS;
        desired.channels = 2;
        desired.samples = AUDIO_BUFFER_SIZE;
        desired.callback = sdl_callback;
        desired.userdata = this;

        dev_id_ = SDL_OpenAudioDevice(nullptr, 0, &desired, &obtained, 0);
        if (dev_id_ == 0) return false;
        SDL_PauseAudioDevice(dev_id_, 0);
        return true;
    }

    void shutdown() {
        if (dev_id_ != 0) {
            SDL_CloseAudioDevice(dev_id_);
            dev_id_ = 0;
        }
    }

    void play_song() {
        std::lock_guard<std::mutex> lock(mtx_);
        state_->song_pos = 0;
        state_->current_block = state_->order_list[0];
        if (state_->current_block >= (int)state_->blocks.size()) state_->current_block = 0;
        state_->current_line = 0;
        state_->play_mode = PlayMode::PLAY_SONG;
        tick_counter_ = 0;
        sample_accum_ = 0.0;
        process_row();
    }

    void play_block() {
        std::lock_guard<std::mutex> lock(mtx_);
        state_->current_line = 0;
        state_->play_mode = PlayMode::PLAY_BLOCK;
        tick_counter_ = 0;
        sample_accum_ = 0.0;
        process_row();
    }

    void stop_playing() {
        std::lock_guard<std::mutex> lock(mtx_);
        state_->play_mode = PlayMode::STOPPED;
        for (int i = 0; i < MAX_CHANNELS; ++i) voices_[i].active = false;
        preview_voice_.active = false;
    }

    void continue_block() {
        std::lock_guard<std::mutex> lock(mtx_);
        if (state_->play_mode == PlayMode::STOPPED) {
            state_->play_mode = PlayMode::PLAY_BLOCK;
            tick_counter_ = 0;
            sample_accum_ = 0.0;
            process_row();
        }
    }

    void continue_song() {
        std::lock_guard<std::mutex> lock(mtx_);
        if (state_->play_mode == PlayMode::STOPPED) {
            state_->play_mode = PlayMode::PLAY_SONG;
            tick_counter_ = 0;
            sample_accum_ = 0.0;
            process_row();
        }
    }

    double note_to_freq(uint8_t note, int8_t tune, uint8_t base_oct) const {
        int oct_shift = ((int)base_oct - 2) * 12;
        double semitone = (double)((int)note - 25 + oct_shift) + (double)tune / 12.0;
        return 440.0 * std::pow(2.0, (semitone - 9.0) / 12.0);
    }

    void trigger_note(int channel, uint8_t note, int sample_idx, int vol = -1) {
        std::lock_guard<std::mutex> lock(mtx_);
        if (channel < 0 || channel >= MAX_CHANNELS) return;
        if (sample_idx < 1 || sample_idx > MAX_SAMPLES) return;
        const Sample& smp = state_->samples[sample_idx];
        if (smp.data.empty()) return;

        ChannelVoice& v = voices_[channel];
        v.active = true;
        v.sample_idx = sample_idx;
        v.position = 0.0;
        v.base_note = note;
        v.base_freq = note_to_freq(note, smp.tune, smp.base_oct);
        v.step = (v.base_freq / 261.6256) * ((double)smp.sample_rate / OUTPUT_RATE);
        v.volume = (vol >= 0) ? std::clamp(vol, 0, 64) : smp.default_vol;
        v.vibrato_phase = 0;
    }

    void audition_sample(int sample_idx) {
        std::lock_guard<std::mutex> lock(mtx_);
        if (sample_idx < 1 || sample_idx > MAX_SAMPLES) return;
        const Sample& smp = state_->samples[sample_idx];
        if (smp.data.empty()) return;

        preview_voice_.active = true;
        preview_voice_.sample_idx = sample_idx;
        preview_voice_.position = 0.0;
        preview_voice_.step = (double)smp.sample_rate / OUTPUT_RATE;
        preview_voice_.volume = smp.default_vol;
    }

    void apply_effect_row(int ch, const Cell& c) {
        ChannelVoice& v = voices_[ch];
        v.fx_cmd = c.fx_cmd;
        v.fx_param = c.fx_param;

        switch (c.fx_cmd) {
            case 0x3: {
                if (c.fx_param > 0) v.last_porta_speed = c.fx_param;
                if (c.note >= 1 && c.note <= 96 && v.sample_idx >= 1) {
                    const Sample& smp = state_->samples[v.sample_idx];
                    v.target_freq = note_to_freq(c.note, smp.tune, smp.base_oct);
                }
                break;
            }
            case 0x4: {
                if (c.fx_param > 0) v.last_vib_param = c.fx_param;
                break;
            }
            case 0xB: {
                jump_target_pos_ = std::clamp((int)c.fx_param, 0, 99);
                break;
            }
            case 0xC: {
                v.volume = std::clamp((int)c.fx_param, 0, 64);
                break;
            }
            case 0xD: {
                int line = ((c.fx_param >> 4) * 10) + (c.fx_param & 0x0F);
                break_target_line_ = std::clamp(line, 0, 255);
                break;
            }
            case 0xF: {
                if (c.fx_param > 0 && c.fx_param < 0x20) {
                    state_->speed_ss = c.fx_param;
                } else if (c.fx_param >= 0x20) {
                    state_->bpm = c.fx_param;
                }
                break;
            }
            default:
                break;
        }
    }

    void apply_effect_tick(int ch) {
        ChannelVoice& v = voices_[ch];
        if (!v.active || v.sample_idx < 1) return;
        const Sample& smp = state_->samples[v.sample_idx];
        double sr_ratio = (double)smp.sample_rate / (OUTPUT_RATE * 261.6256);

        switch (v.fx_cmd) {
            case 0x0: {
                if (v.fx_param != 0) {
                    int semi = 0;
                    int mod = tick_counter_ % 3;
                    if (mod == 1) semi = (v.fx_param >> 4) & 0x0F;
                    else if (mod == 2) semi = v.fx_param & 0x0F;
                    double f = v.base_freq * std::pow(2.0, semi / 12.0);
                    v.step = f * sr_ratio;
                }
                break;
            }
            case 0x1: {
                v.base_freq *= std::pow(2.0, (double)v.fx_param / (12.0 * 32.0));
                v.step = v.base_freq * sr_ratio;
                break;
            }
            case 0x2: {
                v.base_freq /= std::pow(2.0, (double)v.fx_param / (12.0 * 32.0));
                if (v.base_freq < 20.0) v.base_freq = 20.0;
                v.step = v.base_freq * sr_ratio;
                break;
            }
            case 0x3: {
                double spd = (double)v.last_porta_speed / (12.0 * 32.0);
                if (v.base_freq < v.target_freq) {
                    v.base_freq = std::min(v.target_freq, v.base_freq * std::pow(2.0, spd));
                } else if (v.base_freq > v.target_freq) {
                    v.base_freq = std::max(v.target_freq, v.base_freq / std::pow(2.0, spd));
                }
                v.step = v.base_freq * sr_ratio;
                break;
            }
            case 0x4: {
                int speed = (v.last_vib_param >> 4) & 0x0F;
                int depth = v.last_vib_param & 0x0F;
                v.vibrato_phase = (v.vibrato_phase + speed) & 63;
                double delta = std::sin(v.vibrato_phase * 2.0 * M_PI / 64.0) * (depth / 16.0);
                double f = v.base_freq * std::pow(2.0, delta / 12.0);
                v.step = f * sr_ratio;
                break;
            }
            case 0xA: {
                int up = (v.fx_param >> 4) & 0x0F;
                int dn = v.fx_param & 0x0F;
                if (up > 0) v.volume = std::min(64, v.volume + up);
                else if (dn > 0) v.volume = std::max(0, v.volume - dn);
                break;
            }
            default:
                break;
        }
    }

    void process_row() {
        if (state_->blocks.empty()) return;
        int blk_idx = std::clamp(state_->current_block, 0, (int)state_->blocks.size() - 1);
        const Block& blk = state_->blocks[blk_idx];
        int line = std::clamp(state_->current_line, 0, blk.num_lines - 1);

        jump_target_pos_ = -1;
        break_target_line_ = -1;

        for (int ch = 0; ch < MAX_CHANNELS; ++ch) {
            const Cell& c = blk.lines[line][ch];
            int smp_idx = (c.sample > 0) ? c.sample : voices_[ch].sample_idx;

            if (c.note >= 1 && c.note <= 96 && c.fx_cmd != 0x3) {
                if (smp_idx >= 1 && smp_idx <= MAX_SAMPLES && !state_->samples[smp_idx].data.empty()) {
                    const Sample& smp = state_->samples[smp_idx];
                    voices_[ch].active = true;
                    voices_[ch].sample_idx = smp_idx;
                    voices_[ch].position = 0.0;
                    voices_[ch].base_note = c.note;
                    voices_[ch].base_freq = note_to_freq(c.note, smp.tune, smp.base_oct);
                    voices_[ch].step = (voices_[ch].base_freq / 261.6256) * ((double)smp.sample_rate / OUTPUT_RATE);
                    voices_[ch].volume = c.has_volume ? std::clamp((int)c.volume, 0, 64) : smp.default_vol;
                    voices_[ch].vibrato_phase = 0;
                }
            } else if (c.has_volume) {
                voices_[ch].volume = std::clamp((int)c.volume, 0, 64);
            }
            apply_effect_row(ch, c);
        }
    }

    void process_tick() {
        tick_counter_++;
        if (tick_counter_ >= state_->speed_ss) {
            tick_counter_ = 0;
            const Block& blk = state_->blocks[state_->current_block];

            if (jump_target_pos_ >= 0) {
                state_->song_pos = std::clamp(jump_target_pos_, 0, state_->song_len - 1);
                state_->current_block = state_->order_list[state_->song_pos];
                if (state_->current_block >= (int)state_->blocks.size()) state_->current_block = 0;
                state_->current_line = (break_target_line_ >= 0) ? break_target_line_ : 0;
            } else if (break_target_line_ >= 0) {
                if (state_->play_mode == PlayMode::PLAY_SONG) {
                    state_->song_pos = (state_->song_pos + 1) % state_->song_len;
                    state_->current_block = state_->order_list[state_->song_pos];
                    if (state_->current_block >= (int)state_->blocks.size()) state_->current_block = 0;
                }
                state_->current_line = std::min(break_target_line_, state_->blocks[state_->current_block].num_lines - 1);
            } else {
                state_->current_line++;
                if (state_->current_line >= blk.num_lines) {
                    state_->current_line = 0;
                    if (state_->play_mode == PlayMode::PLAY_SONG) {
                        state_->song_pos = (state_->song_pos + 1) % state_->song_len;
                        state_->current_block = state_->order_list[state_->song_pos];
                        if (state_->current_block >= (int)state_->blocks.size()) state_->current_block = 0;
                    }
                }
            }
            process_row();
        } else {
            for (int ch = 0; ch < MAX_CHANNELS; ++ch) {
                apply_effect_tick(ch);
            }
        }
    }

    void mix_buffer(int16_t* stereo_out, int num_frames) {
        std::lock_guard<std::mutex> lock(mtx_);
        double samples_per_tick = (OUTPUT_RATE * 2.5) / std::max(32, state_->bpm);

        for (int i = 0; i < num_frames; ++i) {
            if (state_->play_mode != PlayMode::STOPPED) {
                sample_accum_ += 1.0;
                if (sample_accum_ >= samples_per_tick) {
                    sample_accum_ -= samples_per_tick;
                    process_tick();
                }
            }

            double mix_l = 0.0;
            double mix_r = 0.0;

            for (int ch = 0; ch < MAX_CHANNELS; ++ch) {
                ChannelVoice& v = voices_[ch];
                if (!v.active || state_->channel_muted[ch]) continue;
                const Sample& smp = state_->samples[v.sample_idx];
                if (smp.data.empty()) { v.active = false; continue; }

                size_t idx = (size_t)v.position;
                if (idx >= smp.data.size()) {
                    if (smp.loop_length > 2 && smp.loop_start + smp.loop_length <= smp.data.size()) {
                        v.position = smp.loop_start + std::fmod(v.position - smp.loop_start, (double)smp.loop_length);
                        idx = (size_t)v.position;
                    } else {
                        v.active = false;
                        continue;
                    }
                }

                double frac = v.position - (double)idx;
                double s0 = smp.data[idx];
                double s1 = (idx + 1 < smp.data.size()) ? smp.data[idx + 1] : s0;
                double sample_val = (s0 + frac * (s1 - s0)) * (v.volume / 64.0) * 0.45;

                // All 4 channels default to centered mono (pan = 0), panned L->R via Sample Editor PAN
                double pan_norm = std::clamp((double)smp.pan / 64.0, -1.0, 1.0);
                double gain_l = 0.5 * (1.0 - pan_norm);
                double gain_r = 0.5 * (1.0 + pan_norm);

                mix_l += sample_val * gain_l * 1.41421356;
                mix_r += sample_val * gain_r * 1.41421356;

                v.position += v.step;
            }

            if (preview_voice_.active) {
                const Sample& smp = state_->samples[preview_voice_.sample_idx];
                size_t idx = (size_t)preview_voice_.position;
                if (idx < smp.data.size()) {
                    double val = smp.data[idx] * (preview_voice_.volume / 64.0) * 0.65;
                    double pan_norm = std::clamp((double)smp.pan / 64.0, -1.0, 1.0);
                    double gain_l = 0.5 * (1.0 - pan_norm);
                    double gain_r = 0.5 * (1.0 + pan_norm);
                    mix_l += val * gain_l * 1.41421356;
                    mix_r += val * gain_r * 1.41421356;
                    preview_voice_.position += preview_voice_.step;
                } else {
                    preview_voice_.active = false;
                }
            }

            if (state_->hw_filter) {
                lp_left_  += 0.25 * (mix_l - lp_left_);
                lp_right_ += 0.25 * (mix_r - lp_right_);
                mix_l = lp_left_;
                mix_r = lp_right_;
            }

            stereo_out[i * 2]     = (int16_t)std::clamp(mix_l, -32767.0, 32767.0);
            stereo_out[i * 2 + 1] = (int16_t)std::clamp(mix_r, -32767.0, 32767.0);
        }
    }

    bool load_sample_file(int sample_idx, const std::string& filepath) {
        if (sample_idx < 1 || sample_idx > MAX_SAMPLES) return false;
        std::string ext;
        auto dot = filepath.find_last_of('.');
        if (dot != std::string::npos) {
            ext = filepath.substr(dot);
            for (char& c : ext) c = (char)std::tolower(c);
        }
        if (ext == ".wav") return load_wav(sample_idx, filepath);
        if (ext == ".aiff" || ext == ".aif") {
            if (load_aiff(sample_idx, filepath)) return true;
            return load_via_ffmpeg_wav(sample_idx, filepath);
        }
        if (ext == ".mp3") return load_mp3_via_decoder(sample_idx, filepath);
        if (load_wav(sample_idx, filepath)) return true;
        if (load_aiff(sample_idx, filepath)) return true;
        return load_via_ffmpeg_wav(sample_idx, filepath);
    }

    bool export_master(const std::string& filepath, bool block_only) {
        PlayMode prev_mode = state_->play_mode;
        int prev_pos = state_->song_pos;
        int prev_blk = state_->current_block;
        int prev_line = state_->current_line;

        state_->current_line = 0;
        if (!block_only) {
            state_->song_pos = 0;
            state_->current_block = state_->order_list[0];
            state_->play_mode = PlayMode::PLAY_SONG;
        } else {
            state_->play_mode = PlayMode::PLAY_BLOCK;
        }
        tick_counter_ = 0;
        sample_accum_ = 0.0;
        process_row();

        std::vector<int16_t> master_pcm;
        const int chunk = AUDIO_BUFFER_SIZE;
        int16_t buf[chunk * 2];

        int start_pos = state_->song_pos;
        int prev_l = 0;
        bool wrapped = false;
        while (!wrapped && master_pcm.size() < OUTPUT_RATE * 2 * 600) {
            mix_buffer(buf, chunk);
            master_pcm.insert(master_pcm.end(), buf, buf + chunk * 2);
            if (block_only && state_->current_line < prev_l) wrapped = true;
            if (!block_only && state_->song_pos < start_pos) wrapped = true;
            if (!block_only && state_->song_len == 1 && state_->current_line < prev_l) wrapped = true;
            prev_l = state_->current_line;
            start_pos = state_->song_pos;
        }

        state_->play_mode = prev_mode;
        state_->song_pos = prev_pos;
        state_->current_block = prev_blk;
        state_->current_line = prev_line;

        std::string ext = ".wav";
        auto dot = filepath.find_last_of('.');
        if (dot != std::string::npos) ext = filepath.substr(dot);

        std::string wav_target = (ext == ".mp3") ? "dec_tmp_export.wav" : filepath;
        std::ofstream out(wav_target, std::ios::binary);
        if (!out) return false;

        uint32_t data_bytes = (uint32_t)(master_pcm.size() * sizeof(int16_t));
        uint32_t riff_size = 36 + data_bytes;
        uint16_t fmt = 1, ch = 2, align = 4, bits = 16;
        uint32_t sr = OUTPUT_RATE, br = OUTPUT_RATE * 4, fmt_sz = 16;

        out.write("RIFF", 4); out.write((char*)&riff_size, 4);
        out.write("WAVEfmt ", 8); out.write((char*)&fmt_sz, 4);
        out.write((char*)&fmt, 2); out.write((char*)&ch, 2);
        out.write((char*)&sr, 4); out.write((char*)&br, 4);
        out.write((char*)&align, 2); out.write((char*)&bits, 2);
        out.write("data", 4); out.write((char*)&data_bytes, 4);
        out.write((char*)master_pcm.data(), data_bytes);
        out.close();

        if (ext == ".mp3") {
#ifdef _WIN32
            STARTUPINFOA si{};
            PROCESS_INFORMATION pi{};
            si.cb = sizeof(si);
            si.dwFlags = STARTF_USESHOWWINDOW;
            si.wShowWindow = SW_HIDE;
            std::string cmd = "ffmpeg -y -i \"" + wav_target + "\" -b:a 320k \"" + filepath + "\"";
            std::vector<char> cmd_buf(cmd.begin(), cmd.end());
            cmd_buf.push_back('\0');
            int r = -1;
            if (CreateProcessA(nullptr, cmd_buf.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
                WaitForSingleObject(pi.hProcess, INFINITE);
                DWORD exit_code = 1;
                GetExitCodeProcess(pi.hProcess, &exit_code);
                CloseHandle(pi.hProcess);
                CloseHandle(pi.hThread);
                r = (int)exit_code;
            }
#else
            std::string cmd = "ffmpeg -y -i \"" + wav_target + "\" -b:a 320k \"" + filepath + "\" >/dev/null 2>&1";
            int r = std::system(cmd.c_str());
#endif
            std::remove(wav_target.c_str());
            return r == 0;
        }
        return true;
    }

private:
    TrackerState* state_;
    SDL_AudioDeviceID dev_id_ = 0;
    mutable std::mutex mtx_;

    ChannelVoice voices_[MAX_CHANNELS];
    ChannelVoice preview_voice_;

    int tick_counter_ = 0;
    double sample_accum_ = 0.0;
    int jump_target_pos_ = -1;
    int break_target_line_ = -1;

    double lp_left_ = 0.0;
    double lp_right_ = 0.0;

    static double ieee754_80_to_double(const uint8_t b[10]) {
        int sign = (b[0] & 0x80) ? -1 : 1;
        int exp = (((b[0] & 0x7F) << 8) | b[1]) - 16383;
        uint64_t mant = 0;
        for (int i = 0; i < 8; ++i) {
            mant = (mant << 8) | b[2 + i];
        }
        if (exp == -16383 && mant == 0) return 0.0;
        double f = (double)mant / (double)(1ULL << 63);
        return sign * std::ldexp(f, exp);
    }

    static std::string to_short_path_if_possible(const std::string& p) {
#ifdef _WIN32
        char buf[MAX_PATH] = {0};
        DWORD len = GetShortPathNameA(p.c_str(), buf, MAX_PATH);
        if (len > 0 && len < MAX_PATH) {
            return std::string(buf, len);
        }
#endif
        return p;
    }

    bool load_wav(int sample_idx, const std::string& filepath) {
        std::ifstream in(filepath, std::ios::binary);
        if (!in) return false;

        in.seekg(0, std::ios::end);
        std::streamoff file_sz = in.tellg();
        in.seekg(0, std::ios::beg);
        if (file_sz < 44) return false;

        char riff[12];
        in.read(riff, 12);
        if (!in || std::memcmp(riff, "RIFF", 4) != 0 || std::memcmp(riff + 8, "WAVE", 4) != 0) return false;

        uint16_t audio_fmt = 1, channels = 1, bits_per_sample = 16;
        uint32_t sample_rate = OUTPUT_RATE;
        std::vector<int16_t> pcm;

        while (in) {
            std::streamoff cur_pos = in.tellg();
            if (cur_pos < 0 || cur_pos + 8 > file_sz) break;

            char chunk_id[4] = {0};
            uint32_t chunk_size = 0;
            in.read(chunk_id, 4);
            in.read((char*)&chunk_size, 4);
            if (!in) break;

            std::streamoff data_start = in.tellg();
            std::streamoff max_avail = file_sz - data_start;
            if (max_avail < 0) break;

            if (std::memcmp(chunk_id, "fmt ", 4) == 0) {
                if (chunk_size < 16) {
                    in.seekg(chunk_size, std::ios::cur);
                    continue;
                }
                uint16_t fmt_tag = 1, ch = 1, bps = 16;
                uint32_t sr = OUTPUT_RATE, byte_rate = 0;
                uint16_t block_align = 0;
                in.read((char*)&fmt_tag, 2);
                in.read((char*)&ch, 2);
                in.read((char*)&sr, 4);
                in.read((char*)&byte_rate, 4);
                in.read((char*)&block_align, 2);
                in.read((char*)&bps, 2);

                uint32_t read_so_far = 16;
                if (fmt_tag == 0xFFFE && chunk_size >= 26) {
                    uint16_t cb_size = 0, valid_bps = 0;
                    uint32_t ch_mask = 0;
                    uint16_t sub_fmt = 1;
                    in.read((char*)&cb_size, 2);
                    read_so_far += 2;
                    if (cb_size >= 22 && chunk_size >= 40) {
                        in.read((char*)&valid_bps, 2);
                        in.read((char*)&ch_mask, 4);
                        in.read((char*)&sub_fmt, 2);
                        read_so_far += 8;
                        fmt_tag = sub_fmt;
                    }
                }
                if (chunk_size > read_so_far) {
                    std::streamoff rem_fmt = std::min<std::streamoff>(chunk_size - read_so_far, file_sz - in.tellg());
                    if (rem_fmt > 0) in.seekg(rem_fmt, std::ios::cur);
                }

                audio_fmt = fmt_tag;
                channels = std::max<uint16_t>(1, ch);
                sample_rate = std::max<uint32_t>(1, sr);
                bits_per_sample = bps;
            } else if (std::memcmp(chunk_id, "data", 4) == 0) {
                uint32_t effective_size = chunk_size;
                if (effective_size == 0 || (std::streamoff)effective_size > max_avail) {
                    effective_size = static_cast<uint32_t>(max_avail);
                }
                int bytes_per_sample = std::max(1, (int)(bits_per_sample / 8));
                int frame_bytes = bytes_per_sample * (int)channels;
                size_t total_frames = (frame_bytes > 0) ? (effective_size / (size_t)frame_bytes) : 0;
                pcm.resize(total_frames);

                size_t actual_frames = 0;
                for (size_t i = 0; i < total_frames; ++i) {
                    double acc = 0.0;
                    bool ok_frame = true;
                    for (uint16_t c = 0; c < channels; ++c) {
                        double s_norm = 0.0;
                        if (audio_fmt == 3 && bits_per_sample == 32) {
                            float f32 = 0.0f;
                            if (!in.read((char*)&f32, 4)) { ok_frame = false; break; }
                            if (std::isfinite(f32)) s_norm = (double)f32;
                        } else if (audio_fmt == 3 && bits_per_sample == 64) {
                            double f64 = 0.0;
                            if (!in.read((char*)&f64, 8)) { ok_frame = false; break; }
                            if (std::isfinite(f64)) s_norm = f64;
                        } else if (bits_per_sample == 8) {
                            uint8_t u8 = 128;
                            if (!in.read((char*)&u8, 1)) { ok_frame = false; break; }
                            s_norm = ((double)u8 - 128.0) / 128.0;
                        } else if (bits_per_sample == 16) {
                            int16_t s16 = 0;
                            if (!in.read((char*)&s16, 2)) { ok_frame = false; break; }
                            s_norm = (double)s16 / 32768.0;
                        } else if (bits_per_sample == 24) {
                            uint8_t b[3] = {0};
                            if (!in.read((char*)b, 3)) { ok_frame = false; break; }
                            int32_t s24 = ((int32_t)b[2] << 24) | ((int32_t)b[1] << 16) | ((int32_t)b[0] << 8);
                            s_norm = (double)(s24 >> 8) / 8388608.0;
                        } else if (bits_per_sample == 32) {
                            int32_t s32 = 0;
                            if (!in.read((char*)&s32, 4)) { ok_frame = false; break; }
                            s_norm = (double)s32 / 2147483648.0;
                        } else {
                            in.seekg(bytes_per_sample, std::ios::cur);
                            if (!in) { ok_frame = false; break; }
                        }
                        acc += s_norm;
                    }
                    if (!ok_frame) break;
                    double mono = (acc / (double)channels) * 32767.0;
                    pcm[i] = (int16_t)std::clamp(mono, -32767.0, 32767.0);
                    ++actual_frames;
                }
                pcm.resize(actual_frames);
                break;
            } else {
                std::streamoff skip = (std::streamoff)chunk_size;
                if (chunk_size & 1) skip += 1;
                skip = std::min(skip, file_sz - in.tellg());
                if (skip <= 0) break;
                in.seekg(skip, std::ios::cur);
                if (!in) break;
            }
        }

        if (pcm.empty()) return false;
        std::lock_guard<std::mutex> lock(mtx_);
        Sample& smp = state_->samples[sample_idx];
        auto slash = filepath.find_last_of("/\\");
        smp.name = (slash != std::string::npos) ? filepath.substr(slash + 1) : filepath;
        smp.data = std::move(pcm);
        smp.sample_rate = sample_rate;
        smp.loop_start = 0;
        smp.loop_length = 0;
        smp.default_vol = 64;
        smp.pan = 0;
        return true;
    }

    bool load_aiff(int sample_idx, const std::string& filepath) {
        std::ifstream in(filepath, std::ios::binary);
        if (!in) return false;

        in.seekg(0, std::ios::end);
        std::streamoff file_sz = in.tellg();
        in.seekg(0, std::ios::beg);
        if (file_sz < 12) return false;

        char form[12];
        in.read(form, 12);
        if (!in || std::memcmp(form, "FORM", 4) != 0) return false;
        bool is_aiff = (std::memcmp(form + 8, "AIFF", 4) == 0);
        bool is_aifc = (std::memcmp(form + 8, "AIFC", 4) == 0);
        if (!is_aiff && !is_aifc) return false;

        auto read_be32 = [&]() -> uint32_t {
            uint8_t b[4] = {0}; in.read((char*)b, 4);
            return ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) | ((uint32_t)b[2] << 8) | (uint32_t)b[3];
        };
        auto read_be16 = [&]() -> uint16_t {
            uint8_t b[2] = {0}; in.read((char*)b, 2);
            return (uint16_t)((b[0] << 8) | b[1]);
        };

        uint16_t channels = 1, bits = 16;
        uint32_t num_frames = 0;
        uint32_t sample_rate = OUTPUT_RATE;
        bool float32_aifc = false;
        bool float64_aifc = false;
        std::vector<int16_t> pcm;

        while (in) {
            std::streamoff cur = in.tellg();
            if (cur < 0 || cur + 8 > file_sz) break;

            char id[4] = {0};
            in.read(id, 4);
            if (!in) break;
            uint32_t sz = read_be32();
            if (!in) break;

            std::streamoff avail = file_sz - in.tellg();
            if (avail < 0) break;

            if (std::memcmp(id, "COMM", 4) == 0) {
                if (sz < 18) {
                    std::streamoff sk = std::min<std::streamoff>(sz, avail);
                    if (sk > 0) in.seekg(sk, std::ios::cur);
                    continue;
                }
                channels = std::max<uint16_t>(1, read_be16());
                num_frames = read_be32();
                bits = std::max<uint16_t>(8, read_be16());
                uint8_t ext[10] = {0};
                in.read((char*)ext, 10);
                double sr_d = ieee754_80_to_double(ext);
                if (std::isfinite(sr_d) && sr_d > 100.0 && sr_d < 384000.0) {
                    sample_rate = (uint32_t)std::llround(sr_d);
                }
                uint32_t read_comm = 18;
                if (sz > 18 && avail >= 4) {
                    char comp[4] = {0};
                    in.read(comp, 4);
                    read_comm += 4;
                    if (std::memcmp(comp, "fl32", 4) == 0 || std::memcmp(comp, "FL32", 4) == 0) {
                        float32_aifc = true;
                    } else if (std::memcmp(comp, "fl64", 4) == 0 || std::memcmp(comp, "FL64", 4) == 0) {
                        float64_aifc = true;
                    }
                }
                if (sz > read_comm) {
                    std::streamoff rem = std::min<std::streamoff>(sz - read_comm, file_sz - in.tellg());
                    if (rem > 0) in.seekg(rem, std::ios::cur);
                }
            } else if (std::memcmp(id, "SSND", 4) == 0) {
                if (sz < 8 || avail < 8) break;
                uint32_t offset = read_be32();
                uint32_t blk_size = read_be32();
                (void)blk_size;

                std::streamoff cur_ssnd = in.tellg();
                std::streamoff rem_ssnd = file_sz - cur_ssnd;
                uint32_t eff_sz = (std::streamoff)sz - 8;
                if ((std::streamoff)eff_sz > rem_ssnd) eff_sz = static_cast<uint32_t>(rem_ssnd);

                if (offset > 0) {
                    std::streamoff sk_off = std::min<std::streamoff>(offset, eff_sz);
                    in.seekg(sk_off, std::ios::cur);
                    eff_sz -= static_cast<uint32_t>(sk_off);
                }

                size_t data_bytes = (size_t)eff_sz;
                int bps = std::max(1, (int)(bits / 8));
                size_t max_frames_by_bytes = (bps * (int)channels > 0) ? (data_bytes / (size_t)(bps * (int)channels)) : num_frames;
                size_t frames = (num_frames > 0) ? std::min<size_t>(num_frames, max_frames_by_bytes) : max_frames_by_bytes;
                pcm.resize(frames);

                size_t actual_frames = 0;
                for (size_t i = 0; i < frames; ++i) {
                    double acc = 0.0;
                    bool ok_frame = true;
                    for (uint16_t c = 0; c < channels; ++c) {
                        double s_norm = 0.0;
                        if (float32_aifc && bits == 32) {
                            uint32_t u = read_be32();
                            if (!in) { ok_frame = false; break; }
                            float f32 = 0.0f;
                            std::memcpy(&f32, &u, 4);
                            if (std::isfinite(f32)) s_norm = (double)f32;
                        } else if (float64_aifc && bits == 64) {
                            uint64_t u64 = 0;
                            for (int k = 0; k < 8; ++k) {
                                uint8_t byte = 0;
                                if (!in.read((char*)&byte, 1)) { ok_frame = false; break; }
                                u64 = (u64 << 8) | byte;
                            }
                            if (!ok_frame) break;
                            double f64 = 0.0;
                            std::memcpy(&f64, &u64, 8);
                            if (std::isfinite(f64)) s_norm = f64;
                        } else if (bits == 8) {
                            int8_t s8 = 0;
                            if (!in.read((char*)&s8, 1)) { ok_frame = false; break; }
                            s_norm = (double)s8 / 128.0;
                        } else if (bits == 16) {
                            int16_t s16 = (int16_t)read_be16();
                            if (!in) { ok_frame = false; break; }
                            s_norm = (double)s16 / 32768.0;
                        } else if (bits == 24) {
                            uint8_t b[3] = {0};
                            if (!in.read((char*)b, 3)) { ok_frame = false; break; }
                            int32_t s24 = ((int32_t)b[0] << 24) | ((int32_t)b[1] << 16) | ((int32_t)b[2] << 8);
                            s_norm = (double)(s24 >> 8) / 8388608.0;
                        } else if (bits == 32) {
                            int32_t s32 = (int32_t)read_be32();
                            if (!in) { ok_frame = false; break; }
                            s_norm = (double)s32 / 2147483648.0;
                        } else {
                            in.seekg(bps, std::ios::cur);
                            if (!in) { ok_frame = false; break; }
                        }
                        acc += s_norm;
                    }
                    if (!ok_frame) break;
                    double mono = (acc / (double)channels) * 32767.0;
                    pcm[i] = (int16_t)std::clamp(mono, -32767.0, 32767.0);
                    ++actual_frames;
                }
                pcm.resize(actual_frames);
                break;
            } else {
                std::streamoff skip = (std::streamoff)sz;
                if (sz & 1) skip += 1;
                skip = std::min(skip, file_sz - in.tellg());
                if (skip <= 0) break;
                in.seekg(skip, std::ios::cur);
                if (!in) break;
            }
        }
        if (pcm.empty()) return false;
        std::lock_guard<std::mutex> lock(mtx_);
        Sample& smp = state_->samples[sample_idx];
        auto slash = filepath.find_last_of("/\\");
        smp.name = (slash != std::string::npos) ? filepath.substr(slash + 1) : filepath;
        smp.data = std::move(pcm);
        smp.sample_rate = sample_rate;
        smp.loop_start = 0;
        smp.loop_length = 0;
        smp.default_vol = 64;
        smp.pan = 0;
        return true;
    }

    bool load_via_ffmpeg_wav(int sample_idx, const std::string& filepath) {
        std::string tmp_wav = "dec_tmp_import_hq.wav";
        std::string in_short = to_short_path_if_possible(filepath);
        std::remove(tmp_wav.c_str());

#ifdef _WIN32
        STARTUPINFOA si{};
        PROCESS_INFORMATION pi{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESHOWWINDOW;
        si.wShowWindow = SW_HIDE;
        std::string cmd = "ffmpeg -y -i \"" + in_short + "\" -vn -ac 1 -ar 44100 -sample_fmt s16 -f wav \"" + tmp_wav + "\"";
        std::vector<char> cmd_buf(cmd.begin(), cmd.end());
        cmd_buf.push_back('\0');
        int res = -1;
        if (CreateProcessA(nullptr, cmd_buf.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
            WaitForSingleObject(pi.hProcess, INFINITE);
            DWORD exit_code = 1;
            GetExitCodeProcess(pi.hProcess, &exit_code);
            CloseHandle(pi.hProcess);
            CloseHandle(pi.hThread);
            res = (int)exit_code;
        }
#else
        std::string cmd = "ffmpeg -y -i \"" + in_short + "\" -vn -ac 1 -ar 44100 -sample_fmt s16 -f wav \"" + tmp_wav + "\" >/dev/null 2>&1";
        int res = std::system(cmd.c_str());
#endif
        if (res == 0 && load_wav(sample_idx, tmp_wav)) {
            auto slash = filepath.find_last_of("/\\");
            state_->samples[sample_idx].name = (slash != std::string::npos) ? filepath.substr(slash + 1) : filepath;
            std::remove(tmp_wav.c_str());
            return true;
        }
        std::remove(tmp_wav.c_str());
        return false;
    }

    bool load_mp3_via_decoder(int sample_idx, const std::string& filepath) {
        return load_via_ffmpeg_wav(sample_idx, filepath);
    }
};

// ============================================================================
// 4. SAMPLE EDITOR 
// ============================================================================
class SampleEditor {
public:
    SampleEditor(TrackerState* state) : state_(state) {}

    void zoom_in() {
        Sample& smp = state_->samples[state_->current_sample];
        double max_z = std::max(1.0, (double)smp.data.size() / 16.0);
        zoom_ = std::min(max_z, zoom_ * 2.0);
        clamp_offset();
    }

    void zoom_out() {
        zoom_ = std::max(1.0, zoom_ / 2.0);
        clamp_offset();
    }

    void zoom_reset() {
        zoom_ = 1.0;
        view_offset_ = 0.0;
    }

    double get_zoom() const { return zoom_; }
    double get_view_offset() const { return view_offset_; }

    void set_view_offset(double off) {
        double max_off = std::max(0.0, 1.0 - (1.0 / zoom_));
        view_offset_ = std::clamp(off, 0.0, max_off);
    }

    void pan_by(double delta_ratio) {
        set_view_offset(view_offset_ + delta_ratio / zoom_);
    }

    void begin_selection(double norm_pos) {
        norm_pos = std::clamp(norm_pos, 0.0, 1.0);
        anchor_norm_ = norm_pos;
        sel_start_ = norm_pos;
        sel_end_ = norm_pos;
        has_sel_ = true;
    }

    void update_selection(double norm_pos) {
        norm_pos = std::clamp(norm_pos, 0.0, 1.0);
        sel_start_ = std::min(anchor_norm_, norm_pos);
        sel_end_ = std::max(anchor_norm_, norm_pos);
        has_sel_ = true;
    }

    void clear_selection() { has_sel_ = false; }
    bool has_selection() const { return has_sel_; }
    double sel_start_norm() const { return sel_start_; }
    double sel_end_norm() const { return sel_end_; }

    void undo() {
        if (!undo_stack_.empty()) {
            state_->samples[state_->current_sample] = undo_stack_.back();
            undo_stack_.pop_back();
            has_sel_ = false;
            clamp_offset();
        }
    }

    void cut_from_right() {
        Sample& smp = state_->samples[state_->current_sample];
        if (smp.data.empty()) return;
        push_undo();

        size_t n = smp.data.size();
        if (has_sel_ && (sel_end_ - sel_start_) > 0.0005) {
            size_t i_start = std::min((size_t)(sel_start_ * n), n);
            size_t i_end   = std::min((size_t)(sel_end_ * n), n);
            if (i_end > i_start) {
                smp.data.erase(smp.data.begin() + i_start, smp.data.begin() + i_end);
            }
            has_sel_ = false;
        } else {
            size_t cut_len = std::max((size_t)1, n / 10);
            if (n > cut_len) smp.data.resize(n - cut_len);
        }
        if (smp.loop_start + smp.loop_length > smp.data.size()) {
            smp.loop_start = 0;
            smp.loop_length = 0;
        }
        clamp_offset();
    }

    void copy_selection() {
        const Sample& smp = state_->samples[state_->current_sample];
        if (smp.data.empty()) return;
        if (has_sel_ && (sel_end_ - sel_start_) > 0.0005) {
            size_t n = smp.data.size();
            size_t i_start = std::min((size_t)(sel_start_ * n), n);
            size_t i_end   = std::min((size_t)(sel_end_ * n), n);
            clipboard_.assign(smp.data.begin() + i_start, smp.data.begin() + i_end);
        } else {
            clipboard_ = smp.data;
        }
    }

    void paste_into_current() {
        if (clipboard_.empty()) return;
        Sample& smp = state_->samples[state_->current_sample];
        push_undo();
        double target_norm = has_sel_ ? sel_end_ : 1.0;
        size_t pos = std::min((size_t)(std::clamp(target_norm, 0.0, 1.0) * smp.data.size()), smp.data.size());
        smp.data.insert(smp.data.begin() + pos, clipboard_.begin(), clipboard_.end());
        clamp_offset();
    }

    void reverse() {
        Sample& smp = state_->samples[state_->current_sample];
        if (smp.data.empty()) return;
        push_undo();
        if (has_sel_ && (sel_end_ - sel_start_) > 0.0005) {
            size_t n = smp.data.size();
            size_t i_start = std::min((size_t)(sel_start_ * n), n);
            size_t i_end   = std::min((size_t)(sel_end_ * n), n);
            std::reverse(smp.data.begin() + i_start, smp.data.begin() + i_end);
        } else {
            std::reverse(smp.data.begin(), smp.data.end());
        }
    }

    void amplify(int percent) {
        Sample& smp = state_->samples[state_->current_sample];
        if (smp.data.empty()) return;
        percent = std::clamp(percent, 0, 200);
        push_undo();
        double gain = percent / 100.0;
        size_t n = smp.data.size();
        bool use_sel = has_sel_ && (sel_end_ - sel_start_) > 0.0005;
        size_t i_start = use_sel ? std::min((size_t)(sel_start_ * n), n) : 0;
        size_t i_end   = use_sel ? std::min((size_t)(sel_end_ * n), n) : n;
        for (size_t i = i_start; i < i_end; ++i) {
            double v = smp.data[i] * gain;
            smp.data[i] = (int16_t)std::clamp(v, -32767.0, 32767.0);
        }
    }

    void normalize() {
        Sample& smp = state_->samples[state_->current_sample];
        if (smp.data.empty()) return;
        int16_t peak = 0;
        for (int16_t s : smp.data) {
            int16_t a = (s == -32768) ? 32767 : (int16_t)std::abs(s);
            if (a > peak) peak = a;
        }
        if (peak == 0) return;
        push_undo();
        double scale = 32767.0 / (double)peak;
        for (int16_t& s : smp.data) {
            s = (int16_t)std::clamp(s * scale, -32767.0, 32767.0);
        }
    }

    void set_tune(int tune) {
        state_->samples[state_->current_sample].tune = (int8_t)std::clamp(tune, -24, 24);
    }

    void set_base_oct(int oct) {
        state_->samples[state_->current_sample].base_oct = (uint8_t)std::clamp(oct, 0, 8);
    }

    void cycle_pan_left_to_right() {
        // Cycles Left (-64) -> Center-Left (-32) -> Center (0) -> Center-Right (+32) -> Right (+64) -> Left (-64)
        Sample& smp = state_->samples[state_->current_sample];
        int next_pan = smp.pan + 32;
        if (next_pan > 64) {
            next_pan = -64;
        }
        smp.pan = (int8_t)next_pan;
    }

private:
    TrackerState* state_;
    double zoom_ = 1.0;
    double view_offset_ = 0.0;

    bool has_sel_ = false;
    double anchor_norm_ = 0.0;
    double sel_start_ = 0.0;
    double sel_end_ = 0.0;

    std::vector<int16_t> clipboard_;
    std::vector<Sample> undo_stack_;

    void clamp_offset() {
        double max_off = std::max(0.0, 1.0 - (1.0 / zoom_));
        view_offset_ = std::clamp(view_offset_, 0.0, max_off);
    }

    void push_undo() {
        if (undo_stack_.size() >= 16) undo_stack_.erase(undo_stack_.begin());
        undo_stack_.push_back(state_->samples[state_->current_sample]);
    }
};

// ============================================================================
// 5. NATIVE WINDOWS FILE SAMPLEEEESSS (OPEN / SAVE)
// ============================================================================
static std::string open_file_dialog(const char* filter) {
#ifdef _WIN32
    char filename[MAX_PATH] = {0};
    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = filter;
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetOpenFileNameA(&ofn)) {
        return std::string(filename);
    }
#else
    (void)filter;
#endif
    return "";
}

static std::string save_file_dialog(const char* filter, const char* default_ext) {
#ifdef _WIN32
    char filename[MAX_PATH] = {0};
    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = filter;
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = default_ext;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (GetSaveFileNameA(&ofn)) {
        return std::string(filename);
    }
#else
    (void)filter;
    (void)default_ext;
#endif
    return "";
}

// ============================================================================
// 6. UI DEC-editor (c)1989 V1.12
// ============================================================================
class UIRenderer {
public:
    static constexpr int NATIVE_W = 640;
    static constexpr int NATIVE_H = 256;

    UIRenderer(TrackerState* state, AudioEngine* audio, SampleEditor* smp_ed)
        : state_(state), audio_(audio), smp_ed_(smp_ed), pixels_(NATIVE_W * NATIVE_H, 0) {}

    ~UIRenderer() {
        if (framebuffer_) SDL_DestroyTexture(framebuffer_);
    }

    bool init(SDL_Renderer* renderer) {
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
        framebuffer_ = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                         SDL_TEXTUREACCESS_STREAMING, NATIVE_W, NATIVE_H);
        return framebuffer_ != nullptr;
    }

    void render(SDL_Renderer* renderer, int win_w, int win_h) {
        draw_top_title_bar();
        draw_control_panel();
        if (state_->show_sample_editor) {
            draw_sample_editor_overlay();
        } else {
            draw_tracker_grid();
        }
        if (state_->show_prefs_modal) {
            draw_prefs_overlay();
        }
        if (state_->show_help_modal) {
            draw_help_overlay();
        }
        if (state_->top_menu_visible) {
            draw_hidden_right_click_menu();
        }

        SDL_UpdateTexture(framebuffer_, nullptr, pixels_.data(), NATIVE_W * sizeof(uint32_t));
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        int scale_x = std::max(1, win_w / NATIVE_W);
        int scale_y = std::max(1, win_h / (NATIVE_H * 2));
        int int_scale = std::min(scale_x, scale_y);

        SDL_Rect dst;
        dst.w = NATIVE_W * int_scale;
        dst.h = (NATIVE_H * 2) * int_scale;
        dst.x = (win_w - dst.w) / 2;
        dst.y = (win_h - dst.h) / 2;

        SDL_RenderCopy(renderer, framebuffer_, nullptr, &dst);
        SDL_RenderPresent(renderer);
    }

    void handle_mouse_click(int win_x, int win_y, int button, int win_w, int win_h) {
        int scale_x = std::max(1, win_w / NATIVE_W);
        int scale_y = std::max(1, win_h / (NATIVE_H * 2));
        int int_scale = std::min(scale_x, scale_y);
        int off_x = (win_w - NATIVE_W * int_scale) / 2;
        int off_y = (win_h - (NATIVE_H * 2) * int_scale) / 2;

        int mx = (win_x - off_x) / int_scale;
        int my = (win_y - off_y) / (int_scale * 2);
        if (mx < 0 || mx >= NATIVE_W || my < 0 || my >= NATIVE_H) return;

        if (button == SDL_BUTTON_RIGHT || (!state_->top_menu_visible && my < 17)) {
            state_->top_menu_visible = !state_->top_menu_visible;
            state_->active_menu_dropdown = state_->top_menu_visible ? 0 : -1;
            return;
        }

        if (state_->show_help_modal) {
            if (hit(mx, my, 276, 206, 88, 16) || !hit(mx, my, 32, 34, 576, 196)) {
                state_->show_help_modal = false;
            }
            return;
        }

        if (state_->show_prefs_modal) {
            for (int i = 0; i < 4; ++i) {
                int ry = 86 + i * 20;
                if (hit(mx, my, 390, ry, 28, 16)) { state_->palette.colors[i].r = (state_->palette.colors[i].r + 32) & 0xFF; state_->save_prefs(); }
                if (hit(mx, my, 422, ry, 28, 16)) { state_->palette.colors[i].g = (state_->palette.colors[i].g + 32) & 0xFF; state_->save_prefs(); }
                if (hit(mx, my, 454, ry, 28, 16)) { state_->palette.colors[i].b = (state_->palette.colors[i].b + 32) & 0xFF; state_->save_prefs(); }
            }
            if (hit(mx, my, 132, 174, 132, 16)) {
                state_->spectrum_enabled = !state_->spectrum_enabled;
                state_->save_prefs();
            }
            if (hit(mx, my, 272, 174, 140, 16)) {
                state_->topaz_13_serif = !state_->topaz_13_serif;
                state_->save_prefs();
            }
            if (hit(mx, my, 420, 174, 88, 16)) {
                state_->save_prefs();
                state_->show_prefs_modal = false;
            }
            return;
        }

        if (state_->top_menu_visible) {
            if (my < 17) {
                for (int i = 0; i < 6; ++i) {
                    if (hit(mx, my, 4 + i * 96, 0, 92, 17)) {
                        state_->active_menu_dropdown = (state_->active_menu_dropdown == i) ? -1 : i;
                        return;
                    }
                }
                state_->top_menu_visible = false;
                state_->active_menu_dropdown = -1;
                return;
            }

            if (state_->active_menu_dropdown >= 0) {
                int dx = 4 + state_->active_menu_dropdown * 96;
                int dy = 17;
                int m = state_->active_menu_dropdown;
                int idx = (my - (dy + 2)) / 11;
                if (mx >= dx && mx < dx + 132 && my >= dy && idx >= 0) {
                    if (m == 0) {
                        if (idx == 0) {
                            std::string p = save_file_dialog("MED Project (*.med)\0*.med\0", "med");
                            if (!p.empty()) state_->save_project(p);
                        } else if (idx == 1) {
                            std::string p = save_file_dialog("ProTracker MOD (*.mod)\0*.mod\0", "mod");
                            if (!p.empty()) state_->save_project(p);
                        } else if (idx == 2) {
                            std::string p = save_file_dialog("FastTracker XM (*.xm)\0*.xm\0", "xm");
                            if (!p.empty()) state_->save_project(p);
                        } else if (idx == 3) {
                            std::string p = save_file_dialog("IF Project (*.if)\0*.if\0", "if");
                            if (!p.empty()) state_->save_project(p);
                        } else if (idx == 4) {
                            std::string p = open_file_dialog("Tracker Projects (*.med;*.mod;*.xm;*.if)\0*.med;*.mod;*.xm;*.if\0All Files\0*.*\0");
                            if (!p.empty()) state_->load_project(p);
                        } else if (idx == 5) {
                            std::string p = save_file_dialog("WAV Audio (*.wav)\0*.wav\0", "wav");
                            if (!p.empty()) audio_->export_master(p, false);
                        } else if (idx == 6) {
                            std::string p = save_file_dialog("MP3 Audio (*.mp3)\0*.mp3\0", "mp3");
                            if (!p.empty()) audio_->export_master(p, false);
                        } else if (idx == 7) {
                            state_->show_help_modal = true;
                        }
                    } else if (m == 1) {
                        if (idx == 0) state_->copy_selection();
                        else if (idx == 1) state_->paste_clipboard();
                        else if (idx == 2) state_->delete_action();
                        else if (idx == 3) state_->transpose_note_at_cursor(1);
                        else if (idx == 4) state_->transpose_note_at_cursor(-1);
                    } else if (m == 2) {
                        if (idx == 0) state_->new_block();
                        else if (idx == 1) state_->add_block_lines(1);
                        else if (idx == 2) state_->add_block_lines(-1);
                        else if (idx == 3) state_->add_block_lines(16);
                        else if (idx == 4) state_->blocks[state_->current_block].resize(64);
                    } else if (m == 3) {
                        if (idx == 0) state_->set_pos(state_->song_pos + 1);
                        else if (idx == 1) state_->set_pos(state_->song_pos - 1);
                        else if (idx == 2) state_->set_len(state_->song_len + 1);
                        else if (idx == 3) state_->set_len(state_->song_len - 1);
                    } else if (m == 4) {
                        if (idx == 0) state_->show_sample_editor = !state_->show_sample_editor;
                        else if (idx == 1) {
                            std::string p = open_file_dialog("Audio Samples (*.wav;*.aiff;*.aif;*.mp3)\0*.wav;*.aiff;*.aif;*.mp3\0All Files\0*.*\0");
                            if (!p.empty()) audio_->load_sample_file(state_->current_sample, p);
                        } else if (idx == 2) {
                            state_->current_sample = std::min(MAX_SAMPLES, state_->current_sample + 1);
                            audio_->audition_sample(state_->current_sample);
                        } else if (idx == 3) {
                            state_->current_sample = std::max(1, state_->current_sample - 1);
                            audio_->audition_sample(state_->current_sample);
                        }
                    } else if (m == 5) {
                        if (idx == 0) state_->show_prefs_modal = true;
                        else if (idx == 1) { state_->palette = ThemePalette{}; state_->save_prefs(); }
                        else if (idx == 2) { state_->spectrum_enabled = !state_->spectrum_enabled; state_->save_prefs(); }
                        else if (idx == 3) { state_->topaz_13_serif = !state_->topaz_13_serif; state_->save_prefs(); }
                    }
                    state_->active_menu_dropdown = -1;
                    state_->top_menu_visible = false;
                    return;
                }
            }
            state_->active_menu_dropdown = -1;
            state_->top_menu_visible = false;
            return;
        }

        if (hit(mx, my, 20, 20, 144, 12)) { audio_->play_song(); return; }
        if (hit(mx, my, 170, 20, 144, 12)) { audio_->play_block(); return; }
        if (hit(mx, my, 320, 20, 144, 12)) { audio_->stop_playing(); return; }
        if (hit(mx, my, 470, 20, 138, 11)) { audio_->continue_block(); return; }
        if (hit(mx, my, 470, 32, 138, 11)) { audio_->continue_song(); return; }
        if (hit(mx, my, 610, 20, 26, 23)) { state_->base_octave = (state_->base_octave == 1) ? 2 : 1; return; }

        if (hit(mx, my, 58, 36, 22, 16)) { state_->current_sample = std::min(MAX_SAMPLES, state_->current_sample + 1); return; }
        if (hit(mx, my, 58, 53, 22, 16)) { state_->current_sample = std::max(1, state_->current_sample - 1); return; }

        if (hit(mx, my, 82, 36, 24, 16)) { audio_->audition_sample(state_->current_sample); return; }
        if (hit(mx, my, 82, 53, 24, 16)) { state_->speed_ss = (state_->speed_ss % 16) + 1; return; }

        if (hit(mx, my, 108, 36, 24, 16)) { state_->set_pos(state_->song_pos + 1); return; }
        if (hit(mx, my, 108, 53, 24, 16)) { state_->set_pos(state_->song_pos - 1); return; }

        if (hit(mx, my, 134, 36, 30, 33)) { state_->new_block(); return; }
        if (hit(mx, my, 58, 70, 106, 11)) { state_->hw_filter = !state_->hw_filter; return; }

        if (hit(mx, my, 170, 48, 71, 15)) { state_->prev_block(); return; }
        if (hit(mx, my, 243, 48, 71, 15)) { state_->next_block(); return; }
        if (hit(mx, my, 170, 65, 71, 16)) { state_->first_block(); return; }
        if (hit(mx, my, 243, 65, 71, 16)) { state_->last_block(); return; }

        for (int ch = 0; ch < 4; ++ch) {
            if (hit(mx, my, 374 + ch * 22, 36, 18, 11)) {
                state_->channel_muted[ch] = !state_->channel_muted[ch];
                return;
            }
        }

        if (hit(mx, my, 320, 50, 144, 15)) { state_->edit_mode = !state_->edit_mode; return; }
        if (hit(mx, my, 320, 66, 144, 15)) { state_->edit_step = (state_->edit_step + 1) % 10; return; }

        if (hit(mx, my, 470, 47, 144, 12)) {
            std::string p = open_file_dialog("Audio Samples (*.wav;*.aiff;*.aif;*.mp3)\0*.wav;*.aiff;*.aif;*.mp3\0All Files\0*.*\0");
            if (!p.empty()) audio_->load_sample_file(state_->current_sample, p);
            return;
        }
        if (hit(mx, my, 616, 47, 20, 12)) { state_->show_sample_editor = !state_->show_sample_editor; return; }

        if (hit(mx, my, 470, 75, 82, 13)) {
            state_->current_sample = std::max(1, state_->current_sample - 1);
            audio_->audition_sample(state_->current_sample);
            return;
        }
        if (hit(mx, my, 554, 75, 82, 13)) {
            state_->current_sample = std::min(MAX_SAMPLES, state_->current_sample + 1);
            audio_->audition_sample(state_->current_sample);
            return;
        }

        if (hit(mx, my, 276, 84, 14, 11)) { state_->set_len(state_->song_len - 1); return; }
        if (hit(mx, my, 292, 84, 14, 11)) { state_->set_len(state_->song_len + 1); return; }
        if (hit(mx, my, 424, 84, 16, 11)) { state_->add_block_lines(-1); return; }
        if (hit(mx, my, 442, 84, 16, 11)) { state_->add_block_lines(1); return; }

        if (state_->show_sample_editor) {
            if (hit(mx, my, 14, 114, 612, 80)) {
                double rel = (double)(mx - 14) / 612.0;
                double norm = smp_ed_->get_view_offset() + rel / smp_ed_->get_zoom();
                smp_ed_->begin_selection(norm);
                return;
            }
            if (hit(mx, my, 14, 196, 20, 10)) { smp_ed_->pan_by(-0.15); return; }
            if (hit(mx, my, 606, 196, 20, 10)) { smp_ed_->pan_by(0.15); return; }
            if (hit(mx, my, 36, 196, 568, 10)) {
                double ratio = (double)(mx - 36) / 568.0;
                smp_ed_->set_view_offset(ratio);
                return;
            }

            for (int i = 0; i < 7; ++i) {
                if (hit(mx, my, 14 + i * 88, 210, 84, 16)) {
                    if (i == 0) smp_ed_->zoom_in();
                    else if (i == 1) smp_ed_->zoom_out();
                    else if (i == 2) smp_ed_->cut_from_right();
                    else if (i == 3) smp_ed_->copy_selection();
                    else if (i == 4) smp_ed_->paste_into_current();
                    else if (i == 5) smp_ed_->undo();
                    else if (i == 6) state_->show_sample_editor = false;
                    return;
                }
            }
            for (int i = 0; i < 8; ++i) {
                if (hit(mx, my, 14 + i * 77, 230, 73, 16)) {
                    Sample& smp = state_->samples[state_->current_sample];
                    if (i == 0) audio_->audition_sample(state_->current_sample);
                    else if (i == 1) smp_ed_->reverse();
                    else if (i == 2) smp_ed_->amplify(50);
                    else if (i == 3) smp_ed_->amplify(150);
                    else if (i == 4) smp_ed_->normalize();
                    else if (i == 5) smp_ed_->set_tune(smp.tune + 1);
                    else if (i == 6) smp_ed_->set_base_oct((smp.base_oct + 1) % 9);
                    else if (i == 7) smp_ed_->cycle_pan_left_to_right();
                    return;
                }
            }
        }
    }

    void handle_mouse_drag(int win_x, int win_y, int win_w, int win_h) {
        if (!state_->show_sample_editor) return;
        int scale_x = std::max(1, win_w / NATIVE_W);
        int scale_y = std::max(1, win_h / (NATIVE_H * 2));
        int int_scale = std::min(scale_x, scale_y);
        int off_x = (win_w - NATIVE_W * int_scale) / 2;
        int off_y = (win_h - (NATIVE_H * 2) * int_scale) / 2;
        int mx = (win_x - off_x) / int_scale;
        int my = (win_y - off_y) / (int_scale * 2);

        if (hit(mx, my, 14, 114, 612, 80)) {
            double rel = (double)(mx - 14) / 612.0;
            double norm = smp_ed_->get_view_offset() + rel / smp_ed_->get_zoom();
            smp_ed_->update_selection(norm);
        }
        if (hit(mx, my, 36, 196, 568, 10)) {
            double ratio = (double)(mx - 36) / 568.0;
            smp_ed_->set_view_offset(ratio);
        }
    }

private:
    TrackerState* state_;
    AudioEngine* audio_;
    SampleEditor* smp_ed_;

    SDL_Texture* framebuffer_ = nullptr;
    std::vector<uint32_t> pixels_;

    uint32_t get_rgba(uint8_t idx) const {
        const RGBColor& c = state_->palette.colors[idx & 0x03];
        return 0xFF000000u | ((uint32_t)c.r << 16) | ((uint32_t)c.g << 8) | (uint32_t)c.b;
    }

    void fill_rect(int x, int y, int w, int h, uint8_t color_idx) {
        uint32_t col = get_rgba(color_idx);
        int x0 = std::max(0, x);
        int y0 = std::max(0, y);
        int x1 = std::min(NATIVE_W, x + w);
        int y1 = std::min(NATIVE_H, y + h);
        for (int py = y0; py < y1; ++py) {
            for (int px = x0; px < x1; ++px) {
                pixels_[py * NATIVE_W + px] = col;
            }
        }
    }

    void draw_rect(int x, int y, int w, int h, uint8_t color_idx) {
        fill_rect(x, y, w, 1, color_idx);
        fill_rect(x, y + h - 1, w, 1, color_idx);
        fill_rect(x, y, 1, h, color_idx);
        fill_rect(x + w - 1, y, 1, h, color_idx);
    }

    void draw_bevel_box(int x, int y, int w, int h, bool pressed = false, uint8_t fill_idx = 0) {
        fill_rect(x, y, w, h, fill_idx);
        uint8_t top_left = pressed ? 1 : 2;
        uint8_t bot_right = pressed ? 2 : 1;
        fill_rect(x, y, w, 1, top_left);
        fill_rect(x, y, 1, h, top_left);
        fill_rect(x, y + h - 1, w, 1, bot_right);
        fill_rect(x + w - 1, y, 1, h, bot_right);
    }

    void draw_char(int x, int y, char c, uint8_t fg_idx, int scale_x = 1, int scale_y = 1) {
        uint8_t uc = static_cast<uint8_t>(c);
        int glyph = (uc >= 32 && uc <= 127) ? (uc - 32) : 0;
        const uint8_t (*font_tbl)[8] = state_->topaz_13_serif ? TOPAZ8_FONT : TOPAZ8_20_FONT;
        for (int row = 0; row < 8; ++row) {
            uint8_t bits = font_tbl[glyph][row];
            for (int col = 0; col < 8; ++col) {
                if (bits & (0x80 >> col)) {
                    fill_rect(x + col * scale_x, y + row * scale_y, scale_x, scale_y, fg_idx);
                }
            }
        }
    }

    void draw_text(int x, int y, const std::string& text, uint8_t fg_idx, int scale_x = 1, int scale_y = 1) {
        int cx = x;
        for (char c : text) {
            draw_char(cx, y, c, fg_idx, scale_x, scale_y);
            cx += 8 * scale_x;
        }
    }

    void draw_text_centered(int x, int y, int w, int h, const std::string& text, uint8_t fg_idx, int scale_x = 1, int scale_y = 1) {
        int tw = (int)text.size() * 8 * scale_x;
        int th = 8 * scale_y;
        int tx = x + (w - tw) / 2;
        int ty = y + (h - th) / 2;
        draw_text(tx, ty, text, fg_idx, scale_x, scale_y);
    }

    bool hit(int mx, int my, int x, int y, int w, int h) const {
        return mx >= x && mx < x + w && my >= y && my < y + h;
    }

    void draw_icon_up_arrow(int x, int y) {
        fill_rect(x + 10, y + 3, 2, 10, 1);
        fill_rect(x + 8, y + 5, 6, 1, 1);
        fill_rect(x + 6, y + 7, 10, 1, 1);
    }

    void draw_icon_down_arrow(int x, int y) {
        fill_rect(x + 10, y + 3, 2, 10, 1);
        fill_rect(x + 6, y + 8, 10, 1, 1);
        fill_rect(x + 8, y + 10, 6, 1, 1);
    }

    void draw_icon_note(int x, int y) {
        fill_rect(x + 4, y + 4, 7, 7, 2);
        fill_rect(x + 13, y + 4, 2, 8, 1);
        fill_rect(x + 15, y + 4, 3, 2, 1);
        fill_rect(x + 11, y + 10, 4, 3, 1);
    }

    void draw_icon_zz_rhythm(int x, int y) {
        draw_text(x + 4, y + 2, "zz", 1, 1, 1);
        fill_rect(x + 4, y + 10, 15, 3, 1);
        fill_rect(x + 6, y + 11, 2, 1, 2);
        fill_rect(x + 10, y + 11, 2, 1, 2);
        fill_rect(x + 14, y + 11, 2, 1, 2);
    }

    void draw_icon_plus(int x, int y) {
        fill_rect(x + 11, y + 3, 2, 10, 1);
        fill_rect(x + 6, y + 7, 12, 2, 1);
    }

    void draw_icon_minus(int x, int y) {
        fill_rect(x + 6, y + 7, 12, 2, 1);
    }

    void draw_icon_down_small(int x, int y) {
        fill_rect(x + 3, y + 2, 2, 7, 1);
        fill_rect(x + 1, y + 6, 6, 1, 1);
        fill_rect(x + 2, y + 7, 4, 1, 1);
    }

    void draw_top_title_bar() {
        fill_rect(0, 0, NATIVE_W, 17, 1);
        fill_rect(12, 2, 84, 13, 0);
        draw_rect(12, 2, 84, 13, 2);
        draw_text(18, 2, "DEC", 2, 3, 2);
        draw_text(104, 6, "-editor", 2, 1, 1);
        draw_text(228, 4, "\x7F" "1989", 2, 2, 1);
        draw_text(340, 5, "DEC-editor", 2, 2, 1);
        draw_text(520, 4, "V1.12", 2, 2, 1);
        fill_rect(0, 17, NATIVE_W, 1, 2);
    }

    void draw_hidden_right_click_menu() {
        fill_rect(0, 0, NATIVE_W, 17, 2);
        draw_rect(0, 0, NATIVE_W, 17, 1);
        const char* items[6] = {"Project", "Edit", "Block", "Song", "Sample", "Prefs"};
        for (int i = 0; i < 6; ++i) {
            int bx = 8 + i * 96;
            if (state_->active_menu_dropdown == i) {
                fill_rect(bx - 4, 1, 88, 15, 1);
                draw_text(bx, 4, items[i], 2, 1, 1);
            } else {
                draw_text(bx, 4, items[i], 1, 1, 1);
            }
        }

        if (state_->active_menu_dropdown >= 0) {
            int dx = 4 + state_->active_menu_dropdown * 96;
            int dy = 17;
            std::vector<std::string> sub;
            if (state_->active_menu_dropdown == 0) {
                sub = {"Save .MED", "Save .MOD", "Save .XM", "Save .IF", "Load Project", "Export .WAV", "Export .MP3", "Help"};
            } else if (state_->active_menu_dropdown == 1) {
                sub = {"Copy (Ins)", "Paste (Home)", "Delete (Del)", "Transp +1", "Transp -1"};
            } else if (state_->active_menu_dropdown == 2) {
                sub = {"New Block", "Lines +1", "Lines -1", "Lines +16", "Reset 64"};
            } else if (state_->active_menu_dropdown == 3) {
                sub = {"POS +1", "POS -1", "LEN +1", "LEN -1"};
            } else if (state_->active_menu_dropdown == 4) {
                sub = {"Sample Editor", "Load Sample", "Next Sample", "Prev Sample"};
            } else if (state_->active_menu_dropdown == 5) {
                sub = {
                    "Color Theme",
                    "Reset Colors",
                    state_->spectrum_enabled ? "SPECTRUM: ON" : "SPECTRUM: OFF",
                    state_->topaz_13_serif ? "Font: Topaz 1.3" : "Font: Topaz 2.0"
                };
            }
            int box_h = (int)sub.size() * 11 + 4;
            fill_rect(dx, dy, 132, box_h, 2);
            draw_rect(dx, dy, 132, box_h, 1);
            for (size_t k = 0; k < sub.size(); ++k) {
                draw_text(dx + 6, dy + 3 + (int)k * 11, sub[k], 1, 1, 1);
            }
        }
    }

    void draw_control_panel() {
        fill_rect(0, 18, NATIVE_W, 80, 0);

        draw_bevel_box(20, 20, 144, 12, state_->play_mode == PlayMode::PLAY_SONG);
        draw_text_centered(20, 20, 144, 12, "PLAY SONG", 1);

        draw_bevel_box(170, 20, 144, 12, state_->play_mode == PlayMode::PLAY_BLOCK);
        draw_text_centered(170, 20, 144, 12, "PLAY BLOCK", 1);

        draw_bevel_box(320, 20, 144, 12, false);
        draw_text_centered(320, 20, 144, 12, "STOP PLAYING", 1);

        draw_bevel_box(470, 20, 138, 11, false);
        draw_text_centered(470, 20, 138, 11, "CONTINUE BLOCK", 1);

        draw_bevel_box(470, 32, 138, 11, false);
        draw_text_centered(470, 32, 138, 11, "CONTINUE SONG", 1);

        draw_bevel_box(610, 20, 26, 23, false);
        draw_text(611, 22, "OCT", 1);
        draw_text(611, 32, state_->base_octave == 1 ? "1 2" : "2 3", 1);

        draw_bevel_box(20, 36, 36, 33, false);
        fill_rect(21, 51, 34, 12, 1);
        char smp_num[8];
        std::snprintf(smp_num, sizeof(smp_num), "%d", state_->current_sample);
        draw_text(38, 53, smp_num, 2);

        draw_bevel_box(58, 36, 22, 16, false);
        draw_icon_up_arrow(58, 36);
        draw_bevel_box(58, 53, 22, 16, false);
        draw_icon_down_arrow(58, 53);

        draw_bevel_box(82, 36, 24, 16, false);
        draw_icon_note(82, 36);
        draw_bevel_box(82, 53, 24, 16, false);
        draw_icon_zz_rhythm(82, 53);

        draw_bevel_box(108, 36, 24, 16, false);
        draw_icon_plus(108, 36);
        draw_bevel_box(108, 53, 24, 16, false);
        draw_icon_minus(108, 53);

        draw_bevel_box(134, 36, 30, 33, false);
        draw_text(137, 43, "NEW", 1);
        draw_text(135, 54, "BLCK", 1);

        fill_rect(58, 71, 106, 11, state_->hw_filter ? 3 : 1);
        draw_text_centered(58, 71, 106, 11, "FILTER", 2);

        draw_bevel_box(170, 36, 144, 11, false);
        draw_text_centered(170, 36, 144, 11, "MOVE TO:", 1);

        draw_bevel_box(170, 49, 71, 15, false);
        draw_text_centered(170, 49, 71, 15, "PREVIOUS", 1);
        draw_bevel_box(243, 49, 71, 15, false);
        draw_text_centered(243, 49, 71, 15, "NEXT", 1);

        draw_bevel_box(170, 66, 71, 16, false);
        draw_text_centered(170, 66, 71, 16, "FIRST", 1);
        draw_bevel_box(243, 66, 71, 16, false);
        draw_text_centered(243, 66, 71, 16, "LAST", 1);

        draw_text(322, 38, "CHNLS:", 1);
        for (int ch = 0; ch < 4; ++ch) {
            int bx = 374 + ch * 22;
            bool active_ch = !state_->channel_muted[ch];
            fill_rect(bx, 36, 18, 11, active_ch ? 1 : 0);
            draw_rect(bx, 36, 18, 11, 2);
            char cstr[4];
            std::snprintf(cstr, sizeof(cstr), "%d", ch + 1);
            draw_text_centered(bx, 36, 18, 11, cstr, active_ch ? 2 : 1);
        }

        draw_bevel_box(320, 50, 144, 15, state_->edit_mode);
        draw_text_centered(320, 50, 144, 15, "EDIT", 1, 2, 1);

        draw_bevel_box(320, 66, 144, 15, false);
        char sp_buf[16];
        std::snprintf(sp_buf, sizeof(sp_buf), "%d*space", state_->edit_step);
        draw_text_centered(320, 66, 144, 15, sp_buf, 1);

        draw_bevel_box(470, 47, 144, 12, false);
        draw_icon_down_small(474, 48);
        draw_text_centered(470, 47, 144, 12, "LOAD SAMPLE", 1);
        draw_icon_down_small(604, 48);

        draw_bevel_box(616, 47, 20, 12, state_->show_sample_editor);
        draw_text_centered(616, 47, 20, 12, "S", 1);

        fill_rect(470, 61, 166, 11, 1);
        draw_rect(470, 61, 166, 11, 2);
        std::string sname = state_->samples[state_->current_sample].name;
        if (sname.size() > 19) sname = sname.substr(0, 19);
        draw_text(474, 62, sname, 2);

        draw_bevel_box(470, 75, 82, 13, false);
        draw_text_centered(470, 75, 82, 13, "PREVIOUS", 1);
        draw_bevel_box(554, 75, 82, 13, false);
        draw_text_centered(554, 75, 82, 13, "NEXT", 1);

        draw_bevel_box(12, 83, 452, 14, false);
        char status_line[96];
        std::snprintf(status_line, sizeof(status_line),
                      "N:%02d/%02d B:%02d/%02d S:%d",
                      state_->song_pos + 1, state_->song_len,
                      state_->current_block, (int)state_->blocks.size() - 1,
                      state_->speed_ss);
        draw_text(22, 86, status_line, 1, 1, 1);

        draw_bevel_box(276, 84, 14, 11, false); draw_text_centered(276, 84, 14, 11, "-", 1);
        draw_bevel_box(292, 84, 14, 11, false); draw_text_centered(292, 84, 14, 11, "+", 1);

        char blk_len_str[24];
        std::snprintf(blk_len_str, sizeof(blk_len_str), "BLKLEN:%03d", state_->blocks[state_->current_block].num_lines);
        draw_text(334, 86, blk_len_str, 1, 1, 1);
        draw_bevel_box(424, 84, 16, 11, false); draw_text_centered(424, 84, 16, 11, "-", 1);
        draw_bevel_box(442, 84, 16, 11, false); draw_text_centered(442, 84, 16, 11, "+", 1);
    }

    void draw_octamed4_spectrum() {
        const Block& cur_blk = state_->blocks[state_->current_block];
        constexpr int NUM_BANDS = 32;
        int area_x = 18;
        int area_w = NATIVE_W - 36;
        int base_y = 148;
        int max_h = 42;
        int band_w = (area_w / NUM_BANDS) - 2;

        for (int b = 0; b < NUM_BANDS; ++b) {
            int ch = (b * MAX_CHANNELS) / NUM_BANDS;
            const Cell& c = cur_blk.lines[state_->current_line][ch];
            int prev_idx = (state_->current_line - (b % 4) + cur_blk.num_lines) % cur_blk.num_lines;
            const Cell& pc = cur_blk.lines[prev_idx][ch];

            int energy = 0;
            if (!state_->channel_muted[ch]) {
                if (c.note > 0 && state_->play_mode != PlayMode::STOPPED) {
                    int pitch_boost = ((c.note + b * 3) % 12) * 3;
                    energy = std::clamp((int)(c.volume * 38 / 64) + pitch_boost, 6, max_h);
                } else if (pc.note > 0 && state_->play_mode != PlayMode::STOPPED) {
                    energy = std::clamp((int)(pc.volume * 20 / 64) - (b % 6) * 2, 3, 28);
                }
            }

            int bx = area_x + b * (area_w / NUM_BANDS);
            int seg_step = 4;
            for (int y = 0; y < energy; y += seg_step) {
                int sy = base_y - y - 2;
                uint8_t col = (y + seg_step >= energy) ? 2 : ((y > max_h / 2) ? 0 : 3);
                fill_rect(bx, sy, band_w, 2, col);
            }
        }
    }

    void draw_tracker_grid() {
        fill_rect(8, 98, NATIVE_W - 16, 56, 1);
        draw_rect(8, 98, NATIVE_W - 16, 56, 2);

        if (state_->spectrum_enabled) {
            draw_octamed4_spectrum();
        }

        fill_rect(8, 156, NATIVE_W - 16, 96, 1);
        draw_rect(8, 156, NATIVE_W - 16, 96, 2);

        fill_rect(9, 157, NATIVE_W - 18, 10, 0);
        draw_text(14, 158, "00", 1, 2, 1);
        for (int ch = 0; ch < MAX_CHANNELS; ++ch) {
            int ch_x = 68 + ch * 142;
            if (ch == 0) {
                draw_rect(ch_x - 3, 157, 54, 10, 1);
            }
            draw_text(ch_x, 158, "---", 1, 2, 1);
            draw_text(ch_x + 60, 158, "0000", 1, 2, 1);
        }

        const Block& blk = state_->blocks[state_->current_block];
        int visible_rows = 7;
        int start_line = 0;
        if (state_->current_line >= visible_rows) {
            start_line = std::min(state_->current_line - visible_rows + 1,
                                  std::max(0, blk.num_lines - visible_rows));
        }

        for (int r = 0; r < visible_rows; ++r) {
            int line_idx = start_line + r;
            if (line_idx >= blk.num_lines) break;

            int ry = 169 + r * 11;
            bool is_current_row = (line_idx == state_->current_line);

            if (is_current_row) {
                fill_rect(9, ry - 1, NATIVE_W - 18, 10, 0);
            }

            char lbuf[8];
            std::snprintf(lbuf, sizeof(lbuf), "%02d", std::clamp(line_idx, 0, 999));
            draw_text(14, ry, lbuf, 2, 2, 1);

            for (int ch = 0; ch < MAX_CHANNELS; ++ch) {
                int ch_x = 68 + ch * 142;
                const Cell& cell = blk.lines[line_idx][ch];

                bool in_sel = false;
                if (state_->sel_active && state_->sel_channel == ch) {
                    int sa = std::min(state_->sel_start_line, state_->sel_end_line);
                    int sb = std::max(state_->sel_start_line, state_->sel_end_line);
                    if (line_idx >= sa && line_idx <= sb) in_sel = true;
                }

                if (in_sel) {
                    fill_rect(ch_x - 2, ry - 1, 132, 10, 3);
                }

                std::string nstr = TrackerState::note_to_string(cell.note);
                std::string vstr = TrackerState::cell_vol_to_string(cell);
                std::string fstr = TrackerState::cell_fx_to_string(cell);

                if (is_current_row && state_->cursor_channel == ch && state_->cursor_col == 0) {
                    draw_rect(ch_x - 3, ry - 1, 54, 10, 1);
                }
                draw_text(ch_x, ry, nstr, 2, 2, 1);

                int vx = ch_x + 60;
                int fx = ch_x + 92;
                if (is_current_row && state_->cursor_channel == ch && state_->cursor_col == 1) {
                    draw_rect(vx - 2, ry - 1, 34, 10, 1);
                }
                draw_text(vx, ry, vstr, 2, 2, 1);

                if (is_current_row && state_->cursor_channel == ch && state_->cursor_col == 2) {
                    draw_rect(fx - 2, ry - 1, 34, 10, 1);
                }
                draw_text(fx, ry, fstr, 2, 2, 1);
            }
        }
    }

    static std::string pan_to_label(int8_t pan) {
        if (pan <= -48) return "L64";
        if (pan < 0) {
            char b[16];
            std::snprintf(b, sizeof(b), "L%02d", -pan);
            return std::string(b);
        }
        if (pan == 0) return "CTR";
        if (pan >= 48) return "R64";
        char b[16];
        std::snprintf(b, sizeof(b), "R%02d", pan);
        return std::string(b);
    }

    void draw_sample_editor_overlay() {
        fill_rect(8, 98, NATIVE_W - 16, 154, 0);
        draw_rect(8, 98, NATIVE_W - 16, 154, 2);

        Sample& smp = state_->samples[state_->current_sample];
        std::string pan_str = pan_to_label(smp.pan);
        char hdr[112];
        std::snprintf(hdr, sizeof(hdr), "SAMPLE ED [%02d]: %s | LEN:%zu | OCT:C%d | TUNE:%+d | PAN:%s",
                      state_->current_sample, smp.name.c_str(), smp.data.size(),
                      smp.base_oct, smp.tune, pan_str.c_str());
        draw_text(14, 102, hdr, 1);

        int wx = 14, wy = 114, ww = 612, wh = 80;
        fill_rect(wx, wy, ww, wh, 1);
        draw_rect(wx, wy, ww, wh, 2);
        fill_rect(wx + 1, wy + wh / 2, ww - 2, 1, 3);

        double zoom = smp_ed_->get_zoom();
        double v_off = smp_ed_->get_view_offset();

        if (!smp.data.empty()) {
            size_t total = smp.data.size();
            size_t start_idx = (size_t)(v_off * total);
            size_t vis_count = std::max((size_t)1, (size_t)(total / zoom));

            for (int x = 0; x < ww - 2; ++x) {
                size_t idx = start_idx + (size_t)((double)x / (ww - 2) * vis_count);
                if (idx >= total) break;
                double norm = (double)idx / total;
                bool selected = smp_ed_->has_selection() &&
                                norm >= smp_ed_->sel_start_norm() &&
                                norm <= smp_ed_->sel_end_norm();
                if (selected) fill_rect(wx + 1 + x, wy + 1, 1, wh - 2, 3);
                int amp_y = (int)((smp.data[idx] / 32768.0) * (wh / 2 - 4));
                int y0 = wy + wh / 2;
                int y1 = y0 - amp_y;
                if (y1 < y0) std::swap(y0, y1);
                fill_rect(wx + 1 + x, y0, 1, std::max(1, y1 - y0), 2);
            }
        }

        draw_bevel_box(14, 196, 20, 10, false);
        draw_text_centered(14, 196, 20, 10, "<", 1);

        fill_rect(36, 196, 568, 10, 1);
        draw_rect(36, 196, 568, 10, 2);
        int thumb_w = std::max(18, (int)(564.0 / zoom));
        int thumb_x = 38 + (int)(v_off * (564 - thumb_w));
        draw_bevel_box(thumb_x, 197, thumb_w, 8, false, 0);

        draw_bevel_box(606, 196, 20, 10, false);
        draw_text_centered(606, 196, 20, 10, ">", 1);

        const char* btns1[7] = {"ZOOM+", "ZOOM-", "CUT-R", "COPY", "PASTE", "UNDO", "CLOSE"};
        for (int i = 0; i < 7; ++i) {
            int bx = 14 + i * 88;
            draw_bevel_box(bx, 210, 84, 16, false);
            draw_text_centered(bx, 210, 84, 16, btns1[i], 1);
        }

        std::string pan_btn = "PAN:" + pan_str;
        const char* btns2[8] = {"PLAY", "REV", "AMP 50%", "AMP 150", "NORM", "TUNE+", "OCT+", pan_btn.c_str()};
        for (int i = 0; i < 8; ++i) {
            int bx = 14 + i * 77;
            draw_bevel_box(bx, 230, 73, 16, false);
            draw_text_centered(bx, 230, 73, 16, btns2[i], 1);
        }
    }

    void draw_prefs_overlay() {
        fill_rect(120, 56, 400, 144, 0);
        draw_rect(120, 56, 400, 144, 2);
        fill_rect(121, 57, 398, 12, 3);
        draw_text(132, 59, "PREFS: PALETTE, SPECTRUM & TOPAZ 8", 2);

        for (int i = 0; i < 4; ++i) {
            int ry = 86 + i * 20;
            fill_rect(132, ry, 24, 16, (uint8_t)i);
            draw_rect(132, ry, 24, 16, 1);
            char cinfo[64];
            std::snprintf(cinfo, sizeof(cinfo), "REG %d: R=%03d G=%03d B=%03d",
                          i, state_->palette.colors[i].r,
                          state_->palette.colors[i].g,
                          state_->palette.colors[i].b);
            draw_text(164, ry + 4, cinfo, 1);

            draw_bevel_box(390, ry, 28, 16, false); draw_text_centered(390, ry, 28, 16, "R+", 1);
            draw_bevel_box(422, ry, 28, 16, false); draw_text_centered(422, ry, 28, 16, "G+", 1);
            draw_bevel_box(454, ry, 28, 16, false); draw_text_centered(454, ry, 28, 16, "B+", 1);
        }

        draw_bevel_box(132, 174, 132, 16, state_->spectrum_enabled);
        draw_text_centered(132, 174, 132, 16, state_->spectrum_enabled ? "SPECTRUM: ON" : "SPECTRUM: OFF", 1);

        draw_bevel_box(272, 174, 140, 16, !state_->topaz_13_serif);
        draw_text_centered(272, 174, 140, 16, state_->topaz_13_serif ? "TOPAZ 1.3" : "TOPAZ 2.0+", 1);

        draw_bevel_box(420, 174, 88, 16, false);
        draw_text_centered(420, 174, 88, 16, "DONE", 1);
    }

    void draw_help_overlay() {
        fill_rect(32, 34, 576, 196, 0);
        draw_rect(32, 34, 576, 196, 2);
        fill_rect(33, 35, 574, 12, 3);
        draw_text(40, 37, "DEC-editor (c)1989 V1.12 - QUICK GUIDE & SHORTCUTS", 2);

        draw_text(42, 52, "1. GETTING STARTED:", 1);
        draw_text(42, 63, "- Load a sample with LOAD SAMPLE or use default Synth 01.", 1);
        draw_text(42, 74, "- Enable EDIT (or press ESC) and play notes (Z-M / Q-I).", 1);
        draw_text(42, 85, "- Click PLAY BLOCK or PLAY SONG to listen; RMB opens menu.", 1);

        draw_text(42, 100, "2. KEYBOARD SHORTCUTS:", 1);
        draw_text(42, 112, "ESC        : Toggle EDIT mode          SPACE : Stop playback", 1);
        draw_text(42, 123, "ARROWS     : Move cursor in grid       TAB   : Next channel", 1);
        draw_text(42, 134, "CTRL+0..9  : Set edit step size        DEL   : Clear cell", 1);
        draw_text(42, 145, "SHIFT+UP/DN: Select pattern rows       INS/HOME: Copy / Paste", 1);
        draw_text(42, 156, "SHIFT+1/2  : Transpose +/-1 semitone   CTRL+Z: Undo Sample Ed.", 1);
        draw_text(42, 167, "PGUP/PGDN  : Jump top / bottom         RMB   : Top Menu / Help", 1);
        draw_text(42, 181, "TIP: Use PAN in Sample Editor to sweep audio Left to Right.", 1);

        draw_bevel_box(276, 206, 88, 16, false);
        draw_text_centered(276, 206, 88, 16, "CLOSE", 1);
    }
};

// ============================================================================
// 7. MAIN ENTRYPOINT & TRACKER KEYBOARD INPUT (44100 HZ / BUFFER 1024)
// ============================================================================
static int key_to_note_offset(SDL_Keycode sym) {
    switch (sym) {
        case SDLK_z: return 0;  case SDLK_s: return 1;  case SDLK_x: return 2;
        case SDLK_d: return 3;  case SDLK_c: return 4;  case SDLK_v: return 5;
        case SDLK_g: return 6;  case SDLK_b: return 7;  case SDLK_h: return 8;
        case SDLK_n: return 9;  case SDLK_j: return 10; case SDLK_m: return 11;
        case SDLK_q: return 12; case SDLK_2: return 13; case SDLK_w: return 14;
        case SDLK_3: return 15; case SDLK_e: return 16; case SDLK_r: return 17;
        case SDLK_5: return 18; case SDLK_t: return 19; case SDLK_6: return 20;
        case SDLK_y: return 21; case SDLK_7: return 22; case SDLK_u: return 23;
        case SDLK_i: return 24;
        default: return -1;
    }
}

static int key_to_hex_digit(SDL_Keycode sym) {
    if (sym >= SDLK_0 && sym <= SDLK_9) return sym - SDLK_0;
    if (sym >= SDLK_a && sym <= SDLK_f) return 10 + (sym - SDLK_a);
    return -1;
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "DEC-editor (c)1989 V1.12",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        640, 512,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );
    if (!window) {
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (!renderer) {
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    TrackerState state;
    if (argc > 1) {
        state.load_project(argv[1]);
    }

    AudioEngine audio(&state);
    audio.init();

    SampleEditor smp_editor(&state);
    UIRenderer ui(&state, &audio, &smp_editor);
    ui.init(renderer);

    bool running = true;
    bool mouse_down = false;
    SDL_Event ev;

    while (running) {
        int win_w = 640, win_h = 512;
        SDL_GetWindowSize(window, &win_w, &win_h);

        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                running = false;
            } else if (ev.type == SDL_MOUSEBUTTONDOWN) {
                if (ev.button.button == SDL_BUTTON_LEFT) mouse_down = true;
                ui.handle_mouse_click(ev.button.x, ev.button.y, ev.button.button, win_w, win_h);
            } else if (ev.type == SDL_MOUSEBUTTONUP) {
                if (ev.button.button == SDL_BUTTON_LEFT) mouse_down = false;
            } else if (ev.type == SDL_MOUSEMOTION && mouse_down) {
                ui.handle_mouse_drag(ev.motion.x, ev.motion.y, win_w, win_h);
            } else if (ev.type == SDL_KEYDOWN) {
                SDL_Keycode sym = ev.key.keysym.sym;
                Uint16 mod = ev.key.keysym.mod;
                bool shift = (mod & KMOD_SHIFT) != 0;
                bool ctrl  = (mod & KMOD_CTRL) != 0;

                if (sym == SDLK_ESCAPE) {
                    state.edit_mode = !state.edit_mode;
                } else if (sym == SDLK_SPACE) {
                    audio.stop_playing();
                } else if (ctrl && sym == SDLK_z) {
                    smp_editor.undo();
                } else if (ctrl && sym >= SDLK_0 && sym <= SDLK_9) {
                    state.edit_step = sym - SDLK_0;
                } else if (shift && sym == SDLK_1) {
                    state.transpose_note_at_cursor(1);
                } else if (shift && sym == SDLK_2) {
                    state.transpose_note_at_cursor(-1);
                } else if (shift && sym == SDLK_UP) {
                    state.select_vertical(-1);
                } else if (shift && sym == SDLK_DOWN) {
                    state.select_vertical(1);
                } else if (sym == SDLK_INSERT) {
                    state.copy_selection();
                } else if (sym == SDLK_HOME) {
                    state.paste_clipboard();
                } else if (sym == SDLK_DELETE) {
                    state.delete_action();
                } else if (sym == SDLK_UP) {
                    state.move_cursor_up();
                } else if (sym == SDLK_DOWN) {
                    state.move_cursor_down();
                } else if (sym == SDLK_LEFT) {
                    state.move_cursor_left();
                } else if (sym == SDLK_RIGHT) {
                    state.move_cursor_right();
                } else if (sym == SDLK_PAGEUP) {
                    state.page_up();
                } else if (sym == SDLK_PAGEDOWN) {
                    state.page_down();
                } else if (sym == SDLK_TAB) {
                    state.tab_next_channel(shift);
                } else if (state.cursor_col == 0) {
                    int n_off = key_to_note_offset(sym);
                    if (n_off >= 0) {
                        uint8_t note = (uint8_t)std::clamp(state.base_octave * 12 + n_off + 1, 1, 96);
                        audio.trigger_note(state.cursor_channel, note, state.current_sample);
                        if (state.edit_mode) {
                            Block& blk = state.blocks[state.current_block];
                            Cell& c = blk.lines[state.current_line][state.cursor_channel];
                            c.note = note;
                            c.sample = (uint8_t)state.current_sample;
                            c.has_volume = true;
                            c.volume = state.samples[state.current_sample].default_vol;
                            state.current_line = (state.current_line + state.edit_step) % blk.num_lines;
                        }
                    }
                } else if (state.cursor_col == 1 && state.edit_mode) {
                    if (sym >= SDLK_0 && sym <= SDLK_9) {
                        int d = sym - SDLK_0;
                        Block& blk = state.blocks[state.current_block];
                        Cell& c = blk.lines[state.current_line][state.cursor_channel];
                        int new_vol = ((c.volume % 10) * 10) + d;
                        c.volume = (uint8_t)std::clamp(new_vol, 0, 64);
                        c.has_volume = true;
                    }
                } else if (state.cursor_col == 2 && state.edit_mode) {
                    int hex = key_to_hex_digit(sym);
                    if (hex >= 0) {
                        Block& blk = state.blocks[state.current_block];
                        Cell& c = blk.lines[state.current_line][state.cursor_channel];
                        uint8_t fx_byte = ((c.fx_cmd & 0x0F) << 4) | (c.fx_param & 0x0F);
                        fx_byte = (uint8_t)((fx_byte << 4) | (hex & 0x0F));
                        c.fx_cmd = (fx_byte >> 4) & 0x0F;
                        c.fx_param = fx_byte & 0x0F;
                    }
                }
            }
        }

        ui.render(renderer, win_w, win_h);
        SDL_Delay(16);
    }

    audio.shutdown();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
