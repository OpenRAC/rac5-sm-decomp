    char *tbl;
    char *ent;
    unsigned int g;
    int kind;
    int off;

    tbl = *(char **)(o + 0x58);
    g = DRAW_MODE_INDEX;
    off = idx * 0x1C;
    ent = *(char **)(tbl + off);
    if (ent == 0) {
        return;
    }
    kind = *(unsigned char *)(tbl + g + 0x40D);
    if ((unsigned int)(kind - 3) < 2u) {
        float f = *(float *)(tbl + (g << 2) + 0x410) + 0.5f;
        int flags = *(int *)(ent + 0x64);
        unsigned int rgb = 0x00FFFFFFU;
        flags = (flags & ~0x20) | 0x40;
        *(int *)(ent + 0x64) = flags;
        *(unsigned int *)(ent + 0x68) = ((unsigned int)(int)f << 24) | rgb;
        return;
    }
    if ((unsigned char)kind == 2) {
        *(int *)(ent + 0x64) = *(int *)(ent + 0x64) | 0x20;
        return;
    }
    if ((unsigned char)kind == 1) {
        int flags = *(int *)(ent + 0x64);
        flags &= ~0x20;
        flags &= ~0x40;
        *(int *)(ent + 0x64) = flags;
    }
