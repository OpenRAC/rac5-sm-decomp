/* USA LEVEL_08.REL copy of the accepted LEVEL_04.REL source src/levels/04_metalis/LEVEL_04_074150.c
   (LEVEL_04.REL 0x074150), placed at 0x077DB8..+144. Calls and data
   use this module's local addresses; the comments below describe the original. */
struct Slot { char pad[72]; unsigned char used; char rest[15]; };
extern unsigned int D_0023EF30;
extern struct Slot D_0023D930[64];
struct Slot *func_074150(void)
{
    struct Slot *s;
    struct Slot *p;
    unsigned int i;
    if (D_0023EF30 >= 64) return 0;
    s = 0;
    for (i = 0; i < 64; i++) {
        p = &D_0023D930[i];
        if (p->used == 0) {
            s = p;
            s->used = 1;
            break;
        }
    }
    D_0023EF30++;
    return s;
}
