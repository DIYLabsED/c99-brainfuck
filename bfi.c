/*	C99 interpreter for Brainfuck
 *	Written by DIY Labs. Licensed under the MIT license.
 *
 *	Pass in the path to a Brainfuck program as the first argument. Any inputs after that will be passed to it."
 *
 */


#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX_CODE_LEN 65536
#define BF_TAPE_SIZE 30000

size_t read_code(FILE *in, char *buf){

	size_t n = 0;

	for(int c = 0; n + 1 < MAX_CODE_LEN && (c = fgetc(in)) != EOF; n++){
		buf[n] = (char)c;
	}

	return n;

}

int main(int argc, char **argv){

	if(argc == 1){
		printf("Pass in the path to a Brainfuck program as the first argument. Any inputs after that will be passed to it.");
		return 0;
	}

	char bf_code[MAX_CODE_LEN];
	size_t bf_len = 0;
	uint8_t bf_tape[BF_TAPE_SIZE] = {0};
	size_t ptr = 0;
	
	FILE *fp = fopen(argv[1], "r");
	bf_len = read_code(fp, bf_code);
	fclose(fp);

	for(size_t pc = 0; pc < bf_len; pc++){

		switch(bf_code[pc]){

			case '>': ptr++; break;
			case '<': ptr--; break;
			case '+': bf_tape[ptr]++; break;
			case '-': bf_tape[ptr]--; break;
			case '.': putchar(bf_tape[ptr]); break;
			
			case ',': 
				int c = getchar();
				if(c != EOF) bf_tape[ptr] = (uint8_t)c;
				break;

			case '[':
				
				if(bf_tape[ptr] == 0){

					int depth = 1;
					while(depth > 0 && ++pc < bf_len){
						if(bf_code[pc] == '[') depth++;
						else if(bf_code[pc] == ']') depth--;
					}

				}
				break;

			case ']':
				
				if(bf_tape[ptr] != 0){

					int depth = 1;
					while(depth > 0 && pc > 0){
						pc--;
						if(bf_code[pc] == ']') depth++;
						else if(bf_code[pc] == '[') depth--;
					}

				}
				break;

		}

	}

	return 0;

}