#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <raylib.h>
#include "dsa.h"

static int width = 800;
static int height = 600;

DECLARE_DA(char , StringView)
DECLARE_DA(char *, StringBuilder)


int main(int argc, char **argv)
{
    if (argc < 2) {
        TraceLog(LOG_ERROR, "File needs to be provided");
        return 1;
    }

    if (argc > 2) {
        TraceLog(LOG_ERROR, "Only provide one file");
        return 1;
    }

    FILE *fptr = fopen(argv[1], "r");

    if (!fptr) {
        TraceLog(LOG_FATAL, "File is unreadable");
        return 1;
    }

    StringView_DA    *sv = init_StringView_dynamic_array(256);
    StringBuilder_DA *sb = init_StringBuilder_dynamic_array(256);
    // TODO : Null terminate
    char c;
    while ((c = fgetc(fptr)) != EOF) {
        if (c == '\n') {
            if (sv->size > 0) {
                append_StringView_DA(sv, '\0');
                append_StringBuilder_DA(sb, strdup(sv->data));
                sv->size = 0;
            }
        } else {
            append_StringView_DA(sv, c);
        }
    }

    if (sv->size > 0) {
        append_StringView_DA(sv, '\0');
        append_StringBuilder_DA(sb, strdup(sv->data));
    }
    
    InitWindow(width, height, "Bop");
    SetTargetFPS(60);

    static int pos = 0;
    while(!WindowShouldClose()) {
        if (IsKeyPressed(KEY_N)){
            if (pos < 0) pos = 0;
            if (pos + 1 == (int)sb->size) pos = pos;
            else pos += 1;
        }
        if (IsKeyPressed(KEY_P)){
            if (pos <= 0) pos = 0;
            else pos -= 1;
        }
        BeginDrawing();
        ClearBackground(WHITE);
        int fontSize = 30;
        DrawText(get_StringBuilder_DA(sb, pos), 20, 20, fontSize, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
