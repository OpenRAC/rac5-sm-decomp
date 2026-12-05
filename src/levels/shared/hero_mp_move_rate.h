    Move *m;
    Vec4 v;
    float speed;
    int k;

    m = &h->move_C0;
    if (m != 0) {
        speed = m->speed;
        v = m->v;
        if (speed != 0.0f) {
            v.y = 0.0f;
            Normalize(h->dir_210, &v);
        }
        h->speed_26C = speed;
        if (h->state_100 == 15) {
            h->rate_240 = 0.06000000238418579f;
        } else if (h->state_100 == 59) {
            if (speed == 0.0f) {
                k = 0;
            } else {
                k = 2;
            }
            h->rate_240 = HERO_MOVE_GEAR[k].spd_00 * 1.2000000476837158f * 0.5f;
        } else if (speed == 0.0f) {
            h->rate_240 = 0.0f;
        } else if (h->flags_960 & 0x10000000000LL) {
            h->rate_240 = HERO_MOVE_GEAR[4].f_04 * 1.2000000476837158f;
        } else if (h->state_100 == 52) {
            h->rate_240 = HERO_MOVE_GEAR[6].f_04 * 2.75f;
        } else if (h->state_100 == 73) {
            h->rate_240 = 0.12000000476837158f;
        } else {
            k = (speed < HERO_MOVE_GEAR[1].f_14) ? 1 : 2;
            h->rate_240 = HERO_MOVE_GEAR[k].spd_00 * 1.2000000476837158f;
        }
    }
    APPLY_HERO_MOVE(h);
