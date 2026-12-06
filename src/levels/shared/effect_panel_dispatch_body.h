    switch (PANEL_TABLE[index].state) {
    case 2:
    case 3:
    case 5:
    case 8:
        switch (PANEL_MODES[index]) {
        case 1:
            PANEL_MODE_ONE(index);
            break;
        case 2:
            PANEL_MODE_TWO(index);
            break;
        case 0:
        default:
            PANEL_MODE_DEFAULT(index);
            break;
        }
        break;
    }
