/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dvidal <dvidal@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 13:42:09 by dvidal            #+#    #+#             */
/*   Updated: 2025/09/17 17:01:26 by dvidal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include "libft/libft.h"
# include "printf/ft_printf.h"
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_var
{
	char	*s;
	char	c;
	int		leng;
	int		p;
	int		i;
	int		bit_leng;

}			t_var;

void		ft_putchar_fd(char c, int fd);
void		ft_putnbr_fd(int n, int fd);

#endif
