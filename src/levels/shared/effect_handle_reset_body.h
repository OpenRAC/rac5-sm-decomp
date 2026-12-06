    Fx *fx;
    unsigned int k;
    int h;
    int v;
    int *cur;

    o->b45 = 1;
    o->w70 = 0;
    o->b46 = 0;
    fx = o->fx;
    h = fx->handle;
    if (h != 0) {
        if (h == EFFECT_GLOBAL_HANDLE) {
            EFFECT_GLOBAL_HANDLE = 0;
        } else {
            RELEASE_EFFECT_HANDLE(h);
        }
        fx->handle = 0;
    }
    cur = fx->table;
    for (k = 0; k < 5; k++) {
        v = fx->table[k];
        if (v != 0) {
            if (v == EFFECT_GLOBAL_HANDLE) {
                EFFECT_GLOBAL_HANDLE = 0;
            } else {
                RELEASE_EFFECT_HANDLE(v);
            }
            fx->table[k] = 0;
            *cur = 0;
        }
        cur++;
    }
