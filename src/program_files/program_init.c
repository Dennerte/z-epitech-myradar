/*
** EPITECH PROJECT, 2025
** init_program.c
** File description:
** main initialiser of the gamefiles
*/

#include "my.h"

/*
** Initialize the SFML window for the application.
** returns pointer to app_t on success, NULL on failure.
*/
static app_t *init_window(app_t *app, sfVideoMode const *vmode)
{
    if (!app)
        return NULL;
    app->window = sfRenderWindow_create(*vmode, "my_radar", sfClose, NULL);
    if (!app->window) {
        free(app);
        return NULL;
    }
    sfRenderWindow_setFramerateLimit(app->window, 60);
    return app;
}

/*
** Initializes the clock for the application.
** returns pointer to app_t on success, NULL on failure.
*/
static app_t *init_clock(app_t *app)
{
    app->clock = sfClock_create();
    if (!app->clock) {
        sfRenderWindow_destroy(app->window);
        free(app);
        return NULL;
    }
    return app;
}

/*
** Initialize simulation clock for the application.
** returns pointer to app_t on success, NULL on failure.
*/
static app_t *init_sim_clock(app_t *app)
{
    app->sim_clock = sfClock_create();
    if (!app->sim_clock) {
        sfRenderWindow_destroy(app->window);
        sfClock_destroy(app->clock);
        free(app);
        return NULL;
    }
    return app;
}

/*
** Initialize background sprite and texture.
** returns void.
*/
static void init_background(app_t *app)
{
    if (!app)
        return;
    app->bg_texture = sfTexture_createFromFile(
        "assets/Bg/my_radar_bg.png", NULL);
    if (app->bg_texture) {
        app->bg_sprite = sfSprite_create();
        sfSprite_setTexture(app->bg_sprite, app->bg_texture, sfTrue);
    } else {
        app->bg_sprite = NULL;
    }
}

/*
** Initialize all components of the application.
** returns pointer to app_t on success, NULL on failure.
*/
static app_t *init_all_components(app_t *app, sfVideoMode *vmode)
{
    app = init_window(app, vmode);
    if (!app)
        return NULL;
    app = init_clock(app);
    if (!app)
        return NULL;
    app = init_sim_clock(app);
    if (!app)
        return NULL;
    init_background(app);
    app->show_hitboxes = 1;
    app->show_sprites = 1;
    return app;
}

/*
** Initialize the entire application.
** returns pointer to app_t on success, NULL on failure.
*/
app_t *init_program(void)
{
    app_t *app = malloc(sizeof(app_t));
    sfVideoMode vmode = {1920, 1080, 32};

    if (!app)
        return NULL;
    srand(time(NULL));
    memset(app, 0, sizeof(app_t));
    return init_all_components(app, &vmode);
}
