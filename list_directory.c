#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include "my_ls.h"

int list_dir(char *path, int show_all, int by_time){
    int status = 0;
    int count = 0;
    int capacity = 0;
    t_file *files = NULL;
    struct dirent *entry;
    DIR *dp = opendir(path);
    if (!dp) {
        printf("Error opening directory\n");
        return 1;
    }
    while ((entry = readdir(dp)) != NULL) {
        if (!show_all && entry->d_name[0] == '.'){           // hidden files (and . ..) only with -a
            continue;
        }

        if (count == capacity) {                            // array full: grow it
            int capacatity_second = (capacity == 0) ? 16 : capacity * 2;
            t_file *tmp = malloc(capacatity_second * sizeof(t_file));
            if (!tmp) {
                printf("malloc failed\n");
                status = 1;                                 // stop reading, cleanup happens below
                break;
            }
            for(int k = 0; k < count; k++){
                tmp[k] = files[k];
            }
            free(files);
            files = tmp;
            capacity = capacatity_second;
        }

        char full[1024];
        int len_path = my_strlen(path);
        struct stat sb;
        
        my_strcpy(full, path);
        full[len_path] = '/';
        my_strcpy(full + len_path + 1, entry->d_name); 
        
        if (lstat(full, &sb) == -1) {              // get the file's stats (does not follow symlinks)
            printf("lstat failed\n");
            status = 1;
            break;
        }

        files[count].name = malloc(my_strlen(entry->d_name) + 1);
        if (!files[count].name) {
            printf("malloc failed\n");
            status = 1;
            break;
        }
        my_strcpy(files[count].name, entry->d_name);           // copy: entry is overwritten by the next readdir
        files[count].mtime = sb.st_mtim;                    // last modification time (sec + nsec)
        count++;
    }
    sort_files(files, count, by_time);
    for (int i = 0; i < count; i++){
        printf("%s\n", files[i].name);
    }
    closedir(dp);
    for (int i = 0; i < count; i++){
        free(files[i].name); 
    }
    free(files);               
    return status;

}