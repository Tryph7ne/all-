/*
** EPITECH PROJECT, 2025
** my
** File description:
** my_h
*/

#ifndef MY_H
    #define MY_H
    #include <stdio.h>
    #include <unistd.h>
    #include <stdio.h>
    #include <time.h>
    #include <utmp.h>
    #include <ncurses.h>
    #include <string.h>
    #include <errno.h>
    #include <float.h>
    #include <sys/types.h>
    #include <dirent.h>
    #include <sys/stat.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <stdlib.h>
    #include <pwd.h>
    #include <string.h>

typedef struct {
    int s;
    int t;
    int r;
    int z;
} state_t;

typedef struct mem {
    long mem_total;
    long mem_free;
    long mem_available;
    long buffers;
    long cached;
    long swap_total;
    long swap_free;
} mem_t;

typedef struct men {
    double total;
    double free;
    double used;
    double buff_cache;
    double swap;
    double swap_used;
    double free_swap;
    double avail;
} men_t;

typedef struct cpu_s {
    unsigned long long user, nice, system, idle;
    unsigned long long iowait, irq, softirq, steal;
} cpu_t;

int main(int ac, char **av);
void display_second_line(void);
void display_head(void);
int user(void);
int average(void);
int process(void);
int status(void);
void close_n_disp(FILE *file, DIR *dir, state_t t);
void get_status(state_t *t, FILE *file);
void check_type_task(char state, state_t *t);
void display_cpu(void);
void check(mem_t *m, FILE *fp);
void check2(men_t n);
int display_mem(void);
int get_user(void);
char *get_process_user(int pid);
void display_process(int pid);
void get_process_cond(struct passwd *pw, uid_t uid, char *user);
#endif