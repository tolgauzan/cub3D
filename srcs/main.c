/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tuzan <tuzan@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/16 13:54:48 by tuzan             #+#    #+#             */
/*   Updated: 2025/11/16 13:54:48 by tuzan            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parse.h"
#include "game.h"

int	main(int argc, char **argv)
{
	t_file	*file;
	t_game	*game;

	if (validate_args(argc, argv))
		return (1);
	file = load_file(argv[1]);
	game = init_game(file);
	start_game(game);
	return (0);
}
