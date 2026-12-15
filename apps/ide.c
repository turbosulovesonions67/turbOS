#include "apps/ide.h"
#include "apps/editor.h"
#include "gui/gfx.h"
#include "kernel/state.h"

#define IDE_PURPLE GFX_RGB(124, 58, 237)
#define IDE_TEXT GFX_RGB(20, 20, 20)

static void ide_line(int x, int y, int s, int x0, int y0, int x1, int y1)
{
    gfx_line(x + app_icon_sc(x0, s), y + app_icon_sc(y0, s),
             x + app_icon_sc(x1, s), y + app_icon_sc(y1, s), APP_WHITE);
}

static void ide_icon(int x, int y, int s)
{
    app_icon_box(x, y, s, 1, 1, 30, 30, IDE_PURPLE);
    ide_line(x, y, s, 10, 11, 5, 16);
    ide_line(x, y, s, 5, 16, 10, 21);
    ide_line(x, y, s, 11, 11, 6, 16);
    ide_line(x, y, s, 6, 16, 11, 21);
    ide_line(x, y, s, 22, 11, 27, 16);
    ide_line(x, y, s, 27, 16, 22, 21);
    ide_line(x, y, s, 21, 11, 26, 16);
    ide_line(x, y, s, 26, 16, 21, 21);
    app_icon_box(x, y, s, 15, 9, 2, 13, APP_WHITE);
    app_icon_box(x, y, s, 13, 13, 6, 2, APP_WHITE);
    app_icon_box(x, y, s, 17, 20, 3, 2, APP_WHITE);
}

static void ide_draw(int x, int y, int w, int h)
{
    editor_draw(x, y, w, h);
    gfx_draw_text(x + w - 138, y + 11, "Turbix IDE", IDE_TEXT);
    ide_icon(x + w - 40, y + 5, 28);
}

static void ide_key(int key)
{
    current_screen = SCREEN_EDITOR;
    handle_editor_key(key);
    current_screen = SCREEN_IDE;
}

const app_t ide_app =
{
    SCREEN_IDE, "Turbix IDE", "Turbix",
    ide_draw, editor_mouse,
    ide_key, ide_icon,
    0, 0, APP_TICK_VISIBLE,
    0, 0
};
