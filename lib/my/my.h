/*
** EPITECH PROJECT, 2025
** Main header - Game template
** File description:
** Central include for all game components
*/

#ifndef MY_H
    #define MY_H

    #include <unistd.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <fcntl.h>
    #include <time.h>
    #include <string.h>
    #include <math.h>
    #include <SFML/Graphics.h>
    #include <SFML/Audio.h>
    #include <SFML/System.h>

typedef struct app_s app_t;
typedef struct node_s node_t;

/*
** Helper structure for quadrant classification
*/
typedef struct quadrant_tails_s {
    node_t **q1_tail;
    node_t **q2_tail;
    node_t **q3_tail;
    node_t **q4_tail;
    int w_x;
    int w_y;
} quadrant_tails_t;

/*
** Unified node structure for all entities
*/
typedef struct node_s {
    int magic;
    app_t *base;
    sfSprite *sprite;
    sfTexture *texture;
    sfVector2f position;
    sfVector2f velocity;
    sfVector2f destination;
    float radius;
    float delay;
    float delay_elapsed;
    sfFloatRect hitbox;
    sfIntRect area;
    int area_num;
    int type;
    int has_taken_off;
    node_t *head;
    node_t *next;
    node_t *q1_next;
    node_t *q2_next;
    node_t *q3_next;
    node_t *q4_next;
} node_t;

/*
** Application struct (holds window, clock, dt and node list head)
*/
typedef struct app_s {
    sfRenderWindow *window;
    sfClock *clock;
    sfClock *sim_clock;
    float dt;
    sfFloatRect bounds;
    int show_hitboxes;
    int show_sprites;
    sfSprite *bg_sprite;
    sfTexture *bg_texture;
    node_t *nodes;
    node_t *quadrant1;
    node_t *quadrant2;
    node_t *quadrant3;
    node_t *quadrant4;
} app_t;

typedef struct buffer_data_s {
    char buffer[4096];
    char leftover[4096];
    int leftover_len;
} buffer_data_t;

int my_getnbr(char const *str);
char **my_str_to_word_array(char const *str);
char *my_strncpy(char *dest, char const *src, int n);
app_t *init_program(void);
void main_loop(app_t *app, char **argv);
void clean_up(app_t *app);
void handle_events(app_t *app);
void node_destroy(node_t *node);
void draw(app_t *app);
void update_positions(app_t *app, node_t *node);
void read_object_file(app_t *app, char **argv);
node_t *create_node(app_t *app, const char *texture_path, int model_type,
    char *buffer);
void check_planes_list(node_t *node, app_t *app);
void print_framerate(void);
void check_area(node_t *node, app_t *app);
int is_intersecting_hitbox(node_t *n1, node_t *n2);
void add_to_nodelist(app_t *app, node_t *node);
void edge_detection(node_t *current, float diameter, app_t *app);
node_t *get_quadrant_list(app_t *app, int quadrant);
node_t *get_next_in_quadrant(node_t *node, int quadrant);
int should_check_collision(node_t *current, node_t *other);
int are_planes_colliding(node_t *plane1, node_t *plane2);
int handle_plane_collisions(node_t *plane, app_t *app);
int create_node_helper(app_t *app, node_t *node, int model_type,
    char *buffer);
void draw_sprite_if_visible(app_t *app, node_t *node);
void draw_hitbox_if_visible(app_t *app, node_t *node);
void draw_tower_area(app_t *app, node_t *node);
void draw_timer(app_t *app);

#endif
