/* RAC5 role
 * Symbol: func_16C670
 * Name: PushObjectsFromAnchor
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: For every record of a list, takes the horizontal offset of its
 *   object from a fixed point. When the object is closer than 0.7 units it
 *   computes a position on that circle, adds a sideways step of 0.1 when the
 *   object's target lies on the opposite side of the point, and moves the
 *   object there only if the ground sample and the final check both accept the
 *   position.
 * Evidence: func_014C20 samples a height into the position and reports
 *   success, func_0346E8 tests the position against the target record, and the
 *   object's three coordinates are written only after both. Whose position
 *   D_0024C650 holds at offset 0x30 is still unknown, probably the player.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16C670; one complete USA placement
 */

/* LEVEL_02.REL:0x16C670 */
typedef struct Obj {
    char pad00[0x30];
    float x;
    float y;
    float z;
} Obj;

typedef struct Target {
    char pad00[8];
    float x;
    float z;
} Target;

typedef struct Pair {
    Obj *obj;
    Target *target;
} Pair;

typedef struct Rec {
    Pair *pair;
    char pad04[0x28];
} Rec;

typedef struct Anchor {
    char pad00[0x30];
    float x;
    float y;
    float z;
} Anchor;

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

extern Anchor D_0024C650;
extern float sqrtf(float x);
extern int func_014C20(void *pos, void *a, int b, float step);
extern int func_0346E8(void *target, void *pos);

static __inline__ void Scale(Vec2 *v, float r)
{
    v->x = v->x * r;
    v->y = v->y * r;
}

static __inline__ void Normalize(Vec2 *v, float n2)
{
    float r = 1.0f / sqrtf(n2);

    v->x = v->x * r;
    v->y = v->y * r;
}

void func_16C670(Rec *recs, unsigned int n)
{
    unsigned int i;
    Anchor *a;
    float *c;

    a = &D_0024C650;
    c = &a->x;
    for (i = 0; i < n; i++) {
        Pair *p;
        Obj *o;
        float *op;
        Vec2 d;
        Vec3 out;
        Vec2 t;
        Vec2 m;
        float len;

        p = recs[i].pair;
        o = p->obj;
        op = &o->x;
        d.x = op[0] - c[0];
        d.y = op[2] - c[2];
        len = d.x * d.x + d.y * d.y;
        if (len < 0.4899999797344208f) {
            float s;
            float vx;
            float vy;
            Target *tg;
            Obj *o2;

            if (len < 9.9999994e-11f) {
                s = 0.0f;
                d.x = 0.0f;
                d.y = 1.0f;
            } else {
                s = sqrtf(len);
                Scale(&d, 1.0f / s);
            }
            vx = d.x * (0.7f - s);
            vy = d.y * (0.7f - s);
            out.x = op[0] + vx;
            out.z = op[2] + vy;
            out.y = op[1];
            tg = p->target;
            o2 = p->obj;
            t.x = tg->x - o2->x;
            t.y = tg->z - o2->z;
            len = t.x * t.x + t.y * t.y;
            if (len > 9.9999994e-11f) {
                Normalize(&t, len);
                if (t.x * d.x + t.y * d.y < -0.95f) {
                    if (t.y * d.x - t.x * d.y > 0.0f) {
                        m.x = -d.y;
                        m.y = d.x;
                    } else {
                        m.y = -d.x;
                        m.x = d.y;
                    }
                    out.x = out.x + m.x * 0.1f;
                    out.z = out.z + m.y * 0.1f;
                }
            }
            if (func_014C20(&out, 0, 0, 0.2f) != 0 && func_0346E8(p->target, &out) != 0) {
                op[0] = out.x;
                op[1] = out.y;
                op[2] = out.z;
            }
        }
    }
}
