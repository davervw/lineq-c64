// main.c
//
// lineq-c64
// Copyright (c) 2026 by David R. Van Wagner
// MIT License
//
// github.com/davervw
// davevw.com

#include <stdio.h>
#include <string.h>

#include "linefns.h"
#include "plot_console.h"

static int read_input_line(char* input, size_t input_size);
static const char* get_line_type_description(const struct line* line);
static void display_samples();

int main(void)
{
	char input[256];
	int input_result;
	struct line line;
	const char* type;
	struct point point;

	printf("\n");
	printf("lineq-c64\n");
	printf("Copyright(c)2026 by R. David Van Wagner\n");
	printf("MIT License\n\n");
	printf("github.com/davervw\n");
	printf("davevw.com\n");

	display_samples();

	while (1)
	{
		input_result = read_input_line(input, sizeof(input));
		if (input_result == 0)
			break;
		if (input_result < 0)
			continue;

		parse_line(input, &line);
		if (line.type == LINE_TYPE_NONE)
		{
			printf("Failed to parse line: %s\n", input);
			continue;
		}
		type = get_line_type_description(&line);
		point = line.point;
		printf("%s: %s point: (%s, %s)", type, input, frac_to_string(point.x), frac_to_string(point.y));
		if (line.type != LINE_TYPE_POINT)
		{
			printf(" slope: ");
			if (line.slope.d == 0)
				printf("undefined");
			else
				printf("%s", frac_to_string(line.slope));
		}
		putchar('\n');

		plot_line(&line);
		putchar('\n');
	}

	return 0;
}

static int read_input_line(char* input, size_t input_size)
{
	printf("Enter a line equation or reference point (blank to quit): ");
	fflush(stdout);
	if (fgets(input, (int)input_size, stdin) == NULL)
		return 0;

	if (strchr(input, '\n') == NULL && !feof(stdin))
	{
		int character;
		while ((character = getchar()) != '\n' && character != EOF)
			;
		printf("Input is too long; please enter a shorter line equation.\n");
		return -1;
	}

	input[strcspn(input, "\r\n")] = '\0';
	return input[strspn(input, " \t")] != '\0';
}

static const char* get_line_type_description(const struct line* line)
{
	switch (line->type)
	{
	case LINE_TYPE_STANDARD_FORM:
		return "standard";
	case LINE_TYPE_SLOPE_INTERCEPT_FORM:
		return "slope intercept";
	case LINE_TYPE_POINT_SLOPE_FORM:
	case LINE_TYPE_POINT_AND_SLOPE:
		return "point slope";
	case LINE_TYPE_TWO_POINTS:
		return "two points";
	case LINE_TYPE_POINT:
		return "point for reference";
	default:
		return NULL;
	}
}

static void display_samples()
{
	const char* line_text[] = {
		"2x+3y=10",
		"y=(-2/3)x+10/3",
		"(y-2)=(-2/3)(x-2)",
		"(2,2) -2/3",
		"(2,2) (-1,4)",
		"(2,2)"
	};
	int i;
	struct line line;
	const char* type;

	int num_lines = sizeof(line_text) / sizeof(line_text[0]);
	for (i = 0; i < num_lines; ++i)
	{
		parse_line(line_text[i], &line);
		type = get_line_type_description(&line);
		if (type == NULL)
		{
			printf("Failed to parse line: %s\n", line_text[i]);
			continue;
		}
		printf("%s: %s point: (%s, %s)", type, line_text[i], frac_to_string(line.point.x), frac_to_string(line.point.y));
		if (line.type != LINE_TYPE_POINT)
		{
			printf(" slope: ");
			if (line.slope.d == 0)
				printf("undefined");
			else
				printf("%s", frac_to_string(line.slope));
		}
		putchar('\n');
	}

	parse_line(line_text[0], &line);
	plot_line(&line);
}
