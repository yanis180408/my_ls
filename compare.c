#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#define GRN   "\x1B[32;1m"      //light green
#define RESET "\x1B[0m"         //back to the default color
#include "my_ls.h"

int compare(const t_file *a, const t_file *b, int by_time){ //compares first file with next file
    if (by_time) {
        if (a->mtime.tv_sec != b->mtime.tv_sec)             // compare seconds first
            return (a->mtime.tv_sec > b->mtime.tv_sec) ? -1 : 1;    //if time of file a is > than time of file b then return -1 else return 1
        if (a->mtime.tv_nsec != b->mtime.tv_nsec)           // then nanoseconds
            return (a->mtime.tv_nsec > b->mtime.tv_nsec) ? -1 : 1; 
    }
    return my_strcmp(a->name, b->name);                        // same time (or no -t): sort by name
}