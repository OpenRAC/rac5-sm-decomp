/* RAC5 role
 * Symbol: func_19CC90
 * Name: UpdateFallingHealthPickup
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Moves the pickup by 1/25 second of velocity and reduces vertical speed by
 *   0.392. Corrects any drop past the landing height, enters state two on landing and
 *   updates the pulse.
 * Evidence: The PowerupHealth update calls this step. The accumulated drop sets the
 *   upward correction before func_192708 refreshes the tint.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x193D60
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[4];
    Vec3 vel;
    float f10;
    char pad14[0xC];
    float f20;
} Rec;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[9];
    unsigned char state_45;
    char pad46[0xE];
    Rec *rec_54;
} Obj;

extern int func_1C8EC0(Obj *o);
extern void func_192708(Obj *o);

static __inline__ void Scale(Vec3 *out, Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void Add(Vec3 *a, Vec3 *b)
{
    a->x = a->x + b->x;
    a->y = a->y + b->y;
    a->z = a->z + b->z;
}

void func_19CC90(Obj *o)
{
    Vec3 v;
    Vec3 d;
    Rec *r;

    r = o->rec_54;
    Scale(&v, &r->vel, (1.0f / 25.0f));
    r->f10 = r->f10 - v.y;
    Add(&o->pos, &v);
    r->vel.y = r->vel.y + -0.392f;
    if (func_1C8EC0(o) == 0) {
        if (r->f10 >= r->f20) {
            d.x = 0;
            d.z = 0;
            d.y = r->f10 - r->f20;
            o->pos.y = o->pos.y + d.y;
            o->state_45 = 2;
        }
        func_192708(o);
    }
}
