//
// lineq-c64
// Copyright (c) 2026 by David R. Van Wagner
// MIT License
//
// github.com/davervw
// davevw.com

#include <stdio.h>

#include "plot_console.h"

#define PLOT_HALF_SIZE 10
#define PLOT_SIZE (PLOT_HALF_SIZE * 2 + 1)

static struct frac make_frac(short numerator, short denominator)
{
	struct frac value;
	value.n = numerator;
	value.d = denominator;
	return value;
}

static int frac_to_int(struct frac value)
{
	return value.d == 1 ? value.n : 0;
}

static int frac_round(struct frac value)
{
	long numerator = value.n;
	long denominator = value.d;
	int sign = 1;

	if (denominator < 0)
	{
		denominator = -denominator;
		numerator = -numerator;
	}
	if (numerator < 0)
	{
		sign = -1;
		numerator = -numerator;
	}
	return sign * (int)((numerator + denominator / 2) / denominator);
}

static int point_is_on_line(const struct line* line, int x, int y)
{
	struct frac ax;
	struct frac by;
	struct frac px;
	struct frac py;
	struct frac px2;
	struct frac py2;
	struct frac dx1;
	struct frac dy;
	struct frac dx;
	struct frac left;
	struct frac expected;
	struct frac base_y;

	if (line->type == LINE_TYPE_POINT)
	{
		if (line->point.x.d == 0 || line->point.y.d == 0 ||
			frac_compare(line->point.x, make_frac(-PLOT_HALF_SIZE, 1)) < 0 ||
			frac_compare(line->point.x, make_frac(PLOT_HALF_SIZE, 1)) > 0 ||
			frac_compare(line->point.y, make_frac(-PLOT_HALF_SIZE, 1)) < 0 ||
			frac_compare(line->point.y, make_frac(PLOT_HALF_SIZE, 1)) > 0)
			return 0;

		return frac_round(line->point.x) == x && frac_round(line->point.y) == y;
	}

	if (line->type == LINE_TYPE_STANDARD_FORM)
	{
		ax = frac_multiply(line->a, make_frac((short)x, 1));
		by = frac_multiply(line->b, make_frac((short)y, 1));
		return frac_compare(frac_add(ax, by), line->c) == 0;
	}

	if (line->type == LINE_TYPE_TWO_POINTS)
	{
		px = frac_reduce(line->point.x);
		py = frac_reduce(line->point.y);
		px2 = frac_reduce(line->point2.x);
		py2 = frac_reduce(line->point2.y);

		if (px.d == 1 && px.n == x && py.d == 1 && py.n == y)
			return 1;
		if (px2.d == 1 && px2.n == x && py2.d == 1 && py2.n == y)
			return 1;
	}

	if (line->type == LINE_TYPE_NONE)
		return 0;

	if (line->type == LINE_TYPE_TWO_POINTS)
	{
		dx1 = frac_reduce(line->point2.x);
		dx1 = frac_subtract(dx1, line->point.x);
		if (dx1.n == 0)
		{
			px = frac_reduce(line->point.x);
			return px.d == 1 && px.n == x;
		}

		dy = frac_subtract(line->point2.y, line->point.y);
		dx = frac_subtract(line->point2.x, line->point.x);
		left = frac_multiply(dy, make_frac((short)(x - frac_to_int(line->point.x)), 1));
		expected = frac_add(line->point.y, frac_divide(left, dx));
		return expected.d == 1 && expected.n == y;
	}

	if (line->type == LINE_TYPE_POINT_AND_SLOPE || line->type == LINE_TYPE_POINT_SLOPE_FORM)
	{
		base_y = line->point.y;
		dx = frac_subtract(make_frac((short)x, 1), line->point.x);
	}
	else
	{
		base_y = line->y_intercept;
		dx = make_frac((short)x, 1);
	}

	expected = frac_add(frac_multiply(line->slope, dx), base_y);
	return expected.d == 1 && expected.n == y;
}

void plot_line(const struct line* line)
{
	int row;
	int column;
	int x;
	int y;

	for (row = 0; row < PLOT_SIZE; ++row)
	{
		y = PLOT_HALF_SIZE - row;
		for (column = 0; column < PLOT_SIZE; ++column)
		{
			x = column - PLOT_HALF_SIZE;

			if (point_is_on_line(line, x, y))
				putchar('*');
			else if (x == 0 && y == 0)
				putchar('+');
			else if (y == 0)
				putchar('-');
			else if (x == 0)
				putchar('|');
			else
				putchar(' ');
		}
		putchar('\n');
	}
}
