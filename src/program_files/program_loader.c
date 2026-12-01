/*
** EPITECH PROJECT, 2025
** program_loader.c
** File description:
** File loading and parsing functions
*/

#include "my.h"

/*
** Process a single line from the file to create a node.
** returns void.
*/
static void process_line(app_t *app, char *line, ssize_t nread)
{
    if (!app || !line)
        return;
    if (nread == 0)
        return;
    if (line[0] == 'T')
        create_node(app, "assets/tower.png", 1, line);
    if (line[0] == 'P' || line[0] == 'A')
        create_node(app, "assets/plane.png", 2, line);
}

/*
** Process the buffer to extract lines and handle them.
** updates start index to the position after the last processed line.
** returns void.
*/
static void process_buffer(app_t *app, char *buffer, int *start, int end)
{
    int i;

    if (!app || !buffer || !start)
        return;
    for (i = *start; i < end; i++) {
        if (buffer[i] == '\n') {
            buffer[i] = '\0';
            process_line(app, &buffer[*start], i - *start);
            *start = i + 1;
        }
    }
}

/*
** Copiers the leftover.
** returns void.
*/
static void copy_leftover(char *buffer, char *leftover, int leftover_len)
{
    if (!buffer || !leftover)
        return;
    if (leftover_len > 0)
        my_strncpy(leftover, buffer, leftover_len);
    my_strncpy(buffer, leftover, leftover_len);
}

static void process_read_data(app_t *app, buffer_data_t *data,
    int bytes_read, int *start)
{
    data->buffer[bytes_read + data->leftover_len] = '\0';
    *start = 0;
    process_buffer(app, data->buffer, start,
        bytes_read + data->leftover_len);
    data->leftover_len = (bytes_read + data->leftover_len) - *start;
    copy_leftover(&data->buffer[*start], data->leftover,
        data->leftover_len);
}

static void read_loop(app_t *app, int fd, buffer_data_t *data)
{
    int bytes_read;
    int start;

    if (!app || !data || fd < 0)
        return;
    bytes_read = read(fd, data->buffer + data->leftover_len,
        4096 - data->leftover_len - 1);
    while (bytes_read > 0) {
        process_read_data(app, data, bytes_read, &start);
        bytes_read = read(fd, data->buffer + data->leftover_len,
            4096 - data->leftover_len - 1);
    }
}

static void process_file_data(app_t *app, char **argv, int fd,
    buffer_data_t *data)
{
    read_loop(app, fd, data);
    if (data->leftover_len > 0) {
        data->buffer[data->leftover_len] = '\0';
        process_line(app, data->buffer, data->leftover_len);
    }
    close(fd);
}

void read_object_file(app_t *app, char **argv)
{
    int fd;
    buffer_data_t data;

    if (!app || !argv || !argv[1])
        return;
    data.leftover_len = 0;
    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        write(2, "Error: Could not open file\\n", 27);
        return;
    }
    process_file_data(app, argv, fd, &data);
}
