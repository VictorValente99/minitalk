/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: victde-s <victde-s@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 15:39:29 by victde-s          #+#    #+#             */
/*   Updated: 2025/12/15 14:32:38 by victde-s         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minitalk.h"

static void	handler_signal(int signum, siginfo_t *info, void *context)
{
	static int	character;
	static int	bit_counter;

	(void)context;
	character = character << 1;
	if (signum == SIGUSR2)
		character = character | 1;
	bit_counter++;
	if (bit_counter == 8)
	{
		if (character == 0)
			write (1, "\n", 1);
		write (1, &character, 1);
		character = 0;
		bit_counter = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	action;
	pid_t				server_pid;

	server_pid = getpid();
	ft_printf("Server initialized!\n");
	ft_printf("Server PID: %d\n", server_pid);
	action.sa_sigaction = handler_signal;
	action.sa_flags = SA_SIGINFO | SA_RESTART;
	sigemptyset(&action.sa_mask);
	if ((sigaction(SIGUSR1, &action, NULL) == -1))
	{
		ft_printf("error while configuring SIGUSR1!\n");
		exit (EXIT_FAILURE);
	}
	if ((sigaction(SIGUSR2, &action, NULL) == -1))
	{
		ft_printf("error while configuring SIGUSR2!\n");
		exit (EXIT_FAILURE);
	}
	while (1)
		pause();
	return (0);
}
