struct Slot { char pad[72]; unsigned char used; char rest[15]; };
extern unsigned int D_0020F530;
extern struct Slot D_0020DF30[64];
struct Slot *func_074150(void)
{
    struct Slot *s;
    struct Slot *p;
    unsigned int i;
    if (D_0020F530 >= 64) return 0;
    s = 0;
    for (i = 0; i < 64; i++) {
        p = &D_0020DF30[i];
        if (p->used == 0) {
            s = p;
            s->used = 1;
            break;
        }
    }
    D_0020F530++;
    return s;
}
