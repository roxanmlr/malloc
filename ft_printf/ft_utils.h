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
# include <limits.h>
# include <stdarg.h>
# include <stdint.h>
# include <stdlib.h>
# include <stddef.h>
# include <unistd.h>

typedef struct s_format
{
	char			flag[7];
	int				width;
	int				precision;
	int				has_precision;
	int				n_long;
}					t_format;
typedef struct s_out
{
	int				fd;
	int				error;
}					t_out;
typedef union u_value
{
	unsigned char		c;
	unsigned long long	u_int;
	long long			s_int;
	const char			*str;
	uintptr_t			ptr;
}					t_value;

void	ft_out_write(t_out *out, const char *buf, size_t n);
void	ft_out_str(t_out *out, const char *s);
int	ft_has_flag(t_format *t, char c);
void	ft_print_signed_int_fd(t_out *out, long long dec);
void	ft_print_unsigned_int_fd(t_out *out, unsigned long long dec, char conv);
void	ft_print_str_fd(t_out *out, const char *s, t_format *p_f);
int	ft_print_n_fd(t_out *out, char c, int n);
void	ft_init_val_conv(char conv, t_value *p_val, t_format *p_f, va_list *ap);
void	ft_get_arg_len(char conv, size_t *p_arg_len, t_value *p_val, t_format *p_f);
int	ft_print_no_minus_flag_fd(t_out *out, char conv, size_t arg_len, t_format *p_f, t_value *p_val);
void	ft_print_plus_space_flag_fd(t_out *out, char conv, int *p_siz_write, t_value *p_val, t_format *p_f);
void	ft_print_hashtag_flag_fd(t_out *out, char conv, int *p_siz_write, t_value *p_val, t_format *p_f);
int	ft_print_zero_flag_fd(t_out *out, char conv, t_format *p_f, size_t arg_len, t_value *p_val);
int	ft_print_precision_fd(t_out *out, char conv, t_format *p_f, size_t arg_len);
size_t	ft_first_car_pos(const char *str, char *cars);
int	ft_init(const char *s, size_t *p_pos, t_format *p_f);
void	ft_move_pos(const char *s, size_t *p_pos, char c);
size_t	ft_prefix_len(char conv, t_value *p_val, t_format *p_f);
size_t	ft_signed_int_len(long long dec);
size_t	ft_unsigned_int_len(unsigned long long dec, char conv);
size_t	ft_string_len(const char *s, t_format *p_f);
int	ft_put_flag(t_format *t, char c);
int	ft_has_any_flags(t_format *t, char *s);
#endif
