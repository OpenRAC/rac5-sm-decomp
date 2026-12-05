    St *st;
    Owner *own;
    unsigned int color;
    int w;
    Probe pr;
    float a[4];
    float b[4];
    float c[4];
    float len[4];

    st = o->st;
    own = st->own;
    switch (o->state) {
    case 0:
    case 1:
        if (!(READ_EFFECT_WEIGHT(own->h59C) >= 1.1f) && own->w36C == 0x37)
            return;
        own->flags |= 0x80000000000ULL;
        PREPARE_EFFECT(st->sub, o, own->h59C, (char *)st->own + 0x60);
        w = own->w5D0;
        if (w != 1 && w != 0xD) {
            color = 0xAA22AADD;
            if (w == 6 || w == 0xC || w == 4)
                color = 0xFFFFFF89;
            else if (w == 5)
                color = 0xFF002080;
            else if (w == 3 || w == 9)
                color = 0xFFC47AAB;
            else if (w == 2 || w == 10)
                color = 0xFF558C70;
            SET_EFFECT_COLOR(o, (int)color);
            STEP_EFFECT(st->sub, o, own->h59C, EFFECT_TEMPLATE);
        }
        o->state = 2;
        break;
    case 2:
        EFFECT_LAST_POSITION = o->pos;
        if (STEP_EFFECT(st->sub, o, own->h59C, EFFECT_TEMPLATE) != 0) {
            o->state = 3;
            if (st->f84 < 1.0f) {
                if (own->w36C == 0x37)
                    UPDATE_EFFECT_BLEND(own->h59C, 0x37, 0.2f, 0, 1, 2.6666667f);
            }
        }
        if (own->w5D0 == 2 && EFFECT_FRAME_COUNTER % 3 == 0) {
            RECORD_EFFECT_POSITION(&o->pos.x, 1);
            pr.hit = 0;
            len[0] = 50.0f;
            MulAdd(a, &o->pos.x, &own->vel.x, 0.3f);
            Neg(b, &own->vel.x);
            QUERY_EFFECT_PATH(10.0f, len, &pr, a, b, 0x28, 0, 0);
            if (pr.hit != 0) {
                MulAdd(c, a, b, len[0]);
                QUEUE_EFFECT_PROBE((int)c, (int)&pr, 0);
            }
        }
        break;
    case 3:
        if (own->s100 != 0x24)
            o->state = 0;
        own->flags &= ~0x80000000000ULL;
        st->fDC = 30.0f;
        SET_OWNER_EFFECT_ENABLED((char *)st->own, 0);
        FINISH_EFFECT((char *)o);
        RESET_EFFECT(st->sub);
        break;
    }
