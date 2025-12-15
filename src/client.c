/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: victde-s <victde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:39:19 by victde-s          #+#    #+#             */
/*   Updated: 2025/12/15 14:36:31 by victde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minitalk.h"

int	g_bit_confirmed;

static void	handler(int signum)
{
	(void)signum;
	g_bit_confirmed = 1;
}

static void	send_end_message(pid_t pid)
{
	int	bit_index;

	bit_index = 8;
	while (bit_index > 0)
	{
		g_bit_confirmed = 0;
		if (kill(pid, SIGUSR1) == -1)
			print_error();
		while (!g_bit_confirmed)
			usleep(100);
		bit_index--;
	}
}

void	send_bites(pid_t pid, char *str)
{
	int	i;
	int	current_bit;

	i = 0;
	while (str[i])
	{
		current_bit = 0;
		while (current_bit < 8)
		{
			g_bit_confirmed = 0;
			if (str[i] & (128 >> current_bit))
				kill(pid, SIGUSR2);
			else
				kill(pid, SIGUSR1);
			while (!g_bit_confirmed)
				usleep(100);
			current_bit++;
		}
		i++;
	}
	send_end_message(pid);
}

int	main(int argc, char *argv[])
{
	pid_t				pid;
	struct sigaction	s_signal;

	if (argc != 3)
		print_error();
	pid = ft_atoi(argv[1]);
	if (pid <= 0)
		print_error();
	sigemptyset(&s_signal.sa_mask);
	s_signal.sa_handler = &handler;
	s_signal.sa_flags = SA_RESTART;
	sigaction(SIGUSR1, &s_signal, NULL);
	send_bites(pid, argv[2]);
	return (0);
}
