/* RAC5 role
 * Symbol: func_1B4058
 * Name: DrawBeamQuad
 * Kind: descriptive
 * Subsystem: Bosses / LunaBoss
 * Confidence: high
 * Behavior: Draws a thin beam between two points. It takes half of the
 *   difference of the points, builds a side vector of length 0.1 at right
 *   angles to it and to the third row of the view matrix, and passes the
 *   middle of the two points with both vectors to the quad drawing function,
 *   with a fixed texture setup and the color 0xFF007FFF. The side vector keeps
 *   its raw length when it is almost zero. Returns nothing.
 * Evidence: func_003480 returns the pointer in the word at
 *   LEVEL_08:0x237DD4, read here as a matrix of four rows. func_0A5B20 writes
 *   six vertices at the center plus and minus the two vectors. A part of the
 *   LunaBoss draw code (LEVEL_08:0x1AFB10) calls it with a joint position and
 *   a target.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B4058; one complete USA placement
 */

/* LEVEL_08.REL:0x1B4058 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 axis[4];
} View;

extern int D_002E7138;

extern View *func_003480(void);
extern void func_0A5B20(Vec3 *center, Vec3 *side, Vec3 *half, unsigned int setup, unsigned int color);
extern float sqrtf(float x);

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline int SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (square < 2.384185791015625e-07f)
        return 0;
    k = length / sqrtf(square);
    Scale(v, k);
    return 1;
}

void func_1B4058(Vec3 *from, Vec3 *to)
{
    Vec3 half;
    Vec3 side;
    Vec3 center;
    View *view;

    Sub(&half, to, from);
    Scale(&half, 0.5f);
    view = func_003480();
    Cross(&side, &half, &view->axis[2]);
    SetLength(&side, 0.1f);
    Add(&center, from, &half);
    func_0A5B20(&center, &side, &half, (D_002E7138 << 16) | 0x78001059, 0xFF007FFF);
}
