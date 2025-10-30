#include <cstring>
#include <cctype>
#include "task2.h"

const int MAX_BUFFER = 1000;

static void findShortestWord(const char* s, int& start, int& len) {
    start = -1;
    len = MAX_BUFFER;
    const char* p = s;

    while (*p) {
        while (*p && std::isspace(static_cast<unsigned char>(*p))) p++;
        if (!*p) break;

        const char* wordBegin = p;
        int wordLen = 0;
        while (*p && !std::isspace(static_cast<unsigned char>(*p))) {
            wordLen++;
            p++;
        }

        if (wordLen < len) {
            len = wordLen;
            start = static_cast<int>(wordBegin - s);
        }
    }
}

void processCString(char* str) {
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