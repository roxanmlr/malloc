/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_utils.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmilando <lmilando@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 21:22:42 by lmilando          #+#    #+#             */
/*   Updated: 2025/11/27 17:39:00 by lmilando         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_UTILS_H
# define FT_UTILS_H
# include "ft_helper.h"
# include <limits.h>
# include <stdarg.h>
# include <stdint.h>
# include <stdlib.h>

typedef struct s_format
{
	char			flag[7];
	int				width;
	int				precision;
	int				has_precision;
}					t_format;
typedef union u_value
{
	unsigned char	c;
	unsigned int	u_int;
	int				s_int;
	const char		*str;
	uintptr_t		ptr;
}					t_value;
int					ft_has_any_flags(t_format *t, char *s);
int					ft_has_flag(t_format *t, char c);
int					ft_put_flag(t_format *t, char c);
int					ft_init(const char *s, size_t *p_pos, t_format *p_f);
size_t				ft_first_car_pos(const char *str, char *cars);
size_t				ft_signed_int_len(int dec);
size_t				ft_unsigned_int_len(uintptr_t dec, char conv);
size_t				ft_string_len(const char *s, t_format *p_f);
size_t				ft_ptr_len(uintptr_t p);
void				ft_print_ptr(uintptr_t p);
void				ft_print_str(const char *s, t_format *p_f);
void				ft_print_unsigned_int(uintptr_t dec, char conv);
void				ft_print_signed_int(int dec);
int					ft_no_minus_flag(char conv, size_t arg_len, t_format *p_f,
						t_value *p_val);
void				ft_hashtag_flag(char conv, int *p_siz_write, t_value *p_val,
						t_format *p_f);
void				ft_plus_space_flag(char conv, int *p_siz_write,
						t_value *p_val, t_format *p_f);
int					ft_zero_flag(char conv, t_format *p_f, size_t arg_len,
						t_value *p_val);
int					ft_print_precision(char conv, t_value *p_val, t_format *p_f,
						size_t arg_len);
void				ft_init_val_conv(char conv, t_value *p_val, va_list ap);
void				ft_get_arg_len(char conv, size_t *p_arg_len, t_value *p_val,
						t_format *p_f);
int					ft_print_val(char conv, size_t arg_len, t_format *p_f,
						t_value *p_val);
int					ft_minus_flag(char conv, size_t arg_len, t_format *p_f,
						t_value *p_val);
int					ft_print_with_format(char conv, t_format *p_f, va_list ap);
void				ft_print_on_format(const char *s, int *p_siz_write,
						size_t *p_pos, va_list ap);
#endif