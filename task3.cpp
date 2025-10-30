#include <cstring>
#include <cctype>
#include "task3.h"

const int MAX_BUFFER = 1000;

static void findShortestWord(const char* s, int& start, int& len) {
    start = -1;
    len = MAX_BUFFER;
    int i = 0;

    while (s[i]) {
        while (s[i] && std::isspace(static_cast<unsigned char>(s[i]))) i++;
        if (!s[i]) break;

        int ws = i, wl = 0;
        while (s[i] && !std::isspace(static_cast<unsigned char>(s[i]))) {
            wl++; i++;
        }
        if (wl < len) {
            len = wl;
            start = ws;
        }
    }
}

void processString(char* str) {
    int wordStart, wordLen;
    findShortestWord(str, wordStart, wordLen);

    if (wordStart == -1) return;

    int origLen = std::strlen(str);
    if (origLen + 2 * wordLen >= MAX_BUFFER) return;

    // В конец
    for (int i = 0; i < wordLen; i++)
        str[origLen + i] = str[wordStart + i];
    str[origLen + wordLen] = '\0';

    // В начало
    int curLen = origLen + wordLen;
    for (int i = curLen; i >= 0; i--)
        str[i + wordLen] = str[i];
    for (int i = 0; i < wordLen; i++)
        str[i] = str[wordStart + wordLen + i];
}