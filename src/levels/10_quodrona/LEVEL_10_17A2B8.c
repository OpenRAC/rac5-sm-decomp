/* RAC5 role
 * Symbol: func_17A2B8
 * Name: ReleaseObjectWithEffect
 * Kind: inferred
 * Subsystem: Objects / Removal
 * Confidence: medium
 * Behavior: Ends an object with an effect. When the object has bounds, it
 *   starts effect 28 at the middle of the box, with a second message when
 *   asked, and plays the removal sound. It then cuts the link with its partner
 *   in both directions and returns its slot in the pool of its kind.
 * Evidence: func_082B48 writes the middle of the bounds and returns whether
 *   there are any, func_0EF270 starts a numbered effect at a point,
 *   func_179048 creates an object at the point, func_081000 plays a sound at
 *   an object and func_095BC8 gives a slot back to a pool. Which objects use
 *   this function is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x17A2B8; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x17A2B8 */
typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Fx;

typedef struct {
    char pad00[0x34];
    int w34;
} Item;

typedef struct {
    unsigned short h0;
    char pad2;
    unsigned char b3;
    char pad4[4];
    Item *item;
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slot;
} Obj;

typedef struct {
    char pad[0x68];
} Pool;

extern Pool D_00238AF8[];
extern Fx *D_0039F2FC;
extern int func_082B48(float *buf, int arg);
extern void func_0EF270(unsigned int index, float *pos);
extern void func_179048(float *buf);
extern void func_081000(Obj *o, Fx *fx, float a, float b, float c, float d, int e, int f, int g, int h, int i, int j);
extern void func_095BC8(Pool *pool, unsigned int handle);

static __inline__ void Release(Pool *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_095BC8(pool, *h);
        *h = 0xFFFF;
    }
}

void func_17A2B8(Obj *o, int flag)
{
    float buf[4];
    Slot *s = o->slot;
    Fx *fx;

    if (func_082B48(buf, (int)o)) {
        func_0EF270(0x1C, buf);
        if (flag) {
            func_179048(buf);
        }
        fx = D_0039F2FC;
        if (fx != 0) {
            func_081000(o, fx, fx->f14, fx->f18, fx->f1C, fx->f20, 0, 0, 0, 0, 0, 1);
        }
    }
    if (s->item != 0) {
        s->item->w34 = 0;
        s->item = 0;
    }
    Release(&D_00238AF8[s->b3], &s->h0);
}
