#include <cstring>
#include <cctype>
#include "task1.h"

const int MAX_BUFFER = 1000; // Должно совпадать с MAX_SIZE в main

static void findShortestWord(const char* s, int& start, int& len) {
    start = -1;
    len = MAX_BUFFER;
    int i = 0;

    while (s[i]) {
        while (s[i] && std::isspace(static_cast<unsigned char>(s[i]))) i++;
        if (!s[i]) break;

        int wordStart = i;
        int wordLen = 0;
        while (s[i] && !std::isspace(static_cast<unsigned char>(s[i]))) {
            wordLen++;
            i++;
        }

        if (wordLen < len) {
            len = wordLen;
            start = wordStart;
        }
    }
}

void processCharArray(char str[]) {
    int wordStart, wordLen;
    findShortestWord(str, wordStart, wordLen);

    if (wordStart == -1) return; // нет слов

    int origLen = std::strlen(str);
    if (origLen + 2 * wordLen >= MAX_BUFFER) return; // защита от переполнения

    // 1. Вставить в КОНЕЦ
    for (int i = 0; i < wordLen; i++) {
        str[origLen + i] = str[wordStart + i];
    }
    str[origLen + wordLen] = '\0';

    // 2. Вставить в НАЧАЛО
    int currentLen = origLen + wordLen;
    for (int i = currentLen; i >= 0; i--) {
        str[i + wordLen] = str[i];
    }
    for (int i = 0; i < wordLen; i++) {
        str[i] = str[wordStart + wordLen + i];
    }
}