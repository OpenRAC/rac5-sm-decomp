/* RAC5 role
 * Symbol: func_1979C0
 * Name: RotatePointList
 * Kind: descriptive
 * Subsystem: Effects / 2D points
 * Confidence: medium
 * Behavior: Rotates every 2D point of the parent list by the global rotation
 *   pair when the list is not empty and the enable byte is set. It then picks
 *   one point with a running counter modulo the count and rescales it to a
 *   length of 0.2. It returns nothing.
 * Evidence: D_003E6D18 supplies the cosine and sine, D_0023CB38 is the
 *   counter and D_0023D6F4 the enable byte. Points are 16 bytes long with the
 *   pair at 0x08. The purpose of correcting one point per call is probably to
 *   limit drift, which is not confirmed by a name.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1979C0; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1979C0 */
extern float sqrtf(float x);

typedef struct Pt {
    char pad_00[8];
    float x;
    float y;
} Pt;

typedef struct Parent {
    char pad_00[0x58];
    Pt *pts;
} Parent;

typedef struct Obj {
    char pad_00[0x0C];
    Parent *parent;
    char pad_10[0x30 - 0x10];
    unsigned int count;
} Obj;

typedef struct Rot {
    float c;
    float s;
} Rot;

extern unsigned char D_0023D6F4;
extern unsigned int D_0023CB38;
extern Rot D_003E6D18;

static __inline__ float Length(float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1]);
}

static __inline__ void SetLength(float *d, float len)
{
    float k = 1.0f / Length(d) * len;

    d[0] = d[0] * k;
    d[1] = d[1] * k;
}

void func_1979C0(Obj *o)
{
    unsigned int n;
    Pt *base;
    Pt *p;
    Pt *end;
    float c;
    float s;
    float x;
    float y;

    n = o->count;
    if (n != 0 && D_0023D6F4 != 0) {
        c = D_003E6D18.c;
        s = D_003E6D18.s;
        base = o->parent->pts;
        end = base + n;
        p = base;
        do {
            x = p->x;
            y = p->y;
            p->x = c * x - s * y;
            p->y = c * y + s * x;
            p++;
        } while (p != end);
        SetLength(&base[D_0023CB38 % n].x, 0.2f);
    }
}
