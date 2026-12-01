/*
** EPITECH PROJECT, 2025
** program_events.c
** File description:
** Handles all the events during the running of the game
*/

#include "my.h"

/*
** Handle all events in the application window.
** returns nothing.
*/
void handle_events(app_t *app)
{
    sfEvent event;

    if (!app || !app->window)
        return;
    while (sfRenderWindow_pollEvent(app->window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(app->window);
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape)
            sfRenderWindow_close(app->window);
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyL)
            app->show_hitboxes = !app->show_hitboxes;
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyS)
            app->show_sprites = !app->show_sprites;
    }
}
