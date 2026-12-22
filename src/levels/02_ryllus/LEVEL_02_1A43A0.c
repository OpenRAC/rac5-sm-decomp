/* RAC5 role
 * Symbol: func_1A43A0
 * Name: LaunchLinkedEffect
 * Kind: inferred
 * Subsystem: Effects / Attached segments
 * Confidence: medium
 * Behavior: Unlinks the object's record from its doubly linked list and
 *   clears the object's flag byte. It then builds a vector half a unit long
 *   from the given point to the object, adds half of D_0023B358 to it (or uses
 *   D_0023B358 alone when both points coincide), starts an effect with that
 *   direction and sets the record's state to 15.
 * Evidence: func_1E48B8 receives the object, the record's data block, the
 *   constant D_0023B340, the direction and -1, as in the sister body at
 *   0x1A5448. D_0023B358 holds (0, 0, -1); the visible effect and state 15 are
 *   not identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A43A0; one complete USA placement
 */

/* LEVEL_02.REL:0x1A43A0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Rec {
    struct Rec *next;
    char pad0[0x10];
    struct Rec *prev;
    char data[0x20];
    unsigned char state;
} Rec;

typedef struct {
    char pad0[0x30];
    Vec3 pos;
    char pad1[9];
    unsigned char flag;
    char pad2[0x12];
    Rec *rec;
} Obj;

extern float sqrtf(float x);
extern void func_1E48B8(Obj *o, void *out, char *table, Vec3 *dir, int n);

extern Vec3 D_0023B358;
extern char D_0023B340[];

static __inline__ void Vec3_Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float bx = b->x, by = b->y, bz = b->z;

    out->x = a->x - bx;
    out->y = a->y - by;
    out->z = a->z - bz;
}

static __inline__ float Vec3_SetLength(Vec3 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float s;

    if (len2 < 2.384185791015625e-07f) {
        return 0.0f;
    }
    len = sqrtf(len2);
    s = length / len;
    v->x *= s;
    v->y *= s;
    v->z *= s;
    return len;
}

void func_1A43A0(Obj *o, Vec3 *p)
{
    Rec *r = o->rec;
    Vec3 d;

    if (r->prev != 0) {
        r->prev->next = r->next;
        if (r->next != 0) {
            r->next->prev = r->prev;
        }
        r->prev = 0;
    }
    o->flag = 0;
    Vec3_Sub(&d, &o->pos, p);
    if (Vec3_SetLength(&d, 0.5f) == 0.0f) {
        d.x = D_0023B358.x;
        d.y = D_0023B358.y;
        d.z = D_0023B358.z;
    } else {
        d.x += D_0023B358.x * 0.5f;
        d.y += D_0023B358.y * 0.5f;
        d.z += D_0023B358.z * 0.5f;
    }
    func_1E48B8(o, r->data, D_0023B340, &d, -1);
    r->state = 15;
}
