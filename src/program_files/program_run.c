/*
** EPITECH PROJECT, 2025
** program_run.c
** File description:
** Drawing and main loop functions
*/

#include "my.h"

/*
** Draw a hitbox rectangle with colored outline.
** Green for planes (type 2), red for towers (type 1).
*/
static void draw_hitbox(app_t *app, sfFloatRect *hitbox, int type)
{
    sfRectangleShape *rect;
    sfVector2f size;
    sfVector2f pos;
    sfColor color;

    if (!app || !hitbox || !app->window)
        return;
    rect = sfRectangleShape_create();
    size = (sfVector2f){hitbox->width, hitbox->height};
    pos = (sfVector2f){hitbox->left, hitbox->top};
    color = (type == 2) ? sfGreen : sfRed;
    sfRectangleShape_setSize(rect, size);
    sfRectangleShape_setPosition(rect, pos);
    sfRectangleShape_setOutlineColor(rect, color);
    sfRectangleShape_setFillColor(rect, sfTransparent);
    sfRectangleShape_setOutlineThickness(rect, 2.0f);
    sfRenderWindow_drawRectangleShape(app->window, rect, NULL);
    sfRectangleShape_destroy(rect);
}

void draw_tower_area(app_t *app, node_t *node)
{
    sfCircleShape *circle;
    sfVector2f circle_pos;

    if (!app || !node || !app->window)
        return;
    circle = sfCircleShape_create();
    circle_pos = (sfVector2f){node->area.left, node->area.top};
    sfCircleShape_setRadius(circle, node->radius);
    sfCircleShape_setPosition(circle, circle_pos);
    sfCircleShape_setFillColor(circle, sfTransparent);
    sfCircleShape_setOutlineColor(circle, sfGreen);
    sfCircleShape_setOutlineThickness(circle, 2.0f);
    sfRenderWindow_drawCircleShape(app->window, circle, NULL);
    sfCircleShape_destroy(circle);
}

/*
** Convert positive integer to string by filling digits backwards.
*/
static void int_to_string_helper(int num, char *str, int len)
{
    int i;

    str[len] = '\0';
    for (i = len - 1; i >= 0; i--) {
        str[i] = (num % 10) + '0';
        num /= 10;
    }
}

/*
** Convert integer to string representation.
*/
static void int_to_string(int num, char *str)
{
    int len = 0;
    int temp = num;

    if (!str)
        return;
    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }
    while (temp > 0) {
        len++;
        temp /= 10;
    }
    int_to_string_helper(num, str, len);
}

void draw_timer(app_t *app)
{
    sfTime elapsed;
    int seconds;
    char timer_text[64];

    if (!app || !app->sim_clock)
        return;
    elapsed = sfClock_getElapsedTime(app->sim_clock);
    seconds = (int)sfTime_asSeconds(elapsed);
    int_to_string(seconds, timer_text);
    print_framerate();
}

void draw_sprite_if_visible(app_t *app, node_t *node)
{
    if (!node || !node->sprite || !app->show_sprites)
        return;
    if (node->type != 2 || node->has_taken_off)
        sfRenderWindow_drawSprite(app->window, node->sprite, NULL);
}

void draw_hitbox_if_visible(app_t *app, node_t *node)
{
    if (!node || !app->show_hitboxes)
        return;
    if (node->type == 2 && node->has_taken_off)
        draw_hitbox(app, &node->hitbox, node->type);
}

static int is_valid_node_pointer(node_t *node, app_t *app)
{
    node_t *check;

    if (!node || !app)
        return 0;
    check = app->nodes;
    while (check) {
        if (check == node)
            return 1;
        check = check->next;
    }
    return 0;
}
