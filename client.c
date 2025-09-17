/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dvidal <dvidal@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 13:41:46 by dvidal            #+#    #+#             */
/*   Updated: 2025/09/17 17:11:05 by dvidal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	recieved(int sig)
{
	if (sig == SIGUSR2)
	{
		ft_printf("recieved");
		exit(0);
	}
}

void	leng_det(char *s, int pid)
{
	int	i;
	int	leng;

	i = 31;
	leng = ft_strlen(s);
	while (i >= 0)
	{
		if ((leng >> i) & 1)
			kill(pid, SIGUSR2);
		else
			kill(pid, SIGUSR1);
		i--;
		usleep(1500);
	}
}

void	send_str_bit(char c, int pid)
{
	int	i;

	i = 7;
	while (i >= 0)
	{
		if ((c >> i) & 1)
			kill(pid, SIGUSR2);
		else
			kill(pid, SIGUSR1);
		i--;
		usleep(1500);
	}
}

int	main(int ac, char **av)
{
	int	pid;

	if (ac != 3)
		return (ft_printf("Invalid PID!"), 0);
	pid = ft_atoi(av[1]);
	signal(SIGUSR1, recieved);
	signal(SIGUSR2, recieved);
	if (pid < 1 || kill(pid, 0) == -1)
		return (ft_printf("Invalid PID\n"), 1);
	leng_det(av[2], pid);
	if (!av[2][0])
		send_str_bit('\0', pid);
	else
	{
		while (*av[2])
			send_str_bit(*av[2]++, pid);
	}
	pause();
}
