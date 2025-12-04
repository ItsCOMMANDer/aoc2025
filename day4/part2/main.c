#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define INPUT_FILE_PATH "./input_final"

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

    uint64_t height = 0;
    uint64_t width = 0;

    char* line_buffer = getLine(input_buffer, height++);
    width = strlen(line_buffer);

    while(line_buffer != NULL) {
        if(strlen(line_buffer) != width) {
            printf("Inconsistent line length found in line %lu (got %lu, expected %lu)\n", height, strlen(line_buffer), width);
            free(line_buffer);
            free(input_buffer);
            return 1;
        }
        free(line_buffer);
        line_buffer = getLine(input_buffer, height++);
    }
    free(line_buffer);
    height--;

    width += 2;
    height += 2;

    char *rollMap1 = malloc(width * height);
    char *rollMap2 = malloc(width * height);
    memset(rollMap1, '#', width * height); 
    memset(rollMap2, '#', width * height); 

    char *rollMap = rollMap1;
    char *auxRollMap = rollMap2;

    for(uint64_t idx = 0; idx < height - 2; idx++) {
        line_buffer = getLine(input_buffer, idx);

        strncpy(&rollMap[(idx + 1) * width + 1], line_buffer, width - 2);

        free(line_buffer);
    }

    uint64_t rollSum = 0;
    uint64_t stepSum = 1;

    while(stepSum != 0) {

        stepSum = 0;

        for(int x_idx = 1; x_idx < height - 1; x_idx++) {
            for(int y_idx = 1; y_idx < width - 1; y_idx++) {
                uint64_t accessRolls = 0;

                if(rollMap[(x_idx * width) + y_idx] == '.') {
                    auxRollMap[(x_idx * width) + y_idx] = rollMap[(x_idx * width) + y_idx];
                    continue;
                }

                for(int acx_idx = x_idx - 1; acx_idx <= x_idx + 1; acx_idx++) {
                    for(int acy_idx = y_idx - 1; acy_idx <= y_idx + 1; acy_idx++) {
                        //if(acy_idx == y_idx && acx_idx == x_idx) printf("%c", rollMap[(acx_idx * width) + acy_idx] == '.' ? ':' : '!');
                        //else printf("%c", rollMap[(acx_idx * width) + acy_idx]);
                        if(rollMap[(acx_idx * width) + acy_idx] == '@') accessRolls++;
                    }
                    //printf("\n");
                }
                if(accessRolls < 5) {
                    stepSum++;
                    rollSum++;
                    auxRollMap[(x_idx * width) + y_idx] = '.';
                    /* printf("YES at %u:%u\n", x_idx, y_idx); */ 
                } else {
                    auxRollMap[(x_idx * width) + y_idx] = '@';
                }
                //else printf("Nope\n");
                //printf("Marked squares: %lu\n", accessRolls);
                //printf("\n");
                //printf("\n");
            }
        }
        char *tmp = rollMap;
        rollMap = auxRollMap;
        auxRollMap = tmp;
    }

    printf("Sum of accessible rolls: %lu\n", rollSum);

    free(input_buffer);
    free(rollMap1);
    free(rollMap2);

    return 0;
}