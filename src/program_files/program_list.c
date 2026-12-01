/*
** EPITECH PROJECT, 2025
** program_list.c
** File description:
** Linked list utility functions
*/

#include "my.h"

/*
** Add a node to the end of the linked list.
** returns void.
*/
void add_to_nodelist(app_t *app, node_t *node)
{
    node_t *current;

    if (!app || !node)
        return;
    node->next = NULL;
    if (!app->nodes) {
        app->nodes = node;
        node->head = node;
        return;
    }
    node->head = app->nodes;
    current = app->nodes;
    while (current->next)
        current = current->next;
    current->next = node;
}
