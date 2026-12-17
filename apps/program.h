#ifndef TURBOS_PROGRAM_H
#define TURBOS_PROGRAM_H

#include "apps/app.h"

extern const app_t program_app;
extern int program_active;

void program_open(const char *title);
void program_print(const char *line);

#endif
