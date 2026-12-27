/* RAC5 role
 * Symbol: func_18E1E8
 * Name: ActivateStreetLight
 * Kind: descriptive
 * Subsystem: Level 10 / Level10StreetLight
 * Confidence: medium
 * Behavior: Prepares the object's state when it becomes active. It resolves
 *   two stored offsets into pointers and sets flag 0x10 when either is
 *   missing. It copies the object's 4x4 transform, a constant 4x4 matrix and a
 *   constant vector into the state, picks two random rates, sets a (0, 1, 0)
 *   vector and a zero timer, stores two byte limits, sets two flags and
 *   returns 1.
 * Evidence: The class callback table names this body
 *   Level10StreetLight::activate; rand is scaled to 0..1 and mapped to 10 to
 *   20 degrees and 6 to 12 degrees in radians. The meaning of the two linked
 *   records and of the byte limits is unknown.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x18F668
 */

/* LEVEL_10.REL:0x18F668 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int first;
    int second;
} Links;

typedef struct {
    float from[16];
    float to[16];
    float axis[3];
    float rate0;
    float rate1;
    float up[3];
    float timer;
} State;

typedef struct {
    float matrix[16];
    char pad40[0x54 - 0x40];
    Links *links;
    State *state;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
    char pad68[0x76 - 0x68];
    unsigned char b76;
    unsigned char b77;
    unsigned int w78;
} Light;

extern int D_0020F9F4;
extern float D_00220D40[16];
extern float D_0022C6E8[3];
extern int rand(void);

static __inline__ int Relocate(int *p)
{
    int v = *p;
    int ok;
    char *t;

    if (v == 0) {
        ok = 0;
    } else {
        t = (char *)(D_0020F9F4 + v);
        if (*(int *)(t + 0x40) == 0) {
            *p = 0;
            ok = 0;
        } else {
            *p = (int)t;
            ok = 1;
        }
    }
    return ok;
}

static __inline__ void CopyMatrix(float *d, float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ float RandomFrom(float base, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + base;
}

int func_18E1E8(Light *o)
{
    Links *links;
    State *st;

    links = o->links;
    o->w78 = (o->w78 & 0xFFF0FFFF) | 0x10000;
    Relocate(&links->first);
    if (links->second != 0)
        links->second = D_0020F9F4 + links->second;
    if (links->first == 0 || links->second == 0)
        o->flags |= 0x10;
    st = o->state;
    CopyMatrix(st->from, o->matrix);
    CopyMatrix(st->to, D_00220D40);
    Copy3(st->axis, D_0022C6E8);
    st->rate0 = RandomFrom(0.17453293502330780f, 0.17453293502330780f);
    st->rate1 = RandomFrom((0.10471976548433304f * STEP), (0.10471976548433304f * STEP));
    st->up[0] = 0.0f;
    st->up[1] = 1.0f;
    st->up[2] = 0.0f;
    st->timer = 0.0f;
    o->b76 = 0x18;
    o->b77 = 0x60;
    o->flags |= 0x800020;
    return 1;
}
