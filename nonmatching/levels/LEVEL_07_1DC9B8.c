/* USA LEVEL_07.REL 0x1DC9B8, 348-byte candidate.
 * pinned/gnu-ee-trial at -O2 -G0 linked 328 bytes with
 * 74 differing words, first at +0x8.
 * Review the three collision-helper contracts and a supported placement binding, then revisit the query scratch layout and byte-valued near tests.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Entity;

typedef struct {
    unsigned char data[32];
} Query;

typedef struct {
    float from;
    float to;
    float fraction;
} Transition;

extern int func_020C30(float height, float *out, Query *query, Vec3 *pos, int flags, int arg);
extern float fabsf(float v);

static __inline__ unsigned char Near(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

void func_1DC9B8(Entity *o, Transition *transition)
{
    Query query;
    Vec3 p;
    float ground[4];
    float previous = transition->to;

    p.x = o->pos.x;
    p.y = o->pos.y;
    p.z = o->pos.z;
    p.y += 1.25f;
    if (func_020C30(4.45f, ground, &query, &p, 0x858, 0) != 0)
        transition->to = p.y - ground[0];

    if (!Near(previous, transition->to)) {
        transition->fraction = 0.0f;
        transition->from = o->pos.y;
    }
    if (!Near(transition->fraction, 1.0f)) {
        transition->fraction += 0.3333333432674408f;
        if (1.0f < transition->fraction)
            transition->fraction = 1.0f;
        o->pos.y = transition->from
            + (transition->to - transition->from) * transition->fraction;
    }
}
