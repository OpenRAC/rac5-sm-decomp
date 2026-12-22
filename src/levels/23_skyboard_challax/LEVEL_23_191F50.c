/* RAC5 role
 * Symbol: func_191F50
 * Name: KeepThreeUnitsFromFixedObject
 * Kind: descriptive
 * Subsystem: Movement / Separation
 * Confidence: medium
 * Behavior: Takes the offset from the actor to the fixed object D_002025C0
 *   and continues only when each axis offset is under nine in absolute value
 *   and the squared distance is above zero and under nine. It then rescales
 *   the offset to length minus three and writes the object position plus that
 *   offset back to the actor position, so the actor ends three units away.
 * Evidence: The float to double, compare and subtract helpers func_1BE780,
 *   func_1BE2B0 and func_1BDD20 implement the absolute value tests, and sqrtf
 *   supplies the length. The axis limit of nine beside a squared limit of nine
 *   is kept as found. The identity of D_002025C0 is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x191F50; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x191F50 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
} Obj;

extern Obj D_002025C0;
extern float sqrtf(float x);
extern double func_1BE780(float x);
extern int func_1BE2B0(double a, double b);
extern double func_1BDD20(double first, double second);

static __inline__ void Sub(Vec3 *o, Vec3 *p, Vec3 *q)
{
    o->x = p->x - q->x;
    o->y = p->y - q->y;
    o->z = p->z - q->z;
}

static __inline__ void Add(Vec3 *o, Vec3 *p, Vec3 *q)
{
    o->x = p->x + q->x;
    o->y = p->y + q->y;
    o->z = p->z + q->z;
}

static __inline__ void SetLength(Vec3 *v, float len2, float length)
{
    float scale;

    if (!(len2 < 2.3841858e-7f)) {
        scale = length / sqrtf(len2);
        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

void func_191F50(Obj *a)
{
    Obj *o;
    Vec3 d;
    double t;
    float d2;

    o = &D_002025C0;
    Sub(&d, &o->pos, &a->pos);
    t = func_1BE780(d.x);
    if (func_1BE2B0(t, 0.0) < 0)
        t = func_1BDD20(0.0, t);
    if (func_1BE2B0(t, 9.0) < 0) {
        t = func_1BE780(d.y);
        if (func_1BE2B0(t, 0.0) < 0)
            t = func_1BDD20(0.0, t);
        if (func_1BE2B0(t, 9.0) < 0) {
            t = func_1BE780(d.z);
            if (func_1BE2B0(t, 0.0) < 0)
                t = func_1BDD20(0.0, t);
            if (func_1BE2B0(t, 9.0) < 0) {
                d2 = d.x * d.x + d.y * d.y + d.z * d.z;
                if (!(d2 <= 0.0f) && !(d2 >= 9.0f)) {
                    SetLength(&d, d2, -3.0f);
                    Add(&a->pos, &o->pos, &d);
                }
            }
        }
    }
}
