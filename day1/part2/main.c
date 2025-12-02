#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include <math.h>

//#define INPUT_FILE "./input_test"
#define INPUT_FILE "./input_final"

#define STARTING_POSITION 50

bool validDigit(char c) {
    return (c >= '0' && c <= '9') ? true : false;
}

bool validCharacter(char c) {
    return ((c >= '0' && c <= '9') || c == 'L' || c == 'R' || c == '\n' || c == '\0') == true ? true : false;
}

int main(int argc, char** argv) {
    printf("Hello AoC day 1!\n");

    FILE *input_file = fopen(INPUT_FILE, "r");
    fseek(input_file, 0, SEEK_END);
    size_t fileSize = ftell(input_file); 
    fileSize++;
    fseek(input_file, 0, SEEK_SET);

    char* input_buffer = malloc(fileSize);
    memset(input_buffer, 0, fileSize);

    fread(input_buffer, sizeof(char), fileSize, input_file);
    fclose(input_file);

    int currentPosition = STARTING_POSITION;
    int modifier = 0;
    int rotation = 0;

    int zeros = 0;

    int commandNum = 0;

    printf("Starting passwd calculation with starting position %i and input file \"%s\".\n", currentPosition, INPUT_FILE);

    for(int idx = 0; idx < fileSize; idx++) {
        if(validCharacter(input_buffer[idx]) != true) {
            printf("Invalid character '%c' at index %i.\n", input_buffer[idx], idx);
        }
        if(modifier == 0 && input_buffer[idx] == 'L') {modifier = -1; continue;}
        if(modifier == 0 && input_buffer[idx] == 'R') {modifier = 1; continue;}
        if(input_buffer[idx] == '\n' || input_buffer[idx] == '\0') {
            if(modifier == 0 && rotation == 0) break;
            
            // Old Solution, didnt work
            // TODO: I need to figure out how
            //if(currentPosition + (rotation * modifier) < 0) currentPosition = 100 + (currentPosition + (rotation * modifier));
            //else {currentPosition = (currentPosition + (rotation * modifier)) % 100;}

            /*
            currentPosition += (rotation * modifier);
            if(currentPosition < 0) {
                currentPosition = 100 + currentPosition;
            }
            currentPosition = currentPosition % 100;
            */
            
            for(int i = 0; i < rotation; i++) {
                currentPosition += modifier;
                if(currentPosition == 100) {currentPosition = 0;}
                if(currentPosition == -1) {currentPosition = 99;}
                if(currentPosition == 0) {zeros++;}
            }

            //printf("Executed %c%i.\n", modifier == -1 ? 'L' : 'R', rotation);
            //printf("%c%i\n", modifier == -1 ? 'L' : 'R', rotation);
            printf("rotated by %i to %i\n", (int)(rotation * modifier), currentPosition);
            
            commandNum++;

            modifier = 0;
            rotation = 0;
            continue;
        }

        if(modifier != 0) {
            rotation *= 10;
            rotation += input_buffer[idx] - '0';
        }
    }

    free(input_buffer);

    printf("The code should be %i (Executed %i commands).\n", zeros, commandNum);

    return 0;
}

/*
0 - 2

99

*/