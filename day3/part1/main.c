#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define INPUT_FILE_PATH "./input_final"

#define MAX(x,y) (x < y ? y : x)
#define VALID_DIGIT(c) (c >= '0' && c <= '9')

int main(int argc, char** argv) {
    printf("Hello to day 3 of AoC!\n");

    FILE* input_file = fopen(INPUT_FILE_PATH, "r");
    fseek(input_file, 0, SEEK_END);
    size_t input_len = ftell(input_file);
    fseek(input_file, 0, SEEK_SET);

    char* input_buffer = malloc(input_len + 1);
    memset(input_buffer, 0, input_len);

    fread(input_buffer, sizeof(char), input_len, input_file);
    fclose(input_file);

    uint64_t joltageSum = 0;

    uint64_t bankStartIdx = 0;
    for(int idx = 0; idx < input_len + 1; idx++) {
        if(input_buffer[idx] == '\n' || input_buffer[idx] == '\0') {
            
            // Do line stuff from bankStartIdx to idx-1
            uint64_t max2ndDigitIdx = bankStartIdx;
            for(int i = bankStartIdx; i < idx - 1; i++) {
                if(input_buffer[i] > input_buffer[max2ndDigitIdx]) max2ndDigitIdx = i;
            }
            
            uint64_t max1stDigitIdx = max2ndDigitIdx + 1;
            for(int i = max2ndDigitIdx + 1; i < idx; i++) {
                if(input_buffer[i] > input_buffer[max1stDigitIdx]) max1stDigitIdx = i;
            }

            if(VALID_DIGIT(input_buffer[max2ndDigitIdx]) == false || VALID_DIGIT(input_buffer[max1stDigitIdx]) == false) break;

            printf("Max joltage: %c%c\n", input_buffer[max2ndDigitIdx], input_buffer[max1stDigitIdx]);
            joltageSum += (input_buffer[max2ndDigitIdx] - '0') * 10 + (input_buffer[max1stDigitIdx] - '0');


            bankStartIdx = idx + 1;
        }
    }

    printf("Sum of Joltage is %lu\n", joltageSum);

    free(input_buffer);
    return 0;
}