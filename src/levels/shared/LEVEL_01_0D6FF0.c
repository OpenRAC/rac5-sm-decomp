/* Shared level window state and rendering bindings. */
#define WINDOW_PREPARE func_0B2BE8
#define WINDOW_CONTEXT D_001FCA30
#define WINDOW_FRAME D_0032D0F8
#define WINDOW_CACHED_TEXT D_0032D0D8
#define WINDOW_MODE D_00206658
#define WINDOW_STYLE D_0020665C
#define WINDOW_SAVED_STYLE D_00206660
#define WINDOW_ENABLED D_00206664
#define WINDOW_FIRST_LINE D_00206668
#define WINDOW_SECOND_LINE D_0020666C
#define WINDOW_PENDING_INDEX D_00206678
#define WINDOW_INDEX D_00206680
#define WINDOW_SIZES D_00206688
#define WINDOW_HORIZONTAL_OFFSET D_0020664C
#define WINDOW_VERTICAL_OFFSET D_00206650
#define WINDOW_RESET func_0D6D90
#define WINDOW_NOTIFY func_0B6020
#define WINDOW_DRAW func_0AB500
#define WINDOW_READ_BOUNDS func_0AE708
#define WINDOW_MEASURE_TEXT func_0A9878
#define WINDOW_WIDTH func_0A86E0
#define WINDOW_CENTER_X func_0A8680
#define WINDOW_CENTER_Y func_0A86B0
#define WINDOW_HEIGHT func_0A8798
#define WINDOW_SET_FRAME func_0AB3E0
#define WINDOW_SET_REQUEST func_0D6F88

#include "window_layout.h" /* sha256: ef5d89f356b30cacedcc43dc56d9e4cff596a4bb81a046800cd26d60e3271e5b */

void func_0D6FF0(unsigned int mode, int x, int y, const char *text,
                 const char *line1, const char *line2)
{
    window_layout(mode, x, y, text, line1, line2);
}
