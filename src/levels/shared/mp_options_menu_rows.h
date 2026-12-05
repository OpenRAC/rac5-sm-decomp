    int id;

    switch (MENU_PAGE) {
    case 0:
        SET_MENU_ROW(MENU_ROWS, 0, 1, 0x1E9, 0);
        SET_MENU_ROW(MENU_ROWS, 1, 1, CONTROL_OPTIONS->f_28 == 1.0f ? 0x1E1 : 0x1E0, 0);
        SET_MENU_ROW(MENU_ROWS, 2, 1, CONTROL_OPTIONS->f_2C == -1.0f ? 0x1E1 : 0x1E0, 0);
        SET_ROW_STATE(MENU_ROWS, 3, 1, 1);
        SET_MENU_ROW(MENU_ROWS, 3, 1, PRESET_TEXT[CONTROL_OPTIONS->index], 0);
        break;
    case 1:
        SET_MENU_ROW(MENU_ROWS, 0, 1, 0x1EA, 0);
        SET_MENU_ROW(MENU_ROWS, 1, 1, CONTROL_OPTIONS->f_30 == -1.0f ? 0x1E1 : 0x1E0, 0);
        SET_MENU_ROW(MENU_ROWS, 2, 1, CONTROL_OPTIONS->f_34 == -1.0f ? 0x1E1 : 0x1E0, 0);
        SET_ROW_STATE(MENU_ROWS, 3, 0, 1);
        break;
    }
    SET_ROW_STATE(MENU_ROWS, 2, 1, 1);
    SET_MENU_ROW(MENU_ROWS, 4, 1, CONTROL_OPTIONS->w_38 != 0 ? 0x1D7 : 0x1D8, 0);
    id = 0x1E0;
    if (CONTROL_OPTIONS->flags & 1)
        id = 0x1E1;
    SET_MENU_ROW(MENU_ROWS, 5, 1, id, 0);
    id = 0x1D8;
    if (MENU_FLAGS->row6 != 0)
        id = 0x1D7;
    SET_MENU_ROW(MENU_ROWS, 6, 1, id, 0);
    ACTIVE_PAGE_TEXT = PAGE_TEXT[MENU_PAGE];
