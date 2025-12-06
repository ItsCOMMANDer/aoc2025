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

	char* input_buffer = malloc(input_len + 1);
	memset(input_buffer, 0, input_len + 1);

	fread(input_buffer, sizeof(char), input_len, input_file);
	fclose(input_file);

    uint64_t lineCount = 0;
    uint64_t lineDelim = 0;

    char *line_buffer = getLine(input_buffer, lineCount++);
    while(line_buffer != NULL) {
        free(line_buffer);
        line_buffer = getLine(input_buffer, lineCount++);
        if(line_buffer != NULL && strlen(line_buffer) == 0) lineDelim = lineCount - 1;
    }
    lineCount--;

    free(line_buffer);

    printf("Delim: %lu\nLength:%lu\nItem Lines: %lu\n", lineDelim, lineCount, lineCount - lineDelim - 1);

    uint64_t *availbleIDs = malloc(sizeof(uint64_t) * (lineCount - lineDelim - 1));
    memset(availbleIDs, 0, sizeof(uint64_t) * lineCount - lineDelim - 1);

    for(uint64_t line_idx = lineDelim + 1; line_idx < lineCount; line_idx++) {
        line_buffer = getLine(input_buffer, line_idx);

        
        for(uint64_t str_idx = 0; str_idx < strlen(line_buffer); str_idx++) {
            availbleIDs[line_idx - (lineDelim + 1)] *= 10;
            availbleIDs[line_idx - (lineDelim + 1)] += line_buffer[str_idx] - '0';

        }
        free(line_buffer);
    }
    uint64_t freshCount = 0;
    for(uint64_t line_idx = 0; line_idx < lineDelim; line_idx++) {
        line_buffer = getLine(input_buffer, line_idx);

        uint64_t start = 0;
        uint64_t end = 0;
        uint64_t *current = &start;

        for(uint64_t str_idx = 0; str_idx < strlen(line_buffer); str_idx++) {
            if(line_buffer[str_idx] == '-') {
                current = &end;
                continue;
            }
            *current *= 10;
            *current += line_buffer[str_idx] - '0';
        }

        for(uint64_t idx = 0; idx < lineCount - lineDelim - 1; idx++) {
            if(availbleIDs[idx] >= start && availbleIDs[idx] <= end) {
                printf("%lu is fresh in the range of %lu-%lu at idx %lu\n", availbleIDs[idx], start, end, idx);
                availbleIDs[idx] = 0;
                freshCount++;
            }
        }

        free(line_buffer);
    }

    printf("Fresh Count: %lu\n", freshCount);

    free(availbleIDs);
    free(input_buffer);
    return 0;
}