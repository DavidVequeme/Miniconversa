/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dvidal <dvidal@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 13:42:09 by dvidal            #+#    #+#             */
/*   Updated: 2025/09/10 00:28:19 by dvidal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

#   include <signal.h>
#   include <stdio.h>
#   include <unistd.h>
#   include <stdlib.h>
#   include <stdbool.h>

typedef struct s_var
{
    char *s;
    char c;
    int leng;
    int p;
    int i;
    int bit_leng;
    
}t_var;


#endif 