/* LEVEL_08:0x0697F8 -- copy of the LEVEL_01 source at 0x063FD0, with this module's local names. */
/* LEVEL_01:0x063FD0 -- picks a state from input flags, then polls. */
typedef struct { char pad0[0x20]; int state; char pad1[0x20]; unsigned char flags; } S239158;
typedef struct { char pad0[0x24]; int mode; } SIn;
typedef struct { char pad0[0x14]; int a; unsigned b; } SSub;
extern char *D_0023CB2C;
extern S239158 D_002883E8;
extern int func_070118(SSub *o, int *p);

void func_063FD0(SSub *o)
{
    int tmp;
    unsigned f;
    SSub *p;

    p = (SSub *)((char *)o + 0xC0);
    tmp = p->a;
    f = p->b;
    if (*(int *)(D_0023CB2C + 0x24) == 2 ? (f & 0x4100) : (f & 0x4000)) {
        D_002883E8.state = 2;
    } else if (f & 0x8000) {
        D_002883E8.state = 6;
    } else if (D_002883E8.flags & 4) {
        D_002883E8.state = 9;
        D_002883E8.flags &= 0xFB;
    }
    if (func_070118(o, &tmp))
        D_002883E8.state = 0xC;
}
