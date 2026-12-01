/*
** EPITECH PROJECT, 2025
** program_nodes.c
** File description:
** Node creation and configuration functions
*/

#include "my.h"

/*
** Calculate and set velocity vector based on destination.
*/
static void calculate_plane_velocity(node_t *node, char **params)
{
    float dx;
    float dy;
    float distance;

    dx = node->destination.x - node->position.x;
    dy = node->destination.y - node->position.y;
    distance = sqrtf(dx * dx + dy * dy);
    if (distance > 0) {
        node->velocity.x = (dx / distance) * my_getnbr(params[5]);
        node->velocity.y = (dy / distance) * my_getnbr(params[5]);
    } else {
        node->velocity = (sfVector2f){0, 0};
    }
}

/*
** Set plane position, delay and base properties from parsed parameters.
*/
static void set_plane_positions(node_t *node, char **params)
{
    node->position = (sfVector2f){my_getnbr(params[1]),
        my_getnbr(params[2])};
    node->destination = (sfVector2f){my_getnbr(params[3]),
        my_getnbr(params[4])};
    node->delay = (float)my_getnbr(params[6]);
    node->delay_elapsed = 0;
    node->has_taken_off = 0;
    node->radius = 10;
    node->area_num = 0;
    node->type = 2;
    calculate_plane_velocity(node, params);
}

/*
** Configure plane sprite position, scale and hitbox.
*/
static void set_plane_sprite(node_t *node, float scale_x, float scale_y)
{
    sfVector2u texture_size;

    if (!node || !node->sprite || !node->texture)
        return;
    sfSprite_setPosition(node->sprite, node->position);
    sfSprite_setScale(node->sprite, (sfVector2f){scale_x, scale_y});
    texture_size = sfTexture_getSize(node->texture);
    node->hitbox.width = 20;
    node->hitbox.height = 20;
    node->hitbox.left = node->position.x;
    node->hitbox.top = node->position.y;
}

/*
** Configure all plane settings from buffer string.
*/
static int plane_settings(node_t *node, char *buffer)
{
    float scale_x = 0.1f;
    float scale_y = 0.1f;
    char **params = my_str_to_word_array(buffer);

    if (!params || !params[1] || !params[2] || !params[3] || !params[4] ||
        !params[5] || !params[6])
        return 0;
    set_plane_positions(node, params);
    set_plane_sprite(node, scale_x, scale_y);
    return 1;
}

/*
** Set tower hitbox and circular area bounds.
*/
static void set_tower_bounds(node_t *node, float scale_x, float scale_y)
{
    sfVector2u texture_size;

    if (!node || !node->texture)
        return;
    texture_size = sfTexture_getSize(node->texture);
    node->hitbox.width = texture_size.x * scale_x;
    node->hitbox.height = texture_size.y * scale_y;
    node->hitbox.left = node->position.x;
    node->hitbox.top = node->position.y;
    node->area.left = node->position.x + (node->hitbox.width / 2) -
        node->radius;
    node->area.top = node->position.y + (node->hitbox.height / 2) -
        node->radius;
}

/*
** Configure all tower settings from buffer string.
*/
static int tower_settings(node_t *node, char *buffer)
{
    float scale_x = 0.1f;
    float scale_y = 0.1f;
    char **params = my_str_to_word_array(buffer);

    if (!params || !params[1] || !params[2] || !params[3])
        return 0;
    node->position = (sfVector2f){my_getnbr(params[1]), my_getnbr(params[2])};
    node->velocity = (sfVector2f){0, 0};
    node->radius = my_getnbr(params[3]);
    node->area_num = 0;
    node->type = 1;
    sfSprite_setPosition(node->sprite, node->position);
    sfSprite_setScale(node->sprite, (sfVector2f){scale_x, scale_y});
    set_tower_bounds(node, scale_x, scale_y);
    return 1;
}

int create_node_helper(app_t *app, node_t *node, int model_type,
    char *buffer)
{
    if (!node)
        return 0;
    switch (model_type) {
        case 1:
            if (!tower_settings(node, buffer))
                return 0;
            break;
        case 2:
            if (!plane_settings(node, buffer))
                return 0;
            break;
        default:
            return 0;
    }
    add_to_nodelist(app, node);
    return 1;
}
