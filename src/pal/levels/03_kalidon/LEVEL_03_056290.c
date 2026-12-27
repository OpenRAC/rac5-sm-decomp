/* RAC5 role
 * Symbol: func_056290
 * Name: UpdateRailMovement
 * Kind: descriptive
 * Subsystem: Player / Grind rails
 * Confidence: high
 * Behavior: Advance the grind and enter the next movement state. Outside states 5 and 9
 *   pass the displacement to the follow-up handler and request slot 1 if needed.
 * Evidence: UpdateGrindRail and EnterHeroMovementState run between saving the position
 *   and subtracting it from the new one. func_0238F8 requests the slot change.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x056418
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Obj {
    char pad_000[0x30];
    Vec3 pos;
    char pad_3C[0xCC];
    unsigned short state;
    char pad_10A[0x896];
    int w_9A0;
    char pad_9A4[0x300];
    void *root;
} Obj;

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void Sub3(float *out, float *a, float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

extern void *func_055040(Obj *o);
extern void func_057E50(Obj *o);
extern void func_056378(Obj *o);
extern void func_055EE8(Obj *o, Vec3 *d);
extern void func_03A0C0(Obj *o);
extern void func_0C9E00(int a);
extern void func_0238F8(Obj *o, int a);

void func_056290(Obj *o)
{
    Vec3 old;
    Vec3 d;

    if (o->root == 0) {
        if (func_055040(o) == 0) {
            return;
        }
    }
    Copy3(&old.x, &o->pos.x);
    func_057E50(o);
    func_056378(o);
    if (o->state != 9 && o->state != 5) {
        Sub3(&d.x, &o->pos.x, &old.x);
        func_055EE8(o, &d);
        func_03A0C0(o);
        func_0C9E00(0x10);
        if (o->w_9A0 != 1) {
            func_0238F8(o, 1);
        }
    }
}
