/*
** EPITECH PROJECT, 2025
** CSFML main
** File description:
** .
*/

#include "my.h"

void display_help(void)
{
    write(1, "USAGE\n", 6);
    write(1, "\t./my_radar [file]\n", 19);
    write(1, "\nDESCRIPTION\n", 13);
    write(1, "\tfile\tfile describing the simulation\n", 38);
}

void print_framerate(void)
{
}

/*
** Check command-line arguments for help flag.
** returns 1 if help flag is present, 0 otherwise.
*/
static int check_arguments(int argc, char **argv)
{
    if (argc == 2 &&
        argv[1][0] == '-' &&
        argv[1][1] == 'h' &&
        argv[1][2] == '\0') {
        display_help();
        return 1;
    }
    return 0;
}

/*
** Main entry point of the application.
** returns 0 on success, 84 on failure.
*/
int main(int argc, char **argv)
{
    app_t *app;

    if (check_arguments(argc, argv))
        return 0;
    if (argc != 2) {
        write(2, "Usage: ./my_radar [file_path]\n", 31);
        return 84;
    }
    app = init_program();
    if (!app)
        return 84;
    main_loop(app, argv);
    clean_up(app);
    return 0;
}
