#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>


const char* CODE[256] = {
    ['a'] = ".-",
    ['b'] = "-...",
    ['c'] = "-.-.",
    ['d'] = "-..",
    ['e'] = ".",
    ['f'] = "..-.",
    ['g'] = "--.",
    ['h'] = "....",
    ['i'] = "..",
    ['j'] = ".---",
    ['k'] = "-.-",
    ['l'] = ".-..",
    ['m'] = "--",
    ['n'] = "-.",
    ['o'] = "---",
    ['p'] = ".--.",
    ['q'] = "--.-",
    ['r'] = ".-.",
    ['s'] = "...",
    ['t'] = "-",
    ['u'] = "..-",
    ['v'] = "...-",
    ['w'] = ".--",
    ['x'] = "-..-",
    ['y'] = "-.--",
    ['z'] = "--..",
    ['0'] = "-----",
    ['1'] = ".----",
    ['2'] = "..---",
    ['3'] = "...--",
    ['4'] = "....-",
    ['5'] = ".....",
    ['6'] = "-....",
    ['7'] = "--...",
    ['8'] = "---..",
    ['9'] = "----.",
};


void print_morse(const char* txt, int len, int space)
{
	for (int i = 0; i < len; i++)
	{
		unsigned char c = tolower((unsigned char)txt[i]);
		const char* code = CODE[c];
		if (code)
		{
			fputs(code, stdout);
			if (space) putchar(' ');
		}
	}
}

void print_file(const char* filename, int space)
{
	FILE* fp = fopen(filename, "r");
	if (!fp) { printf("Couldn't open file '%s'", filename); return; }
	char buff[512] = { 0 };
    int n = 0;
	while (n = fread(buff, sizeof(char), 512, fp)) print_morse(buff, n, space);
	fclose(fp);
}

int main(int argc, char** argv)
{
    if (argc == 1)
    {
        printf(
            "%s [-sf] <text | file>\n"
            "\t-s\tInsert spaces between letters\n"
            "\t-f\tTake data from file\n",
            argv[0]
        );
        return 0;
    }

	if (argv[1][0] == '-')
	{
		int file = strchr(argv[1], 'f') != NULL, space = strchr(argv[1], 's') != NULL;
		if (file)
		{
			if (argc == 2) { printf("%s -f <file>", argv[0]); return 1; }
			else print_file(argv[2], space);
		}
		else print_morse(argv[2], strlen(argv[2]), space);
	}
	else print_morse(argv[1], strlen(argv[1]), 0);

    putchar('\n');
    return 0;
}
