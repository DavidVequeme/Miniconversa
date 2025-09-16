/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dvidal <dvidal@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 14:13:23 by dvidal            #+#    #+#             */
/*   Updated: 2025/09/10 00:34:46 by dvidal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"
#ifdef __INTELLISENSE__
# include <bits/sigaction.h>
#  include <signal.h>
#  include <stdio.h>
#  include <unistd.h>
#  include <stdlib.h>
#  include <stdbool.h>
#endif

int ft_strlen(char *s)
{
    int i;

    i = 0;
    while(s[i])
        i++;
    return(i);
}

static int	msg(t_var *vars)
{
	if (!vars->s)
	{
		vars->s = malloc(vars->leng + 1);
		if (!vars->s)
			exit (1);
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

void handler(int sig, siginfo_t *info, void *moreinfo)
{
    static t_var	vars = {.c = 0, .bit_leng = 31, .leng = 0, .i = 7};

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


int main()
{
    pid_t pid;
    struct sigaction signal;

    signal.sa_sigaction = handler;
    sigemptyset(&signal.sa_mask);
    signal.sa_flags = SA_SIGINFO;
    pid = getpid();
    ft_putnbr_fd(pid, 1);
    sigaction(SIGUSR1, &signal, NULL);
	sigaction(SIGUSR2, &signal, NULL);
	while (1)
        pause();
}