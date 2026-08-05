#ifndef TREE_GLOBALS_H
#define TREE_GLOBALS_H

#include <iostream>
#include <iomanip>

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_SELECT 115
#define KEY_DELETE 100
#define KEY_EDIT 101
#define KEY_OVERRIDE 111
#define KEY_EXIT 113
#define KEY_ADD_FOLDER 110
#define KEY_ADD_FILE 102

using namespace std;

enum color { 
    DARKBLUE = 1, DARKGREEN, DARKTEAL, 
    DARKRED, DARKPINK, DARKYELLOW, 
    GRAY, DARKGRAY, BLUE, 
    GREEN, TEAL, RED, 
    PINK, YELLOW, WHITE 
};

#ifdef _WIN32
#include <windows.h>
struct setColor {
   color _c;
   HANDLE _console_handle;

    setColor(color c, HANDLE console_handle)
        : _c(c), _console_handle(console_handle) { 
    }
};

inline basic_ostream<char> &operator<<(basic_ostream<char> &s, const setColor &ref) {
    if (ref._console_handle) {
        SetConsoleTextAttribute(ref._console_handle, ref._c);
    }
    return s;
}
#else
struct setColor {
    color _c;
    setColor(color c, void* = nullptr) : _c(c) {}
};

inline basic_ostream<char> &operator<<(basic_ostream<char> &s, const setColor &ref) {
    switch (ref._c) {
        case DARKBLUE:  s << "\x1b[34m"; break;
        case DARKGREEN: s << "\x1b[32m"; break;
        case DARKTEAL:  s << "\x1b[36m"; break;
        case DARKRED:   s << "\x1b[31m"; break;
        case DARKPINK:  s << "\x1b[35m"; break;
        case DARKYELLOW:s << "\x1b[33m"; break;
        case GRAY:      s << "\x1b[90m"; break;
        case DARKGRAY:  s << "\x1b[90m"; break;
        case BLUE:      s << "\x1b[94m"; break;
        case GREEN:     s << "\x1b[92m"; break;
        case TEAL:      s << "\x1b[96m"; break;
        case RED:       s << "\x1b[91m"; break;
        case PINK:      s << "\x1b[95m"; break;
        case YELLOW:    s << "\x1b[93m"; break;
        case WHITE:     s << "\x1b[97m"; break;
        default:        s << "\x1b[0m";  break;
    }
    return s;
}
#endif

#endif

