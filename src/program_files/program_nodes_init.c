/*
** EPITECH PROJECT, 2025
** program_nodes_init.c
** File description:
** Node initialization and resource management
*/

#include "my.h"

static node_t *create_node_base(app_t *app)
{
    node_t *node;

    node = malloc(sizeof(node_t));
    if (!node)
        return NULL;
    memset(node, 0, sizeof(node_t));
    node->magic = 0x12345678;
    node->base = app;
    return node;
}

static node_t *load_textures(node_t *node, const char *texture_path)
{
    node->texture = sfTexture_createFromFile(texture_path, NULL);
    if (!node->texture) {
        free(node);
        return NULL;
    }
    node->sprite = sfSprite_create();
    if (!node->sprite) {
        sfTexture_destroy(node->texture);
        free(node);
        return NULL;
    }
    sfSprite_setTexture(node->sprite, node->texture, sfTrue);
    return node;
}

node_t *init_node_resources(app_t *app, const char *texture_path)
{
    node_t *node;

    if (!app || !texture_path)
        return NULL;
    node = create_node_base(app);
    if (!node)
        return NULL;
    return load_textures(node, texture_path);
}

node_t *create_node(app_t *app, const char *texture_path, int model_type,
    char *buffer)
{
    node_t *node;

    if (!app || !texture_path || !buffer)
        return NULL;
    node = init_node_resources(app, texture_path);
    if (!node)
        return NULL;
    if (!create_node_helper(app, node, model_type, buffer)) {
        sfSprite_destroy(node->sprite);
        sfTexture_destroy(node->texture);
        free(node);
        return NULL;
    }
    return node;
}
