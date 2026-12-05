    unsigned int i;
    Rec *r;

    if (RECORD_UPDATE_STATE.active) {
        for (i = 0; i < 2; i++) {
            r = &RECORD_UPDATE_STATE.recs[i];
            UPDATE_BOUND_RECORD((char *)r, (void *)RECORD_UPDATE_STATE.value);
            UPDATE_RECORD((char *)r);
            if (IsMode3(r)) {
                FINISH_RECORD((char *)r);
                CONFIGURE_RECORD((char *)r, &RECORD_UPDATE_ENTRIES[i], RECORD_UPDATE_STATE.value, RECORD_UPDATE_TEMPLATE, 3);
            }
        }
    }
