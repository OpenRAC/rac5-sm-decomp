/* RAC5 role
 * Symbol: func_08E3E0
 * Name: QueueSprite
 * Kind: descriptive
 * Subsystem: Graphics / Draw queue
 * Confidence: high
 * Behavior: Queues a sprite that faces the camera in every enabled view. It
 *   takes a 40-byte record from the memory of the view, stores the position,
 *   the size, the color and the two texture corners in texels, and registers
 *   it with the draw callback. It stops when a view has no memory left.
 * Evidence: func_08DCC0 is the draw callback and reads the same record.
 *   func_089ED0 gives the size of a texture, func_196D18 converts a float to
 *   an unsigned number and func_08A058 appends a callback, its record and the
 *   flags to the list of a view. D_001A4444 is a mask with one bit per view;
 *   there are two views.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x08E3E0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x08E3E0 */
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

extern int D_001A4444;
extern unsigned D_00254188[];
extern Rec *D_00254190[];

extern void func_089ED0(int *x, int *y, unsigned f);
extern int func_196D18(float f);
extern void func_08A058(void *cb, Rec *r, unsigned flags, int idx);
extern void func_08DCC0(void *context, void *record);

void func_08E3E0(B12 *pos, unsigned flags, int a, int b, float p0, float p1, float s0, float s1, float s2, float s3)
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
        if (!(D_001A4444 & bit)) continue;
        if (D_00254188[i] < 0x28) {
            r = 0;
        } else {
            D_00254188[i] -= 0x28;
            p = D_00254190[i];
            D_00254190[i] = p + 1;
            r = p;
        }
        if (r == 0) return;
        flags = (flags & 0xFFFFFFC3) | 4;
        flags &= 0xFFFFFFFC;
        func_089ED0(&x, &y, (flags >> 16) & 0x7FF);
        lo = func_196D18(s0 * (float)x) | (func_196D18(s2 * (float)y) << 16);
        lo2 = func_196D18(s1 * (float)x) | (func_196D18(s3 * (float)y) << 16);
        r->pos = *pos;
        r->flags = flags;
        r->f10 = p0;
        r->f14 = p1;
        r->f18 = a;
        r->f1C = b;
        r->packA = lo;
        r->packB = lo2;
        func_08A058(func_08DCC0, r, flags, i);
    }
}
