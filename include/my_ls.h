#ifndef my_ls_h
#define my_ls_h
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>
int my_strcmp(const char *s1, const char *s2);

int my_strlen(char *str);

char *my_strcpy(char *dest, const char *src);

typedef struct s_file {
    char *name;
    struct timespec mtime;
} t_file;

int compare(const t_file *a, const t_file *b, int by_time);

void sort_files(t_file *files, int count, int by_time);

int list_dir(char *path, int show_all, int by_time);

int main(int argc, char **argv);

#endif