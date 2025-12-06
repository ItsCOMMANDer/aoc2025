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
	printf("Hello to day 6 of AoC!\n");

	FILE* input_file = fopen(INPUT_FILE_PATH, "r");
	fseek(input_file, 0, SEEK_END);
	size_t input_len = ftell(input_file);
	fseek(input_file, 0, SEEK_SET);

	char* input_buffer = malloc(input_len + 1);
	memset(input_buffer, 0, input_len + 1);

	fread(input_buffer, sizeof(char), input_len, input_file);
	fclose(input_file);

	uint64_t lineCount = 0;

	char *line_buffer = getLine(input_buffer, lineCount++);
	while(line_buffer != NULL) {
		free(line_buffer);
		line_buffer = getLine(input_buffer, lineCount++);
	}
	lineCount--;

	free(line_buffer);

	uint64_t problemCount = 0;

	line_buffer = getLine(input_buffer, lineCount - 1);
	for(uint64_t idx = 0; idx < strlen(line_buffer); idx++) {if(line_buffer[idx] != ' ') problemCount++;}

	char* operator = malloc(problemCount + 1);
	memset(operator, 0, problemCount+1);

	{
		uint64_t tmp_operator_idx = 0;
		for(uint64_t idx = 0; idx < strlen(line_buffer); idx++) {if(line_buffer[idx] != ' ') operator[tmp_operator_idx++] = line_buffer[idx];}
	}

	free(line_buffer);

	printf("%s\n", operator);

	uint64_t **numbers = malloc(sizeof(uint64_t*) * lineCount - 1);
	for(uint64_t idx = 0; idx < lineCount - 1; idx++) {
		numbers[idx] = malloc(sizeof(uint64_t) * strlen(operator));
		memset(numbers[idx], 0, sizeof(uint64_t)*strlen(operator));
	}

	for(uint64_t line_idx = 0; line_idx < lineCount - 1; line_idx++) {
		bool parsingNumber = false;
		line_buffer = getLine(input_buffer, line_idx);

		uint64_t current_Idx = 0;

		for(int idx = 0; idx < strlen(line_buffer); idx++) {
			if(line_buffer[idx] == ' ') {
				parsingNumber = false;
				continue;
			}
			if(!parsingNumber) {
				parsingNumber = true;
				current_Idx++;
			}

			numbers[line_idx][current_Idx - 1] *= 10;
			numbers[line_idx][current_Idx - 1] += line_buffer[idx] - '0';
		}
	}

	uint64_t *results = malloc(sizeof(uint64_t) * strlen(operator));
	memset(results, 0, sizeof(uint64_t) * strlen(operator));

	for(uint64_t column_idx = 0; column_idx < strlen(operator); column_idx++) {
		for(uint64_t line_idx = 0; line_idx < lineCount - 1; line_idx++) {
			if(operator[column_idx] == '+') {
				results[column_idx] += numbers[line_idx][column_idx];
			} else {
				if(results[column_idx] == 0) results[column_idx] = 1;
				results[column_idx] *= numbers[line_idx][column_idx];
			}
		}
	}

	uint64_t sum = 0;

	for(uint64_t idx = 0; idx < strlen(operator); idx++) {
		printf("R = %lu\n", results[idx]);
		sum += results[idx];
	}

	printf("Sum = %lu", sum);

	for(uint64_t idx = 0; idx < lineCount - 1; idx++) {
		free(numbers[idx]);
	}

	free(numbers);

	free(input_buffer);
	return 0;
}