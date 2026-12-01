#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#define GRN   "\x1B[32;1m"      //light green
#define RESET "\x1B[0m"         //back to the default color
#include "my_ls.h"

int my_strcmp(const char *s1, const char *s2) {
    const unsigned char *p1 = (const unsigned char *)s1;
    const unsigned char *p2 = (const unsigned char *)s2;

    while (*p1 == *p2 && *p1 != '\0') {
        p1++;
        p2++;
    }
    return (*p1 > *p2) - (*p1 < *p2);
}

int my_strlen(char *str){
  int i = 0;
  for (i = 0; str[i] != '\0'; i++){}
  return i; 
}

char *my_strcpy(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
} 