/* LEVEL_19:0x08DC78 -- placement copy of LEVEL_16_08E3E0.c: queues a packed particle record from a pool and registers its update callback. */
typedef struct B12 { float x; float y; float z; } B12;
typedef struct Rec {
    B12 pos;
    unsigned flags;
    float f10;
    float f14;
    int f18;
    int f1C;
    int packA;
    int packB;
} Rec;

extern int D_001A55C4;
extern unsigned D_00254308[];
extern Rec *D_00254310[];

extern void func_08A380(int *x, int *y, unsigned f);
extern int func_197EE0(float f);
struct RenderWork;
typedef void (*RenderCallback)(struct RenderWork *, void *);
extern void func_08A508(RenderCallback draw, void *context, unsigned int flags, int index);
extern void func_08D558(struct RenderWork *work, void *context);

void func_08DC78(B12 *pos, unsigned flags, int a, int b, float p0, float p1, float s0, float s1, float s2, float s3)
{
    unsigned i;
    int bit;
    int x;
    int y;
    int lo2;
    int lo;
    Rec *r;
    Rec *p;

    for (i = 0; i < 2; i++) {
        bit = 1 << i;
        if (!(D_001A55C4 & bit)) continue;
        if (D_00254308[i] < 0x28) {
            r = 0;
        } else {
            D_00254308[i] -= 0x28;
            p = D_00254310[i];
            D_00254310[i] = p + 1;
            r = p;
        }
        if (r == 0) return;
        flags = (flags & 0xFFFFFFC3) | 4;
        flags &= 0xFFFFFFFC;
        func_08A380(&x, &y, (flags >> 16) & 0x7FF);
        lo = func_197EE0(s0 * (float)x) | (func_197EE0(s2 * (float)y) << 16);
        lo2 = func_197EE0(s1 * (float)x) | (func_197EE0(s3 * (float)y) << 16);
        r->pos = *pos;
        r->flags = flags;
        r->f10 = p0;
        r->f14 = p1;
        r->f18 = a;
        r->f1C = b;
        r->packA = lo;
        r->packB = lo2;
        func_08A508(func_08D558, r, flags, i);
    }
}
