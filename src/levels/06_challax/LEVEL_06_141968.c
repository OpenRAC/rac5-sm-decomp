/* RAC5 role
 * Symbol: func_141968
 * Name: DrawBlasterShot
 * Kind: descriptive
 * Subsystem: Gadgets / Blaster
 * Confidence: high
 * Behavior: Draws a blaster shot in one view when at least twenty vertices
 *   of room are left. It crosses the view direction with the flight direction
 *   to get a side vector, builds a strip of fourteen vertices from the shot
 *   back along its tail for the glow and submits it, then builds a narrower
 *   strip of six vertices for the bright core with its own material. Widths
 *   and front and back colors come from the row for the shot type, the texture
 *   coordinate scrolls with a value of the shot, and colors are written as
 *   half-scale floats.
 * Evidence: The function is called by LEVEL_01:0x14DD38, which lies next to
 *   BlasterShot::level_setup. The vertices go to the draw buffer at D_00289388
 *   with the room left in D_00289390, and func_091680 is the mesh submit call
 *   that the accepted LEVEL_01_104EC0 and LEVEL_01_181D68 use. D_0020BB00 is
 *   the row table that the accepted shot code LEVEL_01_14B048 and
 *   LEVEL_01_14D7C0 index by the same field.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x141968; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x141968 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0x1C];
    int row;
    char pad20[0x7C];
    float length;
    float frame;
} State;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x18];
    State *state;
} Actor;

typedef struct {
    char pad00[0xC];
    unsigned int glow_front;
    unsigned int glow_back;
    unsigned int core_front;
    unsigned int core_back;
    float glow_width;
    float core_width;
    char pad24[0x24];
} Row;

typedef struct {
    float s;
    float t;
    float q;
    float pad0C;
    float color[4];
    Vec4 position;
} Vertex;

typedef struct {
    unsigned int bits;
} ViewMask;

extern ViewMask D_001E5374;
extern int D_001F5E24;
extern int D_001F5E28;
extern const int D_001FF7F8[];
extern const Row D_0020BB00[];
extern Vertex *D_00289388[];
extern int D_00289390[];
extern int D_002893A8[];
extern int D_002893B0[];
extern int D_002893B8[];

extern float sqrtf(float x);
extern int func_091680(Vertex *vertices, int count, int state, int d, int e, int f, unsigned int view);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(Vec4 *out, const Vec4 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Lerp(Vec4 *out, const Vec4 *a, const Vec4 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ void SetLength(Vec4 *out, const Vec4 *v, float length)
{
    Scale(out, v, length / Sqrt(LengthSquared(v)));
}

static __inline__ void SetLengthSafe(Vec4 *out, const Vec4 *v, float length)
{
    float square = LengthSquared(v);

    if (square < 2.384185791015625e-07f)
        return;
    Scale(out, v, length / Sqrt(square));
}

static __inline__ void SetVertex(Vertex *vertex, float s, float t, unsigned int color, const Vec4 *position)
{
    vertex->s = s;
    vertex->t = t;
    vertex->q = 1.0f;
    vertex->color[0] = (color & 0xFF) * 0.5f;
    vertex->color[1] = ((color & 0xFF00) >> 8) * 0.5f;
    vertex->color[2] = ((color & 0xFF0000) >> 16) * 0.5f;
    vertex->color[3] = ((color & 0xFF000000) >> 24) * 0.5f;
    vertex->position.x = position->x;
    vertex->position.y = position->y;
    vertex->position.z = position->z;
    vertex->position.w = 1.0f;
}

#define SET_VERTEX(n, s, t, color, position) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 16 bytes shorter */ \
        SetVertex(&out[n], s, t, color, position); \
    } while (0)

static __inline__ void Submit(int count, int state)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001E5374.bits & (1 << view)) {
            Vertex *vertices = D_00289388[view];
            int size;

            D_002893A8[view] = 0;
            D_002893B0[view] = 0;
            D_002893B8[view] = -1;
            size = count * D_001FF7F8[(state >> 2) & 15];
            D_00289388[view] = (Vertex *)((char *)vertices + size);
            D_00289390[view] -= size;
            func_091680(vertices, count, state, 0, 0, 0, view);
        }
    }
}

