    Panel *panel = &PANEL_TABLE[index];

    switch (panel->state) {
    case 2:
    case 3:
    case 5:
    case 8:
        switch (PANEL_MODES[index]) {
        case 1:
            PANEL_MODE_ONE(index, panel);
            break;
        case 2:
            PANEL_MODE_TWO(index, panel);
            break;
        case 0:
        default:
            PANEL_MODE_DEFAULT(index, panel);
            break;
        }
        break;
    }
