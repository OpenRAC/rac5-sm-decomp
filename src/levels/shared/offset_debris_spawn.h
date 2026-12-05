    float t[16];
    Vec4 d;
    unsigned int i;
    Obj *o;
    Body *b;
    float a;

    t[8] = m[8];
    t[9] = m[9];
    t[10] = m[10];
    t[11] = m[11];
    t[0] = m[0];
    t[1] = m[1];
    t[2] = m[2];
    t[3] = m[3];
    t[4] = m[4];
    t[5] = m[5];
    t[6] = m[6];
    t[7] = m[7];
    t[12] = m[12];
    t[13] = m[13];
    t[14] = m[14];
    t[15] = m[15];
    func_125E78(&t[12], m, D_00229268);
    t[15] = 1.0f;
    func_0EF930(0x16, &t[12]);
    for (i = 0; i < 4; i++) {
        if (mode != 0 && i == 1)
            continue;
        o = Spawn(D_00229278[i]);
        if (o == 0) {
            continue;
        }
        func_07CEB0(m, o, D_002292B8[i]);
        func_125128(o, o, m);
        d.x = o->pos_30.x - t[12];
        d.z = o->pos_30.z - t[14];
        a = RandRange(0.7853981852531433f, 0.2617993950843811f);
        SetLen2(&d, cosf(a));
        d.y = sinf(a);
        b = o->body_58;
        b->w_24 = 0;
        func_1CFC20(o, b, D_002292A0, &d, -1);
    }
