/* RAC5 role
 * Symbol: func_0A0978
 * Name: QueueSprite
 * Kind: descriptive
 * Subsystem: Graphics / Draw queue
 * Confidence: high
 * Behavior: Queues a sprite that faces the camera in every enabled view. It
 *   takes a 40-byte record from the memory of the view, stores the position,
 *   the size, the color and the two texture corners in texels, and registers
 *   it with the draw callback. It stops when a view has no memory left.
 * Evidence: func_0A0258 is the draw callback and reads the same record.
 *   func_09C458 gives the size of a texture, func_204438 converts a float to
 *   an unsigned number and func_09C5E0 appends a callback, its record and the
 *   flags to the list of a view. D_0020F934 is a mask with one bit per view.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0A0978; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0A0978 */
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

extern int D_0020F934;
extern unsigned D_002B6E40[];
extern Rec *D_002B6E48[];

extern void func_09C458(int *x, int *y, unsigned f);
extern int func_204438(float f);
extern void func_09C5E0(void *cb, Rec *r, unsigned flags, int idx);
extern void func_0A0258(void *context, void *record);

void func_0A0978(B12 *pos, unsigned flags, int a, int b, float p0, float p1, float s0, float s1, float s2, float s3)
{
    unsigned i;
    int bit;
    int x;
    int y;
    int lo2;
    int lo;
    Rec *r;
    Rec *p;

    for (i = 0; i < 1; i++) {
        bit = 1 << i;
        if (!(D_0020F934 & bit)) continue;
        if (D_002B6E40[i] < 0x28) {
            r = 0;
        } else {
            D_002B6E40[i] -= 0x28;
            p = D_002B6E48[i];
            D_002B6E48[i] = p + 1;
            r = p;
        }
        if (r == 0) return;
        flags = (flags & 0xFFFFFFC3) | 4;
        flags &= 0xFFFFFFFC;
        func_09C458(&x, &y, (flags >> 16) & 0x7FF);
        lo = func_204438(s0 * (float)x) | (func_204438(s2 * (float)y) << 16);
        lo2 = func_204438(s1 * (float)x) | (func_204438(s3 * (float)y) << 16);
        r->pos = *pos;
        r->flags = flags;
        r->f10 = p0;
        r->f14 = p1;
        r->f18 = a;
        r->f1C = b;
        r->packA = lo;
        r->packB = lo2;
        func_09C5E0(func_0A0258, r, flags, i);
    }
}
