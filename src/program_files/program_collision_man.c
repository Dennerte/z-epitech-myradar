/*
** EPITECH PROJECT, 2025
** program_collision_mgmt.c
** File description:
** Collision management and plane processing
*/

#include "my.h"

/*
** Remove and destroy a collided plane from the list.
** Returns node_t.
*/
static node_t *handle_collision_removal(node_t *current, node_t *prev,
    node_t *next, app_t *app)
{
    if (prev)
        prev->next = next;
    else
        app->nodes = next;
    node_destroy(current);
    return next;
}

/*
** Check collisions among all planes in the node list.
** Only planes outside tower ranges can collide with each other.
** returns void.
*/
void check_planes_list(node_t *node, app_t *app)
{
    node_t *current;
    node_t *prev;
    node_t *next;
    int collision;

    if (!node)
        return;
    prev = NULL;
    current = app->nodes;
    while (current) {
        next = current->next;
        collision = (current->type == 2 && current->has_taken_off) ?
            handle_plane_collisions(current, app) : 0;
        if (collision)
            current = handle_collision_removal(current, prev, next, app);
        else {
            prev = current;
            current = next;
        }
    }
}

/*
** Check if two hitboxes intersect.
** returns 1 if they intersect, 0 otherwise.
*/
node_t *get_quadrant_list(app_t *app, int quadrant)
{
    if (!app)
        return NULL;
    if (quadrant < 1 || quadrant > 4)
        return NULL;
    if (quadrant == 1)
        return app->quadrant1;
    if (quadrant == 2)
        return app->quadrant2;
    if (quadrant == 3)
        return app->quadrant3;
    if (quadrant == 4)
        return app->quadrant4;
    return NULL;
}

/*
** Get the next node in the specified quadrant linked list.
** returns pointer to next node, or NULL if none.
*/
node_t *get_next_in_quadrant(node_t *node, int quadrant)
{
    if (!node)
        return NULL;
    if (quadrant < 1 || quadrant > 4)
        return NULL;
    if (quadrant == 1)
        return node->q1_next;
    if (quadrant == 2)
        return node->q2_next;
    if (quadrant == 3)
        return node->q3_next;
    if (quadrant == 4)
        return node->q4_next;
    return NULL;
}

/*
** Determine if collision checks should be performed between two nodes.
** returns 1 if checks should be performed, 0 otherwise.
*/
int should_check_collision(node_t *current, node_t *other)
{
    if (!other || other == current)
        return 0;
    if (other->type != 2 || !other->has_taken_off)
        return 0;
    return 1;
}

/*
** Check if two planes are colliding based on their hitboxes.
** returns 1 if they collide, 0 otherwise.
*/
int are_planes_colliding(node_t *plane1, node_t *plane2)
{
    if (!plane1 || !plane2)
        return 0;
    if (plane1->type != 2 || plane2->type != 2)
        return 0;
    return sfFloatRect_intersects(&plane1->hitbox, &plane2->hitbox, NULL);
}
