#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define INPUT_FILE_PATH "./input_final"

#define MAX(x,y) (x < y ? y : x)
#define VALID_DIGIT(c) (c >= '0' && c <= '9')

char* getLine(const char* str, size_t linenum) {
    uint64_t start = 0;
    uint64_t end = 0;

    uint64_t currentLine = 0;

    for(int idx = 0; idx < strlen(str) + 1; idx++) {
        if(str[idx] == '\n' || str[idx] == '\0') {
            end = idx - 1;
            if(currentLine == linenum) {
                char* buf = malloc(end - start + 2);
                memset(buf, 0, end - start + 2);
                strncpy(buf, &str[start], end - start + 1);
                return buf;
            }
            start = idx + 1;
            currentLine++;
        }
    }
    return NULL;
}

int main(int argc, char** argv) {
    printf("Hello to day 3 of AoC!\n");

    FILE* input_file = fopen(INPUT_FILE_PATH, "r");
    fseek(input_file, 0, SEEK_END);
    size_t input_len = ftell(input_file);
    fseek(input_file, 0, SEEK_SET);

    char* input_buffer = malloc(input_len + 3);
    memset(input_buffer, 0, input_len + 3);
    input_buffer[input_len + 1] = '0';
    input_buffer[input_len + 2] = '\0';

    fread(input_buffer, sizeof(char), input_len, input_file);
    fclose(input_file);

    uint64_t joltageSum = 0;

    int linenum = 0;
    char* line = getLine(input_buffer, linenum++);
    while(line != NULL) {
        uint64_t end = strlen(line);
        uint64_t skip = 0;

        uint64_t bigDigitIdx = 0;
        uint64_t bigDigitChar = '0';

        uint64_t bigNum = 0;

        for(int digit = 11; digit >= 0; digit--) {
            for(uint64_t idx = skip; idx < end - digit; idx++) {
                if(bigDigitChar < line[idx]) {
                    bigDigitChar = line[idx];
                    bigDigitIdx = idx;
                }
            }
            skip = bigDigitIdx + 1;
            bigNum = (bigNum * 10) + bigDigitChar - '0';
            bigDigitChar = '0';
        }
        printf("Bank Joltage: %ld\n", bigNum);
        joltageSum += bigNum;
        free(line);
        line = getLine(input_buffer, linenum++);
    }
    
    printf("Sum of Joltage is %lu\n", joltageSum);

    free(input_buffer);
    return 0;
}