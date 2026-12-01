/*
** EPITECH PROJECT, 2025
** quadrant_utils.c
** File description:
** Quadrant classification utilities
*/

#include "my.h"

static void add_to_quadrant1(node_t *current, app_t *app, node_t **q1_tail)
{
    if (!current || !app || !q1_tail)
        return;
    current->area_num = 1;
    if (!app->quadrant1) {
        app->quadrant1 = current;
        *q1_tail = current;
    } else {
        (*q1_tail)->q1_next = current;
        *q1_tail = current;
    }
}

static void add_to_quadrant2(node_t *current, app_t *app, node_t **q2_tail)
{
    if (!current || !app || !q2_tail)
        return;
    current->area_num = 2;
    if (!app->quadrant2) {
        app->quadrant2 = current;
        *q2_tail = current;
    } else {
        (*q2_tail)->q2_next = current;
        *q2_tail = current;
    }
}

static void add_to_quadrant3(node_t *current, app_t *app, node_t **q3_tail)
{
    if (!current || !app || !q3_tail)
        return;
    current->area_num = 3;
    if (!app->quadrant3) {
        app->quadrant3 = current;
        *q3_tail = current;
    } else {
        (*q3_tail)->q3_next = current;
        *q3_tail = current;
    }
}

static void add_to_quadrant4(node_t *current, app_t *app, node_t **q4_tail)
{
    if (!current || !app || !q4_tail)
        return;
    current->area_num = 4;
    if (!app->quadrant4) {
        app->quadrant4 = current;
        *q4_tail = current;
    } else {
        (*q4_tail)->q4_next = current;
        *q4_tail = current;
    }
}

static void reset_quadrant_links(node_t *node)
{
    if (!node)
        return;
    node->q1_next = NULL;
    node->q2_next = NULL;
    node->q3_next = NULL;
    node->q4_next = NULL;
}

static void classify_by_position(node_t *current, app_t *app,
    quadrant_tails_t *tails)
{
    int is_left;
    int is_top;

    if (!current || !app || !tails)
        return;
    is_left = (current->position.x < tails->w_x);
    is_top = (current->position.y < tails->w_y);
    if (is_left && is_top)
        add_to_quadrant1(current, app, tails->q1_tail);
    if (!is_left && is_top)
        add_to_quadrant2(current, app, tails->q2_tail);
    if (is_left && !is_top)
        add_to_quadrant3(current, app, tails->q3_tail);
    if (!is_left && !is_top)
        add_to_quadrant4(current, app, tails->q4_tail);
}

static void classify_node(node_t *current, app_t *app,
    quadrant_tails_t *tails)
{
    reset_quadrant_links(current);
    classify_by_position(current, app, tails);
}

static void init_quadrants(app_t *app)
{
    if (!app)
        return;
    app->quadrant1 = NULL;
    app->quadrant2 = NULL;
    app->quadrant3 = NULL;
    app->quadrant4 = NULL;
}

void check_area(node_t *node, app_t *app)
{
    node_t *current = node;
    node_t *q1_tail = NULL;
    node_t *q2_tail = NULL;
    node_t *q3_tail = NULL;
    node_t *q4_tail = NULL;
    int w_x = 1920 / 2;
    int w_y = 1080 / 2;
    quadrant_tails_t tails = {&q1_tail, &q2_tail, &q3_tail, &q4_tail,
        w_x, w_y};

    if (!node || !app)
        return;
    init_quadrants(app);
    while (current) {
        classify_node(current, app, &tails);
        current = current->next;
    }
}
