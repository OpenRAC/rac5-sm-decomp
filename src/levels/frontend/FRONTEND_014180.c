/* Frontend window state and rendering bindings. */
#define WINDOW_PREPARE func_012108
#define WINDOW_CONTEXT func_019500
#define WINDOW_FRAME D_0012D268
#define WINDOW_CACHED_TEXT D_0012D248
#define WINDOW_MODE D_00030190
#define WINDOW_STYLE D_00030194
#define WINDOW_SAVED_STYLE D_00030198
#define WINDOW_ENABLED D_0003019C
#define WINDOW_FIRST_LINE D_000301A0
#define WINDOW_SECOND_LINE D_000301A4
#define WINDOW_PENDING_INDEX D_000301B0
#define WINDOW_INDEX D_000301B8
#define WINDOW_SIZES D_000301C0
#define WINDOW_HORIZONTAL_OFFSET D_00030184
#define WINDOW_VERTICAL_OFFSET D_00030188
#define WINDOW_RESET func_013F20
#define WINDOW_NOTIFY func_0145C8
#define WINDOW_DRAW func_00DD40
#define WINDOW_READ_BOUNDS func_010018
#define WINDOW_MEASURE_TEXT func_00C4C8
#define WINDOW_WIDTH func_00B640
#define WINDOW_CENTER_X func_00B5E0
#define WINDOW_CENTER_Y func_00B610
#define WINDOW_HEIGHT func_00B658
#define WINDOW_SET_FRAME func_00DC30
#define WINDOW_SET_REQUEST func_014118
#define WINDOW_CONTEXT_GETTER

#include "window_layout.h" /* sha256: ef5d89f356b30cacedcc43dc56d9e4cff596a4bb81a046800cd26d60e3271e5b */

void func_014180(unsigned int mode, int x, int y, const char *text,
                 const char *line1, const char *line2)
{
    window_layout(mode, x, y, text, line1, line2);
}
