#ifndef TURBOS_EDITOR_H
#define TURBOS_EDITOR_H

#include "apps/app.h"

#include "fs/vfs.h"

void draw_editor(void);
void editor_open_file(vfs_node_t *file);
void editor_save(void);
int editor_is_tix(const char *name);
void handle_editor_key(int key);
void editor_draw(int x, int y, int w, int h);
void editor_mouse(int x, int y, int w, int h, int mx, int my);

extern uint32_t (*editor_color)(const char *line, int col);
extern const app_t editor_app;

#endif
