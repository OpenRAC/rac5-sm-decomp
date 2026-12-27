/* RAC5 role
 * Symbol: func_014180
 * Name: LayOutFrontendWindow
 * Kind: descriptive
 * Subsystem: Frontend
 * Confidence: medium
 * Behavior: Applies a language-specific text override before laying out the
 *   window.
 * Evidence: Language four and the pointer returned for text 0x1ACE gate a
 *   call with argument five. The purpose of this setting is uncertain.
 * Scope: SCES_550.19, FRONTEND.REL + 0x014C88
 */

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
extern void func_014118(unsigned int);
extern char *func_01F778(int);
extern void func_PAL_FE_014350(unsigned int);
extern struct LanguageSettings { char pad[0x3C]; int language; } *D_00027E9C;
/* The common layout submits request 2. PAL numbers this request 1. */
static __inline__ void RequestWindow(unsigned int mode)
{
    func_014118(mode - 1);
}
#define WINDOW_SET_REQUEST RequestWindow
#define WINDOW_CONTEXT_GETTER

#include "window_layout.h" /* sha256: ef5d89f356b30cacedcc43dc56d9e4cff596a4bb81a046800cd26d60e3271e5b */

void func_014180(unsigned int mode, int x, int y, const char *text,
                 const char *line1, const char *line2)
{
    if (D_00027E9C->language == 4 && text == func_01F778(0x1ACE))
        func_PAL_FE_014350(5);
    window_layout(mode, x, y, text, line1, line2);
}
