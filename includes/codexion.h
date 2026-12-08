# ifndef CODEXION_H
# define CODEXION_H

#include <stdlib.h>
#include <stdio.h>

#define SCHED_FIFO 0
#define SCHED_EDF 1

typedef struct s_shared{
    int n;
    int time_to_burnout;
    int time_to_compile;
    int time_to_debug;
    int time_to_refactor;
    int compiles_required;
    int dongle_colldown;
    int scheduler;
} t_shared;

int     parse_args(int ac, char **argv, t_shared *s);
int     ft_atoi_strict(const char *str, int *out);
int     parse_scheduler(const char *str);
void    print_usage(void);


# endif
