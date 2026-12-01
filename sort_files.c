#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#define GRN   "\x1B[32;1m"      //light green
#define RESET "\x1B[0m"         //back to the default color
#include "my_ls.h"

// Simple insertion sort on the array of entries
void sort_files(t_file *files, int count, int by_time){
    for (int i = 1; i < count; i++) {
        t_file key = files[i];                              // element to insert
        int j = i - 1;
        while (j >= 0 && compare(&files[j], &key, by_time) > 0) {
            files[j + 1] = files[j];                        // shift bigger elements to the right
            j--;
        }
        files[j + 1] = key;                                 // put the element at its place
    }
}