/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vbc.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisaev <aisaev@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 14:54:47 by aisaev            #+#    #+#             */
/*   Updated: 2025/09/17 15:17:52 by aisaev           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VBC_H
#define VBC_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct s_ctx
{
const char  *s;     // строка с выражением
int         pos;    // текущая позиция
int         err;    // 0 - ок, 1 - ошибка
char        bad;    // символ ошибки
int         end;    // 1 если ошибка - конец строки
}   t_ctx;

int parse_expr(t_ctx *ctx);
int parse_term(t_ctx *ctx);
int parse_factor(t_ctx *ctx);
#endif
