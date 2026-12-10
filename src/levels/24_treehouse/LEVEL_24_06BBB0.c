/* USA LEVEL_24.REL copy of the accepted LEVEL_04.REL source src/levels/04_metalis/LEVEL_04_074150.c
   (LEVEL_04.REL 0x074150), placed at 0x06BBB0..+144. Calls and data
   use this module's local addresses; the comments below describe the original. */
struct Slot { char pad[72]; unsigned char used; char rest[15]; };
extern unsigned int D_001C6CF0;
extern struct Slot D_001C56F0[64];
struct Slot *func_074150(void)
{
    struct Slot *s;
    struct Slot *p;
    unsigned int i;
    if (D_001C6CF0 >= 64) return 0;
    s = 0;
    for (i = 0; i < 64; i++) {
        p = &D_001C56F0[i];
        if (p->used == 0) {
            s = p;
            s->used = 1;
            break;
        }
    }
    D_001C6CF0++;
    return s;
}
