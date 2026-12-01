/*
** EPITECH PROJECT, 2025
** program_movement.c
** File description:
** Movement and position update functions
*/

#include "my.h"

/*
** Checks if the plane has reached its desitination.
** returns distance.
*/
static int has_reached_destination(node_t *node)
{
    float dx;
    float dy;
    float distance;

    if (!node)
        return 0;
    if (node->type != 2)
        return 0;
    dx = node->destination.x - node->position.x;
    dy = node->destination.y - node->position.y;
    distance = sqrtf(dx * dx + dy * dy);
    return distance < 5.0f;
}

static void apply_movement(node_t *current, float move_distance,
    float distance, app_t *app)
{
    if (!current || !app)
        return;
    if (move_distance >= distance) {
        current->position.x = current->destination.x;
        current->position.y = current->destination.y;
    } else {
        current->position.x += current->velocity.x * app->dt;
        current->position.y += current->velocity.y * app->dt;
    }
}

static void update_sprite_and_hitbox(node_t *current)
{
    sfSprite_setPosition(current->sprite, current->position);
    current->hitbox.left = current->position.x;
    current->hitbox.top = current->position.y;
}

static void update_node_position(node_t *current, app_t *app)
{
    float dx;
    float dy;
    float distance;
    float move_distance;

    if (!current || !app || !current->has_taken_off)
        return;
    if (current->velocity.x == 0 && current->velocity.y == 0)
        return;
    dx = current->destination.x - current->position.x;
    dy = current->destination.y - current->position.y;
    distance = sqrtf(dx * dx + dy * dy);
    move_distance = sqrtf(current->velocity.x * current->velocity.x +
        current->velocity.y * current->velocity.y) * app->dt;
    apply_movement(current, move_distance, distance, app);
    update_sprite_and_hitbox(current);
}

static void handle_takeoff_delay(node_t *current, app_t *app)
{
    if (!current || !app)
        return;
    if (current->type != 2 || current->has_taken_off)
        return;
    current->delay_elapsed += app->dt;
    if (current->delay_elapsed >= current->delay)
        current->has_taken_off = 1;
}

static void handle_reached_destination(app_t *app, node_t **current,
    node_t **prev)
{
    node_t *next = (*current)->next;

    if (*prev)
        (*prev)->next = next;
    else
        app->nodes = next;
    node_destroy(*current);
    *current = next;
}

/*
** Update positions of all objects based on their velocities and handle delays.
** returns nothing.
*/
void update_positions(app_t *app, node_t *node)
{
    node_t *current = node;
    node_t *prev = NULL;
    node_t *next;

    if (!app)
        return;
    while (current) {
        next = current->next;
        handle_takeoff_delay(current, app);
        update_node_position(current, app);
        if (has_reached_destination(current)) {
            handle_reached_destination(app, &current, &prev);
            continue;
        }
        prev = current;
        current = next;
    }
}
