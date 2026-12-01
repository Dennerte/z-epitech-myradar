/*
** EPITECH PROJECT, 2025
** collision_utils.c
** File description:
** Collision detection utilities
*/

#include "my.h"

/*
** Check if a plane is inside any tower's range.
** returns 1 if inside, 0 if outside.
*/
static int check_tower_collision(node_t *plane, node_t *tower)
{
    float tower_center_x;
    float tower_center_y;
    float plane_center_x;
    float plane_center_y;
    float distance;

    if (!plane || !tower)
        return 0;
    tower_center_x = tower->position.x + (tower->hitbox.width / 2);
    tower_center_y = tower->position.y + (tower->hitbox.height / 2);
    plane_center_x = plane->position.x + (plane->hitbox.width / 2);
    plane_center_y = plane->position.y + (plane->hitbox.height / 2);
    distance = sqrtf((plane_center_x - tower_center_x) *
        (plane_center_x - tower_center_x) + (plane_center_y -
            tower_center_y) * (plane_center_y - tower_center_y));
    return distance <= tower->radius;
}

/*
** Check if a plane is inside any tower's range.
** returns 1 if inside, 0 if outside.
*/
static int is_inside_tower_range(node_t *plane, node_t *towers)
{
    node_t *tower = towers;

    if (!plane)
        return 0;
    if (plane->type != 2)
        return 0;
    while (tower) {
        if (tower->type == 1 && check_tower_collision(plane, tower))
            return 1;
        tower = tower->next;
    }
    return 0;
}

/*
** Remove a node from the linked list and destroy it.
** returns void.
*/
static void remove_node_from_list(node_t *node, app_t *app)
{
    node_t *current;
    node_t *prev;

    if (!node || !app || !app->nodes)
        return;
    current = app->nodes;
    prev = NULL;
    while (current) {
        if (current != node) {
            prev = current;
            current = current->next;
            continue;
        }
        if (prev)
            prev->next = current->next;
        else
            app->nodes = current->next;
        node_destroy(current);
        return;
    }
}

/*
** Check collisions in a specific quadrant and remove colliding planes.
** returns 1 if a collision was handled, 0 otherwise.
*/
static int check_quadrant_collisions(node_t *current, app_t *app,
    int quadrant)
{
    node_t *other;
    node_t *next_other;
    int valid;
    int collision;

    if (!current || !app)
        return 0;
    other = get_quadrant_list(app, quadrant);
    while (other) {
        next_other = get_next_in_quadrant(other, quadrant);
        valid = should_check_collision(current, other);
        collision = valid && are_planes_colliding(current, other);
        if (collision) {
            remove_node_from_list(other, app);
            return 1;
        }
        other = next_other;
    }
    return 0;
}

/*
** Handle collisions for a specific plane.
** returns 1 if a collision was handled, 0 otherwise.
*/
int handle_plane_collisions(node_t *current, app_t *app)
{
    int current_in_range;
    int i;

    if (!current || !app)
        return 0;
    current_in_range = is_inside_tower_range(current, app->nodes);
    if (current_in_range)
        return 0;
    i = 1;
    while (i <= 4) {
        if (check_quadrant_collisions(current, app, i))
            return 1;
        i++;
    }
    return 0;
}
