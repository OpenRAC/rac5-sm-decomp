/* LEVEL_01:0x063FD0 -- store the temporary state before reading the owner's mode at
 * +0x24, then set the flags for that mode. The mode is read through a byte pointer. */
/* LEVEL_01:0x063FD0 -- picks a state from input flags, then polls. */
typedef struct { char pad0[0x20]; int state; char pad1[0x20]; unsigned char flags; } S239158;
typedef struct { char pad0[0x24]; int mode; } SIn;
typedef struct { char pad0[0x14]; int a; unsigned b; } SSub;
extern char *D_001F3FAC;
extern S239158 D_00239158;
extern int func_06A8D0(SSub *o, int *p);

void func_063FD0(SSub *o)
{
    int tmp;
    unsigned f;
    SSub *p;

    p = (SSub *)((char *)o + 0xC0);
    tmp = p->a;
    f = p->b;
    if (*(int *)(D_001F3FAC + 0x24) == 2 ? (f & 0x4100) : (f & 0x4000)) {
        D_00239158.state = 2;
    } else if (f & 0x8000) {
        D_00239158.state = 6;
    } else if (D_00239158.flags & 4) {
        D_00239158.state = 9;
        D_00239158.flags &= 0xFB;
    }
    if (func_06A8D0(o, &tmp))
        D_00239158.state = 0xC;
}
