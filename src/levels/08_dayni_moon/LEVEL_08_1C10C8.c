/* RAC5 role
 * Symbol: func_1C10C8
 * Name: ChooseStateTowardTarget
 * Kind: descriptive
 * Subsystem: Enemies / State choice
 * Confidence: medium
 * Behavior: Chooses the next state number of an actor. When func_01AE08
 *   returns 0 for the actor's record it returns 3 or 0x11, depending on a
 *   record word. Otherwise it takes the horizontal offset to the shared
 *   target, its length and the cosine of the angle to the actor's facing. With
 *   a cosine of at least 0.9 it returns 0xF when closer than 2.5 units and 8
 *   when farther. In all other cases it returns the turn state from
 *   func_1C1068.
 * Evidence: func_01ACA0 returns the address of a shared position record.
 *   func_1C1068 returns 12, 13 or 14 from the cosine and the sign of a cross
 *   product, which are turn directions. The meaning of the flag read by
 *   func_01AE08 is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C10C8; one complete USA placement
 */

/* LEVEL_08.REL:0x1C10C8 */
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, z; } Vec2;

typedef struct {
    char pad00[0x40];
    int w40;
    int w44;
} Info;

typedef struct {
    char pad00[0x20];
    Vec3 dir;
    char pad2C[4];
    Vec3 pos;
    char pad3C[0x18];
    Info *info;
} Obj;

extern float sqrtf(float x);
extern void func_01AE08(int a);
extern char *func_01ACA0(void);
extern int func_1C1068(void *a0, void *a1, float a2);

static __inline__ void OffsetToTarget(Vec2 *d, Vec3 *from)
{
    Vec3 *to = (Vec3 *)func_01ACA0();

    d->x = to->x - from->x;
    d->z = to->z - from->z;
}

static __inline__ float DotXZ(Vec3 *a, Vec2 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float Normalize2(Vec2 *d, Vec2 *v)
{
    float one = 1.0f;
    float l = v->x * v->x + v->z * v->z;
    float s;
    float r;

    if (l < 2.3841858e-07f) {
        r = 0.0f;
    } else {
        s = sqrtf(l);
        l = one / s;
        d->x = l * v->x;
        d->z = l * v->z;
        r = s;
    }
    return r;
}

int func_1C10C8(Obj *o)
{
    Vec2 v;
    unsigned char ok;
    float len;
    float dot;
    Info *info;

    info = o->info;
    ok = ((unsigned char (*)(int a))func_01AE08)(info->w44) ^ 1;
    if (ok) {
        return info->w40 == 0 ? 3 : 0x11;
    }
    OffsetToTarget(&v, &o->pos);
    len = Normalize2(&v, &v);
    dot = DotXZ(&o->dir, &v);
    if (len < 2.5f) {
        if (dot >= 0.9f) {
            return 0xF;
        }
        return func_1C1068(&o->dir, &v, dot);
    } else {
        if (dot >= 0.9f) {
            return 8;
        }
        return func_1C1068(&o->dir, &v, dot);
    }
}