void func_141968(Actor *actor, const Actor *camera, int view)
{
    State *state = actor->state;
    Vec4 side;
    Vec4 offset;
    Vec4 front_left;
    Vec4 front_right;
    Vec4 left1;
    Vec4 right1;
    Vec4 left2;
    Vec4 right2;
    Vec4 back_left;
    Vec4 back_right;
    Vec4 back;
    Vertex *vertex;
    Vertex *out;
    float phase;
    float first;
    float last;
    unsigned int front_color;
    unsigned int back_color;

    if (D_00289390[view] < 20 * (int)sizeof(Vertex))
        return;
    D_001E5374.bits = 1 << view;
    vertex = D_00289388[view];
    out = vertex;
    phase = state->frame;
    Cross(&side, &camera->forward, &actor->forward);
    if (LengthSquared(&side) < 2.384185791015625e-07f)
        Copy(&side, &actor->up);
    SetLength(&offset, &side, D_0020BB00[state->row].glow_width);
    Add(&front_left, &actor->position, &offset);
    Sub(&front_right, &actor->position, &offset);
    SetLength(&back, &actor->forward, -(state->length + 1.0f));
    Add(&back, &back, &actor->position);
    Add(&back_left, &back, &offset);
    Sub(&back_right, &back, &offset);
    Lerp(&left1, &front_left, &back_left, 0.3f);
    Lerp(&right1, &front_right, &back_right, 0.3f);
    Lerp(&left2, &front_left, &back_left, 0.7f);
    Lerp(&right2, &front_right, &back_right, 0.7f);
    last = phase + 1.0f;
    first = phase + 0.0f;
    front_color = D_0020BB00[state->row].glow_front;
    back_color = D_0020BB00[state->row].glow_back;
    SET_VERTEX(0, first, 0.0f, front_color, &front_left);
    SET_VERTEX(1, first, 0.0f, front_color, &front_left);
    SET_VERTEX(2, first, 1.0f, front_color, &front_right);
    SET_VERTEX(3, last, 0.0f, front_color, &left1);
    SET_VERTEX(4, last, 1.0f, front_color, &right1);
    SET_VERTEX(5, first, 0.0f, front_color, &left1);
    SET_VERTEX(6, first, 1.0f, front_color, &right1);
    SET_VERTEX(7, last, 0.0f, front_color, &left2);
    SET_VERTEX(8, last, 1.0f, front_color, &right2);
    SET_VERTEX(9, first, 0.0f, front_color, &left2);
    SET_VERTEX(10, first, 1.0f, front_color, &right2);
    SET_VERTEX(11, last, 0.0f, back_color, &back_left);
    SET_VERTEX(12, last, 1.0f, back_color, &back_right);
    SET_VERTEX(13, last, 1.0f, back_color, &back_right);
    vertex = out + 14;
    Submit(14, D_001F5E24);
    SetLengthSafe(&offset, &side, D_0020BB00[state->row].core_width);
    Add(&front_left, &actor->position, &offset);
    Sub(&front_right, &actor->position, &offset);
    SetLengthSafe(&back, &actor->forward, -state->length);
    Add(&back, &back, &actor->position);
    Add(&left1, &back, &offset);
    Sub(&right1, &back, &offset);
    front_color = D_0020BB00[state->row].core_front;
    back_color = D_0020BB00[state->row].core_back;
    out = vertex;
    SET_VERTEX(0, first, 0.0f, front_color, &front_left);
    SET_VERTEX(1, first, 0.0f, front_color, &front_left);
    SET_VERTEX(2, first, 1.0f, front_color, &front_right);
    SET_VERTEX(3, last, 0.0f, back_color, &left1);
    SET_VERTEX(4, last, 1.0f, back_color, &right1);
    SET_VERTEX(5, last, 1.0f, back_color, &right1);
    Submit(6, D_001F5E28);
}
