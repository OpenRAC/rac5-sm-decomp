    int *first = SLOT_FIRST_WORDS + idx;
    unsigned char *set = SLOT_ACTIVE + idx;
    int *second = SLOT_SECOND_WORDS + idx;
    unsigned char *reset = SLOT_FLAGS + idx;
    int *last = SLOT_LAST_WORDS + idx;

    SLOT_RECORDS[idx].w0 = 0;
    SLOT_RECORDS[idx].f4 = 1.0f;
    SLOT_RECORDS[idx].f8 = 0.1f;
    *set = 1;
    SLOT_RECORDS[idx].b0C = -1;
    *first = 0;
    *second = 0;
    *reset = 0;
    *last = 0;
