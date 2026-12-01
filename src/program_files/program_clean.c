/*
** EPITECH PROJECT, 2025
** program_clean.c
** File description:
** Deletes and free's nodes and app
*/

#include "my.h"

/*
** Destroy and free a node and its resources.
** returns void.
*/
void node_destroy(node_t *node)
{
    if (!node)
        return;
    if (node->magic != 0x12345678)
        return;
    node->magic = 0;
    if (node->sprite)
        sfSprite_destroy(node->sprite);
    if (node->texture)
        sfTexture_destroy(node->texture);
    free(node);
}

/*
** Clean up all nodes in the linked list.
** returns void.
*/
static void clean_nodes(node_t *nodes)
{
    node_t *current = nodes;
    node_t *next;

    while (current) {
        next = current->next;
        node_destroy(current);
        current = next;
    }
}

/*
** Clean up the application and free all resources.
** returns void.
*/
void clean_up(app_t *app)
{
    if (!app)
        return;
    if (app->window)
        sfRenderWindow_destroy(app->window);
    if (app->clock)
        sfClock_destroy(app->clock);
    if (app->sim_clock)
        sfClock_destroy(app->sim_clock);
    if (app->bg_sprite)
        sfSprite_destroy(app->bg_sprite);
    if (app->bg_texture)
        sfTexture_destroy(app->bg_texture);
    clean_nodes(app->nodes);
    free(app);
}
