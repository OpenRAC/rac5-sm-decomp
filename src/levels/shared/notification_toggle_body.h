    int hit;

    NOTIFY_PHASE = 1 - NOTIFY_PHASE;
    if (NOTIFY_PHASE == 0)
        return;
    hit = ADVANCE_OPERATION(NOTIFY_STEP);
    NOTIFY_READY = hit;
    if (NotificationLimitPassed(NOTIFY_STEP, 10))
        NOTIFY_STEP = 0;
    if (NOTIFY_READY != 0 && READ_NOTIFY_BIT(0x80, (unsigned char)NOTIFY_STEP) != 0) {
        NOTIFY_READY = 0;
        POST_MESSAGE(&NOTIFY_MESSAGE, -0x3A, 0xFFFFFFFFu);
        WRITE_NOTIFY_BIT(0x80, NOTIFY_STEP, 0);
    }
    NOTIFY_STEP++;
