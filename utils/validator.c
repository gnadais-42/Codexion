/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validator.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gnadais- <gnadais-@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:57:20 by gnadais-          #+#    #+#             */
/*   Updated: 2026/12/16 18:57:20 by gnadais-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codexion.h"

static void	skip_leading_zeros(char **number)
{
	if (!**number)
		return ;
	while (**number == '0')
		(*number)++;
	if (!**number)
		(*number)--;
}

static int	overflow(char *number, char sign)
{
	int	len;

	skip_leading_zeros(&number);
	len = strlen(number);
	if (len > 10)
		return (1);
	else if (len == 10)
	{
		if (sign == '-' && strcmp(number, "2147483648") > 0)
			return (1);
		else if (sign == '+' && strcmp(number, "2147483647") > 0)
			return (1);
	}
	return (0);
}

static int	is_all_digit(char *number)
{
	if (*number == '-' || *number == '+')
		number++;
	if (!*number)
		return (0);
	while (*number)
	{
		if (*number < '0' || *number > '9')
			return (0);
		number++;
	}
	return (1);
}

static int	is_number_valid(char *number, int min)
{
	char	sign;
	int		n;

	n = atoi(number);
	sign = '+';
	if (*number == '-' && *(number + 1))
	{
		number++;
		sign = '-';
	}
	else if (*number == '+' && *(number + 1))
		number++;
	if (overflow(number, sign))
		return (0);
	if (n < min)
		return (0);
	return (1);
}

/*
** number_of_coders must be at least 1, the other numbers at least 0,
** and the scheduler exactly "fifo" or "edf".
*/
int	validator(int argc, char *argv[])
{
	int	i;
	int	min;

	if (argc != 9)
		return (0);
	i = 1;
	while (i < 8)
	{
		min = 0;
		if (i == 1)
			min = 1;
		if (!is_all_digit(argv[i]) || !is_number_valid(argv[i], min))
			return (0);
		i++;
	}
	if (strcmp(argv[8], "fifo") != 0 && strcmp(argv[8], "edf") != 0)
		return (0);
	return (1);
}
