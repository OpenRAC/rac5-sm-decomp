    struct StateWaitObject *p;
    int s;

    p = WAIT_OBJECT;
    s = p->state;
    if ((s ^ 3) != 0) {
        do {
            DelayThread(0x320);
            p = WAIT_OBJECT;
            s = p->state;
        } while (s != 3);
    }
    p = WAIT_OBJECT;
    p->state = 4;
