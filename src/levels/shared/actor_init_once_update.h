    InitState *state;

    state = obj->state;
    if (state->initialized == 0) {
        state->initialized = 1;
        func_032EB8(obj);
        func_0338E0(obj);
    }
