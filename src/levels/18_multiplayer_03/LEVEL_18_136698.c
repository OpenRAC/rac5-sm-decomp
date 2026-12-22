/* RAC5 role
 * Symbol: func_136698
 * Name: AimNodeAtTarget
 * Kind: descriptive
 * Subsystem: Actors / Aiming
 * Confidence: medium
 * Behavior: Runs only when the object's definition key is 0x2B1CB65C. It
 *   sets two node parameters and object state 5, then stores the unit
 *   direction from the object to the target position in the node and passes it
 *   to func_035B80; without a target it copies a three-float vector from the
 *   node's owner instead. In modes 7 and 9 it changes a global byte in the
 *   range 1 to 0x3F to 0x80.
 * Evidence: The direction is the normalized difference of the two position
 *   fields, func_035B80 receives the owner and that direction, and func_035D20
 *   supplies the fallback vector. The meaning of the key, of state 5 and of
 *   the global byte D_001DFFB0 is still unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x136698; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x136698 */
extern float sqrtf(float x);

typedef struct { char pad0[0x24]; unsigned int key; } Def;
typedef struct Own {
    char pad0[0x100];
    short h100;
    char pad1[0x59C - 0x102];
    char *p59C;
} Own;
typedef struct {
    Own *own;
    float f4[3];
    char pad0[0x14 - 0x10];
    float f14;
    float f18;
} Node;
typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad1[4];
    Def *def;
    char pad2[1];
    unsigned char state;
    char pad3[0x58 - 0x46];
    Node *node;
} Obj;

static inline void Sub3(float *o, float *a, float *b)
{
    o[0] = a[0] - b[0];
    o[1] = a[1] - b[1];
    o[2] = a[2] - b[2];
}

static inline void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

extern int D_001D1A20;
extern struct { char pad[0xD]; unsigned char b0D; } D_001DFFB0;

extern int func_05C148(Own *o);
extern void func_035B80(Own *o, float *d);
extern char *func_035D20(Own *o);

void func_136698(Obj *o, Obj *p)
{
    float d[3];
    Node *n;
    Own *own;
    int r;
    float len2;
    float inv;

    if (o->def->key != 0x2B1CB65C)
        return;
    n = o->node;
    own = n->own;
    r = func_05C148(own);
    n->f14 = 1.5000299215316772f;
    n->f18 = 0.25000497698783875f;
    o->state = 5;
    if (p != 0) {
        Sub3(d, p->pos, o->pos);
        len2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        if (!(len2 < 2.384185791015625e-07f)) {
            inv = 1.0f / sqrtf(len2);
            d[0] = d[0] * inv;
            d[1] = d[1] * inv;
            d[2] = d[2] * inv;
        }
        Copy3(n->f4, d);
        func_035B80(own, d);
    } else {
        if (r != 0)
            Copy3(n->f4, (float *)(func_035D20(own) + 0x20));
        else if (own->h100 == 0x1F)
            Copy3(n->f4, (float *)(own->p59C + 0x20));
        else
            Copy3(n->f4, (float *)(func_035D20(own) + 0x20));
    }
    if (D_001D1A20 == 7) {
        if ((unsigned)(D_001DFFB0.b0D - 1) < 0x3F) {
            D_001DFFB0.b0D = 0x80;
            return;
        }
    }
    if (D_001D1A20 == 9) {
        if ((unsigned)(D_001DFFB0.b0D - 1) < 0x3F)
            D_001DFFB0.b0D = 0x80;
    }
}
