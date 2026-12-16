#include "my_ls.h"

/*
** my_strcmp: compares two strings byte by byte (as unsigned chars).
** Returns -1 if s1 comes before s2, 1 if it comes after, 0 if equal.
*/
int my_strcmp(const char *s1, const char *s2) {
    const unsigned char *p1 = (const unsigned char *)s1;
    const unsigned char *p2 = (const unsigned char *)s2;

    while (*p1 == *p2 && *p1 != '\0') {
        p1++;
        p2++;
    }
    return (*p1 > *p2) - (*p1 < *p2);
}

/*
** my_strlen: returns the length of a string, without the final '\0'.
*/
int my_strlen(char *str){
    int i = 0;
    for (i = 0; str[i] != '\0'; i++){}
    return i;
}

/*
** my_strcpy: copies src (including the final '\0') into dest and returns
** dest. dest must be large enough to hold it.
*/
char *my_strcpy(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
    return dest;
}