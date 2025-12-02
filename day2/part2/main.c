#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define INPUT_FILE_NAME "./input_final"

#define VALID_CHARACTER(c) ((c >= '0' && c <= '9') || c == '-' || c == ',' || c == '\n' || c == '\0')

int main(int argc, char** argv) {
    printf("Welcome to AoC day 2!\n");

    FILE *input_file = fopen(INPUT_FILE_NAME, "r");
    fseek(input_file, 0, SEEK_END);
    int input_len = ftell(input_file);
    fseek(input_file, 0, SEEK_SET);

    char* input_buffer = malloc(input_len + 1);
    memset(input_buffer, 0, input_len + 1);

    fread(input_buffer, 1, input_len, input_file);
    fclose(input_file);

    int rangeStartIdx = 0;

    long long sum = 0;

    int numResults = 0;

    for(int idx = 0; idx < input_len + 1; idx++) {
        if(!VALID_CHARACTER(input_buffer[idx])) {
            printf("Invalid character '%c' at index %i.\n", input_buffer[idx], idx);
            free(input_buffer);
            return -1;
        }
        if(input_buffer[idx] == ',' || input_buffer[idx] == '\0' || input_buffer[idx] == '\n') {
            long long start = 0;
            long long end = 0;
            long long *currentNumber = &start;
            printf("\tNew Range:\n\t");
            for(int i = rangeStartIdx; i < idx; i++) {
                printf("%c", input_buffer[i]);
                if(input_buffer[i] == '-') {currentNumber = &end; continue;}
                *currentNumber *= 10;
                *currentNumber += input_buffer[i] - '0';
            }
            if(start == 0 && end == 0) continue;
            printf("\n\t\t%lld-%lld\n", start, end);

            //printf("Scanning range %i-%i\n", start, end);
            //printf("%i-%i,", start, end);

            char number[32] = { 0 };
            for(long long i = start; i <= end; i++) {
                sprintf(number, "%lld", i);

                /*
                    i = current number
                    number = i as char*

                    j = base
                */

                // maybe we could get away with checking from strlen(number) to strlen(number)/2 ; idk
                for(int j = strnlen(number, 31); j > 1; j--) {
                    if(strnlen(number, 31) % j == 0) {
                        // Number could be a sequence of digits repeated j times
                        bool invalidID = true;
                        for(int k = 0; k < j - 1; k++) {
                            if(strncmp(&number[k*(strnlen(number, 31) / j)], &number[(k+1)*(strnlen(number, 31) / j)], strnlen(number, 31) / j) != 0) invalidID = false;
                        }
                        if(invalidID == true) {
                            numResults++;
                            sum += i;
                            printf("Found number %lld with a %i sequence\n", i, j);
                            break;
                        }
                    }
                }
                

                /*
                if(strnlen(number, 31) & 0b1 == 1) continue;
                if(strncmp(&number[0], &number[strnlen(number, 31) >> 1], strnlen(number, 31) >> 1) == 0) {sum += i; numResults++; continue;}
                */
            }
            rangeStartIdx = idx + 1;
        }
    }

    printf("\nThe solution is %lld (%i results found).\n", sum, numResults);


    free(input_buffer);

    return 0;
}