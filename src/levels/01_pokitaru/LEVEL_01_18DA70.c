struct Obj18DA70 {
    char pad00[0x45];
    unsigned char b45;
    char pad46[0x1E];
    int w64;
    char pad68[0x08];
    int w70;
};

extern void func_07CB58(struct Obj18DA70 *o, float t, unsigned idx);

void func_18DA70(struct Obj18DA70 *o, unsigned char mode)
{
    if (o->b45 == mode) {
        return;
    }
    switch (mode) {
    case 0:
        o->w64 |= 0x20;
        break;
    case 1:
        func_07CB58(o, 0.0f, 1);
        o->w64 |= 0x40000;
        break;
    case 2:
        o->w70 = 0;
        break;
    case 3:
        break;
    case 4:
        func_07CB58(o, 0.0f, 0);
        break;
    }
    o->b45 = mode;
}
