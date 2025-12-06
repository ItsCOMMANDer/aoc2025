#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>

#define INPUT_FILE_PATH "./input_final"

struct rangeLinkedList {
    struct rangeLinkedList* next;
    uint64_t start;
    uint64_t end;
};

bool findOverlapAndMerge(struct rangeLinkedList *list) {
    struct rangeLinkedList *range_A = list;
    struct rangeLinkedList *range_B = list;

    while(range_A != NULL) {
        if(range_A->start == 0 && range_A->end == 0) goto skipA;
        while(range_B != NULL) {

            if(range_A == range_B || range_B->next == NULL || (range_B->start == 0 && range_B->end == 0)) goto skipB;

            //printf("Comparing %lu-%lu TO %lu-%lu\n", range_A->start, range_A->end, range_B->start, range_B->end);

            if(range_A->start < range_B->start && range_A->end < range_B->end && range_A->end >= range_B->start) {
                //printf("Tis 1?\n");
                range_A->end = range_B->end;
                
                // tmp is used to find the node right before B
                struct rangeLinkedList *tmp = list;
                while(tmp->next != range_B) {tmp = tmp->next;}

                tmp->next = range_B->next;

                free(range_B);

                return true;
            }


            if(range_A->start <= range_B->start && range_A->end >= range_B->end) {
                //printf("Tis 2?\n");
                // tmp is used to find the node right before B
                struct rangeLinkedList *tmp = list;
                while(tmp->next != range_B) {
                    //printf("A\n");
                    tmp = tmp->next;
                    //printf("B\n");
                }

                tmp->next = range_B->next;

                free(range_B);

                return true;
            }

            if(range_A->start >= range_B->start && range_A->end <= range_B->end) {
                //printf("Tis 3?\n");
                // tmp is used to find the node right before B
                struct rangeLinkedList *tmp = list;
                while(tmp->next != range_A) {tmp = tmp->next;}

                tmp->next = range_A->next;

                free(range_A);

                return true;
            }

            if(range_A->start > range_B->start && range_A->end > range_B->end && range_A->start <= range_B->end) {
                //printf("Tis 4?\n");
                range_B->end = range_A->end;

                // tmp is used to find the node right before B
                struct rangeLinkedList *tmp = list;
                while(tmp->next != range_A) {tmp = tmp->next;}

                tmp->next = range_A->next;

                free(range_A);

                return true;
            }

            skipB:

            range_B = range_B->next;
        }

        skipA:
        range_A = range_A->next;
        
        range_B = list;
    }

    return false;
}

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
	printf("Hello to day 5 of AoC!\n");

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

    struct rangeLinkedList *ranges = malloc(sizeof(struct rangeLinkedList));
    ranges->end = 0;
    ranges->start = 0;
    ranges->next = malloc(sizeof(struct rangeLinkedList));
    ranges->next->start = 0;
    ranges->next->end = 0;
    ranges->next->next = NULL;

    struct rangeLinkedList *currentRange = ranges->next;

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

        printf("Section %lu-%lu\n", start, end);

        currentRange->start = start;
        currentRange->end = end;

        currentRange->next = malloc(sizeof(struct rangeLinkedList));
        
        currentRange = currentRange->next;

        currentRange->start = 0;
        currentRange->end = 0;
        currentRange->next = NULL;


        free(line_buffer);
    }

    currentRange = ranges;
    while(currentRange->next != NULL) {
        printf("%lu-%lu @ %p -> %p\n", currentRange->start, currentRange->end, currentRange, currentRange->next);
        currentRange = currentRange->next;
    }

    while(findOverlapAndMerge(ranges)) {;;}
    printf("PARSED\n");

    uint64_t sum = 0;

    currentRange = ranges->next;
    while(currentRange->next != NULL) {
        printf("%lu-%lu @ %p -> %p\n", currentRange->start, currentRange->end, currentRange, currentRange->next);
        sum += currentRange->end - currentRange->start + 1;
        currentRange = currentRange->next;
    }

    printf("Sum of total IDs: %lu\n", sum);

    // De-init

    currentRange = ranges;
    while(currentRange != NULL) {
        struct rangeLinkedList* next = currentRange->next;
        free(currentRange);
        currentRange = next;
    }

    free(input_buffer);
    return 0;
}