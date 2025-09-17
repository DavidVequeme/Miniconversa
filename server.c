/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dvidal <dvidal@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 14:13:23 by dvidal            #+#    #+#             */
/*   Updated: 2025/09/17 17:15:28 by dvidal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	print_reset(t_var *var)
{
	ft_printf("%s\n", var->s);
	free(var->s);
	var->s = NULL;
	var->bit_leng = 31;
	var->leng = 0;
}

static int	msg(t_var *vars)
{
	if (!vars->s)
	{
		vars->s = malloc(vars->leng + 1);
		if (!vars->s)
			exit(1);
		vars->p = 0;
	}
	if (vars->p < vars->leng)
		vars->s[vars->p++] = vars->c;
	vars->c = 0;
	vars->i = 7;
	if (vars->p == vars->leng)
	{
		vars->s[vars->p] = '\0';
		print_reset(vars);
		vars->p = 0;
		return (1);
	}
	return (0);
}

void	handler(int sig, siginfo_t *info, void *moreinfo)
{
	static t_var	vars = {.c = 0, .bit_leng = 31, .leng = 0, .i = 7};

	(void)moreinfo;
	if (vars.bit_leng >= 0)
		vars.leng |= ((sig == SIGUSR2) << vars.bit_leng--);
	else
	{
		if (sig == SIGUSR2)
			vars.c |= (1 << vars.i);
		if (vars.i-- == 0)
		{
			if (msg(&vars))
			{
				kill(info->si_pid, SIGUSR2);
			}
		}
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	pid_t				pid;
	struct sigaction	signal;

	signal.sa_sigaction = handler;
	sigemptyset(&signal.sa_mask);
	signal.sa_flags = SA_SIGINFO;
	pid = getpid();
	ft_putnbr_fd(pid, 1);
	ft_putchar_fd('\n', 1);
	sigaction(SIGUSR1, &signal, NULL);
	sigaction(SIGUSR2, &signal, NULL);
	while (1)
		pause();
}
