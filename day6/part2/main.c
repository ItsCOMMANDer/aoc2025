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

	uint64_t sum = 0;

	char **lines = malloc(sizeof(char*) * lineCount - 1);
	for(uint64_t idx = 0; idx < lineCount - 1; idx++) {
		lines[idx] = getLine(input_buffer, idx);
	}

	uint64_t **numbers = malloc(sizeof(uint64_t*) * lineCount - 1);
	for(uint64_t idx = 0; idx < lineCount - 1; idx++) {
		numbers[idx] = malloc(sizeof(uint64_t) * strlen(operator));
		memset(numbers[idx], 0, sizeof(uint64_t)*strlen(operator));
	}

	// numbers[summanden][aufgabe]

	uint64_t currentNumber = 0;
	uint64_t currentProblem = 0;

	for(uint64_t lr_idx = 0; lr_idx < strlen(lines[0]); lr_idx++) {

		bool empty = true;
		for(uint64_t ud_idx = 0; ud_idx < lineCount - 1; ud_idx++) {
			if(lines[ud_idx][lr_idx] != ' ') empty = false;
		}
		if(empty) {
			//printf("\n");
			currentProblem++;
			currentNumber = 0;
			continue;
		}

		for(uint64_t ud_idx = 0; ud_idx < lineCount - 1; ud_idx++) {
			if(lines[ud_idx][lr_idx] == ' ') continue;
			//printf("%c", lines[ud_idx][lr_idx]);
			numbers[currentNumber][currentProblem] *= 10;
			numbers[currentNumber][currentProblem] += lines[ud_idx][lr_idx] - '0';
		}
		currentNumber++;
		//printf("\n");
	}

	printf("\n\n");

	uint64_t *result = malloc(sizeof(uint64_t)*strlen(operator));
	memset(result, 0, sizeof(uint64_t)*strlen(operator));

	for(uint64_t i = 0; i < strlen(operator); i++) {
		for(uint64_t j = 0; j < lineCount - 1; j++) {
			if(operator[i] == '*') {
				if(result[i] == 0) result[i] = 1;
				if(numbers[j][i] == 0) continue;
				result[i] *= numbers[j][i];
			} else {
				result[i] += numbers[j][i];
			}
			printf("%lu ", numbers[j][i]);
		}
		printf("\n");
	}
	printf("\n\n");

	for(uint64_t i = 0; i < strlen(operator); i++) {
		printf("R = %lu\n", result[i]);
		sum += result[i];
	}

	printf("Sum: %lu\n", sum);

	free(input_buffer);
	return 0;
}