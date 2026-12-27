/* RAC5 role
 * Symbol: func_0AF160
 * Name: RefreshControlOptions
 * Kind: descriptive
 * Subsystem: HUD and menus
 * Confidence: high
 * Behavior: Fills the control menu from the selected page and current settings. Shows the
 *   preset on page zero and disables its row on page one.
 * Evidence: The headings are 0x161A and 0x161B. SET_MENU_ROW selects 0x1611 or 0x1612
 *   from the axis signs and PRESET_TEXT supplies the preset.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0AFD98
 */
#define MENU_PAGE D_001A0140
#define CONTROL_OPTIONS D_001950B4
#define MENU_FLAGS D_001950B8
#define MENU_ROWS D_001A0098
#define PRESET_TEXT D_001A0148
#define PAGE_TEXT D_0019FA18
#define ACTIVE_PAGE_TEXT D_0019E074
#define SET_MENU_ROW func_0A7ED0
#define SET_ROW_STATE func_0A7F58
#include "mp_options_menu_layout.h" /* sha256: bd06042bab50b46e261aa7ff0ef7a01f739ff80c138b3b63bd41ff1373859121 */

void func_0AF160(void)
{
    int id;

    switch (MENU_PAGE) {
    case 0:
        SET_MENU_ROW(MENU_ROWS, 0, 1, 0x161A, 0);
        SET_MENU_ROW(MENU_ROWS, 1, 1, CONTROL_OPTIONS->f_28 == 1.0f ? 0x1612 : 0x1611, 0);
        SET_MENU_ROW(MENU_ROWS, 2, 1, CONTROL_OPTIONS->f_2C == -1.0f ? 0x1612 : 0x1611, 0);
        SET_ROW_STATE(MENU_ROWS, 3, 1, 1);
        SET_MENU_ROW(MENU_ROWS, 3, 1, PRESET_TEXT[CONTROL_OPTIONS->index], 0);
        break;
    case 1:
        SET_MENU_ROW(MENU_ROWS, 0, 1, 0x161B, 0);
        SET_MENU_ROW(MENU_ROWS, 1, 1, CONTROL_OPTIONS->f_30 == -1.0f ? 0x1612 : 0x1611, 0);
        SET_MENU_ROW(MENU_ROWS, 2, 1, CONTROL_OPTIONS->f_34 == -1.0f ? 0x1612 : 0x1611, 0);
        SET_ROW_STATE(MENU_ROWS, 3, 0, 1);
        break;
    }
    SET_ROW_STATE(MENU_ROWS, 2, 1, 1);
    SET_MENU_ROW(MENU_ROWS, 4, 1, CONTROL_OPTIONS->w_38 != 0 ? 0x1608 : 0x1609, 0);
    id = 0x1611;
    if (CONTROL_OPTIONS->flags & 1)
        id = 0x1612;
    SET_MENU_ROW(MENU_ROWS, 5, 1, id, 0);
    id = 0x1609;
    if (MENU_FLAGS->row6 != 0)
        id = 0x1608;
    SET_MENU_ROW(MENU_ROWS, 6, 1, id, 0);
    ACTIVE_PAGE_TEXT = PAGE_TEXT[MENU_PAGE];
}
