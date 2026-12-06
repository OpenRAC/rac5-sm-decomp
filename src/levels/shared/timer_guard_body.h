    float remaining;
    int phase = *(int *)(record + 0x168);
    char *state = record + 0xc0;
    int accepted = 0;
    if (phase != 2)
        goto finish;
    if (!(*(float *)(record + 0x128) <= 0.0f))
        goto finish;
    if (!(*(float *)(record + 0x134) <= 0.0f))
        goto finish;
    remaining = *(float *)(record + 0x140) - 1.0f;
    *(float *)(record + 0x140) = remaining;
    if (!(remaining <= 0.0f))
        goto finish;
    if (*(int *)(TIMER_GUARD_STATE + 0x24) == phase) {
        if (*(unsigned int *)(state + 0x14) & 0x4100u)
            goto armed;
        goto finish;
    }
    if (!(*(unsigned int *)(state + 0x14) & 0x4000u))
        goto finish;
armed:
    if (*(int *)(record + 0x5ac) != 0) {
        *(short *)(record + 0x102) = 0xf;
        return 1;
    }
finish:
    return accepted;
