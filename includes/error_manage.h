/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_manage.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rnakatan <rnakatan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/05 00:00:00 by rnakatan          #+#    #+#             */
/*   Updated: 2026/03/05 00:00:00 by rnakatan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_MANAGE_H
# define ERROR_MANAGE_H
# include "struct.h"

// error messages
# define ERR_USAGE "Error\nUsage: ./so_long <mappath>\n"
# define ERR_EXTENSION "Error\nInvalid file extension\n"
# define ERR_MLX_INIT "Error\nFailed to initialize mlx\n"
# define ERR_READ_MAP "Error\nFailed to read map\n"
# define ERR_INVALID_MAP "Error\nInvalid map\n"
# define ERR_CREATE_WINDOW "Error\nFailed to create window\n"
# define ERR_SET_IMAGE "Error\nFailed to set image\n"
# define ERR_SET_WALL "Error\nFailed to set wall image\n"
# define ERR_SET_FLOOR "Error\nFailed to set floor image\n"
# define ERR_SET_PLAYER "Error\nFailed to set player image\n"
# define ERR_SET_GOAL "Error\nFailed to set goal image\n"
# define ERR_SET_COLLECT "Error\nFailed to set collectible image\n"
# define ERR_MULTI_PLAYER "Error\nMultiple players\n"
# define ERR_MULTI_GOAL "Error\nMultiple goals\n"
# define ERR_NO_PLAYER "Error\nPlayer not found\n"
# define ERR_NO_GOAL "Error\nGoal not found\n"
# define ERR_NO_COLLECT "Error\nCollectible not found\n"

// error functions
void	put_error(char *message);

#endif
