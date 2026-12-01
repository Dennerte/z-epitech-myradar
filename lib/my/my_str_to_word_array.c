/*
** EPITECH PROJECT, 2025
** my_str_to_word_array
** File description:
** Function that splits a string into words.
*/

#include "my.h"

static int is_alpha(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
        return 1;
    }
    if ((c >= '0' && c <= '9')) {
        return 1;
    }
    return 0;
}

static int get_word_count(char const *str)
{
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        if (is_alpha(str[i]) &&
            (i == 0 || !is_alpha(str[i - 1]))) {
            count++;
        }
    }
    return count;
}

static int get_word_length(char const *str, int start)
{
    int length = 0;

    for (int i = start; str[i] != '\0' && is_alpha(str[i]); i++) {
        length++;
    }
    return length;
}

char **my_str_to_word_array(char const *str)
{
    int word_count = get_word_count(str);
    int j = 0;
    int length = 0;
    char **temp = malloc(sizeof(char *) * (word_count + 1));

    for (int i = 0; str[i] != '\0'; i++) {
        if (is_alpha(str[i])) {
            length = get_word_length(str, i);
            temp[j] = malloc(sizeof(char) * (length + 1));
            my_strncpy(temp[j], &str[i], length);
            temp[j][length] = '\0';
            j++;
            i += length - 1;
        }
    }
    temp[j] = NULL;
    return temp;
}
