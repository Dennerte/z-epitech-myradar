/*
** EPITECH PROJECT, 2025
** program_draw.c
** File description:
** Drawing utilities for entities
*/

#include "my.h"

/*
** Draw a single entity's sprite, hitbox, and tower area if applicable.
** returns void.
*/
static void draw_single_entity(app_t *app, node_t *n_current)
{
    draw_sprite_if_visible(app, n_current);
    draw_hitbox_if_visible(app, n_current);
    if (n_current->type == 1)
        draw_tower_area(app, n_current);
}

/*
** Draw all entities in the application.
** returns void.
*/
void draw_entities(app_t *app, node_t *node)
{
    node_t *n_current;
    node_t *next;
    int valid;

    if (!app)
        return;
    n_current = app->nodes;
    while (n_current) {
        next = n_current->next;
        valid = (n_current->magic == 0x12345678 && n_current->sprite);
        if (valid)
            draw_single_entity(app, n_current);
        n_current = next;
    }
}

/*
** Main drawing function for the application.
** returns void.
*/
void draw(app_t *app)
{
    if (!app)
        return;
    sfRenderWindow_clear(app->window, sfBlack);
    if (app->bg_sprite)
        sfRenderWindow_drawSprite(app->window, app->bg_sprite, NULL);
    draw_entities(app, app->nodes);
    draw_timer(app);
    sfRenderWindow_display(app->window);
}

/*
** Main application loop handling events, updates, and drawing.
** returns void.
*/
void main_loop(app_t *app, char **argv)
{
    if (!app || !argv)
        return;
    read_object_file(app, argv);
    while (sfRenderWindow_isOpen(app->window)) {
        app->dt = sfTime_asSeconds(sfClock_restart(app->clock));
        handle_events(app);
        check_area(app->nodes, app);
        check_planes_list(app->nodes, app);
        update_positions(app, app->nodes);
        draw(app);
    }
}
