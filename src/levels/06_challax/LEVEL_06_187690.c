/* RAC5 role
 * Symbol: func_187690
 * Name: AimCarrierBeams
 * Kind: descriptive
 * Subsystem: Actors / Carrier effects
 * Confidence: high
 * Behavior: Updates the three beams and the glow of an enemy that holds a
 *   target; without a target it does nothing. When the attachment point is
 *   within the reach of the enemy kind from the target, it only hides the
 *   beams. Otherwise all three beams run from the attachment point to the
 *   point at that reach from the target on the line between them, the third
 *   one with a random width of 0.1 to 0.3. The glow moves to the attachment
 *   point with a random angle and a random size of 0.1 to 0.5. Returns
 *   nothing.
 * Evidence: The function at LEVEL_06:0x187AE0 creates the three trails and
 *   the glow in the same fields, and the function at LEVEL_06:0x184340 calls
 *   this function in the frame update of the enemy. The reach comes from the
 *   table D_00212304, read with the signed kind at 0xD9 of the state. The
 *   names beam and glow follow the use of the records.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x187690; one complete USA placement
 */

/* LEVEL_06.REL:0x187690 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[4];
    unsigned char off;
    unsigned char hidden;
    char pad06[6];
    Vec3 start;
    float start_width;
    float w1C;
    Vec3 end;
    float end_width;
} Beam;

typedef struct {
    char pad00[4];
    unsigned char off;
    char pad05[7];
    Vec3 position;
    float size;
    float sine;
    float cosine;
} Glow;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Target;

typedef struct {
    float radius;
    float pad04[3];
} Reach;

typedef struct {
    char pad00[0x5C];
    Vec3 position;
    char pad68[0x2C];
    Beam *beams[3];
    Glow *glow;
    char padA4[8];
    Target *target;
    char padB0[0x29];
    signed char kind;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Object;

extern Reach D_00212304[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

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

static inline float Square(float x)
{
    return x * x;
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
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

static inline float RandRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.656612873077393e-10f);
}

static inline void SetAngle(Glow *glow, float angle)
{
    float cosine = cosf(angle);
    float square = 1.0f - cosine * cosine;
    float sine = sqrtf(square);

    if (angle < 0.0f)
        sine = -sine;
    glow->cosine = cosine;
    glow->sine = sine;
}

void func_187690(Object *o)
{
    State *state = o->state;

    if (state->target) {
        Vec3 from;
        Vec3 to;

        Copy(&from, &state->position);
        if (DistanceSquared(&from, &state->target->position) <= Square(D_00212304[state->kind].radius)) {
            state->beams[0]->hidden = 1;
            state->beams[1]->hidden = 1;
            state->beams[2]->hidden = 1;
        } else {
            Glow *glow;

            Sub(&to, &from, &state->target->position);
            SetLength(&to, D_00212304[state->kind].radius);
            Add(&to, &state->target->position, &to);
            Copy(&state->beams[0]->start, &from);
            Copy(&state->beams[0]->end, &to);
            state->beams[0]->hidden = 0;
            Copy(&state->beams[1]->start, &from);
            Copy(&state->beams[1]->end, &to);
            state->beams[1]->hidden = 0;
            Copy(&state->beams[2]->start, &from);
            Copy(&state->beams[2]->end, &to);
            state->beams[2]->end_width = state->beams[2]->start_width = RandRange(0.1f, 0.3f);
            state->beams[2]->hidden = 0;
            glow = state->glow;
            SetAngle(glow, RandRange(-3.1415927f, 3.1415927f));
            state->glow->size = RandRange(0.1f, 0.5f);
            Copy(&state->glow->position, &from);
            state->glow->off = 0;
        }
    }
}
