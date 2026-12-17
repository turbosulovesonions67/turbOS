#include "apps/program.h"
#include "gui/gfx.h"
#include "kernel/state.h"

#define PG_BG GFX_RGB(255, 255, 255)
#define PG_ACCENT GFX_RGB(124, 58, 237)
#define PG_TEXT GFX_RGB(20, 20, 20)
#define PG_DIM GFX_RGB(110, 110, 110)
#define PG_ROWS 18
#define PG_COLS 76

int program_active;

static char program_title[32] = "Program";
static char program_lines[PG_ROWS][PG_COLS + 1];
static int program_count;

static void put(char *dst, const char *src, int max)
{
    int i;

    for(i = 0; src[i] && i < max; i++)
        dst[i] = src[i];

    dst[i] = 0;
}

void program_open(const char *title)
{
    put(program_title, title, 31);
    program_count = 0;
    program_active = 1;
    current_screen = SCREEN_PROGRAM;
}

void program_print(const char *line)
{
    int i;

    if(program_count == PG_ROWS)
    {
        for(i = 1; i < PG_ROWS; i++)
            put(program_lines[i - 1], program_lines[i], PG_COLS);

        program_count--;
    }

    put(program_lines[program_count++], line, PG_COLS);
}

static void program_draw(int x, int y, int w, int h)
{
    int i;

    gfx_fill_rect(x, y, w, h, PG_BG);
    gfx_fill_rect(x, y, w, 4, PG_ACCENT);

    if(!program_count)
        gfx_draw_text(x + 16, y + 20, "No program is running.", PG_DIM);

    for(i = 0; i < program_count; i++)
        gfx_draw_text(x + 16, y + 20 + i * 20, program_lines[i], PG_TEXT);
}

static void program_icon(int x, int y, int s)
{
    app_icon_box(x, y, s, 3, 5, 26, 22, APP_WHITE);
    app_icon_box(x, y, s, 3, 5, 26, 6, PG_ACCENT);
    app_icon_box(x, y, s, 7, 15, 14, 2, GFX_RGB(150, 160, 170));
    app_icon_box(x, y, s, 7, 20, 10, 2, GFX_RGB(150, 160, 170));
}

const app_t program_app =
{
    SCREEN_PROGRAM, program_title, "Program",
    program_draw, 0,
    0, program_icon,
    0, 0, APP_TICK_VISIBLE,
    0, 0
};
