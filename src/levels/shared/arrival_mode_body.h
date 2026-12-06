    ARRIVAL_LOGGER(ARRIVAL_MESSAGE, -85, 0xFFFFFFFFu);
    if (!state->f29)
        --ARRIVAL_COUNT;
    state->f29 = mode;
    if (!mode)
        ++ARRIVAL_COUNT;
