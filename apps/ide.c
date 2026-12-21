#include "apps/ide.h"
#include "apps/editor.h"
#include "apps/terminal.h"
#include "fs/vfs.h"
#include "gui/gfx.h"
#include "kernel/state.h"

#define IDE_PURPLE GFX_RGB(124, 58, 237)
#define IDE_TEXT GFX_RGB(20, 20, 20)
#define IDE_STR GFX_RGB(22, 128, 60)
#define IDE_NUM GFX_RGB(200, 100, 0)
#define IDE_BTN GFX_RGB(225, 225, 225)
#define IDE_EDGE GFX_RGB(210, 210, 210)
#define IDE_CON_BG GFX_RGB(24, 24, 24)
#define IDE_CON_DIM GFX_RGB(140, 140, 140)
#define IDE_CON_H 124
#define IDE_BTN_W 80
#define IDE_BTN_H 26

static char ide_tex[32];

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

static void ide_button(int x, int y, const char *label, uint32_t fill, uint32_t ink)
{
    gfx_fill_rect(x, y, IDE_BTN_W, IDE_BTN_H, fill);
    gfx_rect_outline(x, y, IDE_BTN_W, IDE_BTN_H, IDE_EDGE);
    gfx_draw_text(x + (IDE_BTN_W - gfx_text_width(label)) / 2, y + 5, label, ink);
}

static void ide_console(int x, int y, int w)
{
    int rows = (IDE_CON_H - 28) / 18;
    int first = output_lines > rows ? output_lines - rows : 0;
    int i;

    gfx_fill_rect(x, y, w, IDE_CON_H, IDE_CON_BG);
    gfx_draw_text(x + 12, y + 6, "Output", IDE_CON_DIM);

    for(i = first; i < output_lines; i++)
        term_line(x + 12, y + 28 + (i - first) * 18, terminal_output[i], 0, (w - 24) / 8);
}

static void ide_exec(const char *verb, const char *name)
{
    char command[80];
    int i = 0;
    int j = 0;

    while(verb[j])
        command[i++] = verb[j++];

    for(j = 0; name[j] && i < 79; j++)
        command[i++] = name[j];

    command[i] = 0;
    terminal_exec(command);
}

static int ide_build(void)
{
    int n = 0;

    if(!editor_file || !editor_is_tix(editor_file->name))
    {
        terminal_print("ide: open a .tix file first");
        return 0;
    }

    for(; editor_file->name[n]; n++)
        ide_tex[n] = editor_file->name[n];

    ide_tex[n] = 0;
    ide_tex[n - 2] = 'e';
    editor_save();
    fm_dir = editor_file->parent;
    ide_exec("turbix -c ", editor_file->name);
    return vfs_find(fm_dir, ide_tex) != 0;
}

static int is_letter(char c)
{
    return c >= 'a' && c <= 'z';
}

static int word_is(const char *p, int n, const char *w)
{
    int i = 0;

    while(i < n && w[i] && p[i] == w[i])
        i++;

    return i == n && !w[i];
}

static uint32_t ide_color(const char *line, int col)
{
    static const char *const words[] =
    {
        "program", "start", "end", "main", "loop", "text", "beep", "window"
    };
    int quotes = 0;
    int s = col;
    int e = col;
    int i;

    for(i = 0; i < col; i++)
        quotes += line[i] == '"';

    if((quotes & 1) || line[col] == '"')
        return IDE_STR;

    if(line[col] >= '0' && line[col] <= '9')
        return IDE_NUM;

    if(!is_letter(line[col]))
        return IDE_TEXT;

    while(s > 0 && is_letter(line[s - 1]))
        s--;

    while(e < MAX_COLS && is_letter(line[e]))
        e++;

    for(i = 0; i < 8; i++)
        if(word_is(line + s, e - s, words[i]))
            return IDE_PURPLE;

    return IDE_TEXT;
}

static void ide_new(void)
{
    static const char starter[] =
        "program start\nmain():\n    window(\"Hello\")\n"
        "    text(\"Hello, turbOS!\")\n    beep(440,200)\n"
        "loop end\nprogram end\n";
    char name[] = "new1.tix";
    vfs_node_t *file;
    int n;

    while(vfs_find(fm_dir, name) && name[3] < '9')
        name[3]++;

    file = vfs_find(fm_dir, name) ? 0 : vfs_create_file(fm_dir, name);

    if(!file)
    {
        terminal_print("ide: cannot create a new file");
        return;
    }

    for(n = 0; starter[n]; n++)
        file->data[n] = starter[n];

    file->size = (unsigned int)n;
    vfs_write(file);
    editor_open_file(file);
}

static void ide_draw(int x, int y, int w, int h)
{
    editor_color = ide_color;
    editor_draw(x, y, w, h - IDE_CON_H);
    editor_color = 0;
    ide_button(x + 280, y + 6, "Build", IDE_BTN, IDE_TEXT);
    ide_button(x + 368, y + 6, "Run", IDE_PURPLE, APP_WHITE);
    ide_button(x + 456, y + 6, "New", IDE_BTN, IDE_TEXT);
    ide_icon(x + w - 40, y + 5, 28);
    ide_console(x, y + h - IDE_CON_H, w);
}

static int ide_hit(int mx, int my, int x, int y)
{
    return mx >= x && mx < x + IDE_BTN_W && my >= y && my < y + IDE_BTN_H;
}

static void ide_mouse(int x, int y, int w, int h, int mx, int my)
{
    if(my >= y + h - IDE_CON_H)
        return;

    if(ide_hit(mx, my, x + 280, y + 6))
        ide_build();
    else if(ide_hit(mx, my, x + 368, y + 6))
    {
        if(ide_build())
            ide_exec("run ", ide_tex);
    }
    else if(ide_hit(mx, my, x + 456, y + 6))
        ide_new();
    else
        editor_mouse(x, y, w, h - IDE_CON_H, mx, my);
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
    ide_draw, ide_mouse,
    ide_key, ide_icon,
    0, 0, APP_TICK_VISIBLE,
    0, 0
};
