    unsigned int i;
    char *table;

    for (i = 0; i < 2; i++) {
        if (DRAW_CONTEXTS[i].size0 > 0) {
            DRAW_CONTEXTS[i].buf0[0] = ALLOCATE_DRAW_BUFFER(DRAW_CONTEXTS[i].size0 << 1, 0x11, DRAW_ALLOC_LABEL, 0x416);
            DRAW_CONTEXTS[i].buf0[1] = DRAW_CONTEXTS[i].buf0[0] + DRAW_CONTEXTS[i].size0;
            DRAW_CONTEXTS[i].toggle = 0;
            DRAW_CONTEXTS[i].buf1[0] = ALLOCATE_DRAW_BUFFER(DRAW_CONTEXTS[i].size1 << 1, 0x11, DRAW_ALLOC_LABEL, 0x41A);
            DRAW_CONTEXTS[i].buf1[1] = DRAW_CONTEXTS[i].buf1[0] + DRAW_CONTEXTS[i].size1;
            DRAW_CONTEXTS[i].w20 = 0;
            DRAW_CONTEXTS[i].list = ALLOCATE_DRAW_LIST(0x10, DRAW_CONTEXTS[i].count2 * 0x14, 0, DRAW_ALLOC_LABEL, 0x41E);
            DRAW_CONTEXT_END[i] = DRAW_CONTEXTS[i].list + DRAW_CONTEXTS[i].count2 * 0x14;
            InitNodes(&DRAW_CONTEXTS[i].head, DRAW_CONTEXTS[i].nodes);
            table = DRAW_CONTEXTS[i].table;
            memset(table, 0, 0x100);
        }
        DRAW_CONTEXTS[i].ready = 1;
    }
    INIT_DRAW_SUBSYSTEM();
    RESET_DRAW_CONTEXT_GLOBALS();
