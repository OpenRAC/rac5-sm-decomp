/* RAC5 role
 * Symbol: func_126A18
 * Name: EmitCurvedBurst
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: medium
 * Behavior: Emits a burst of particles for one of three effects around a
 *   target. It takes the direction from the emitter to the target, or the
 *   forward axis of a shared matrix when they are at the same place, and
 *   builds two directions across it. Every particle gets a random position on
 *   a sphere around the target, a control point that is bent sideways by a
 *   random amount, and the cosine and sine of a roll angle scaled by its size
 *   and of a spin angle with a random sign. The ages are spread evenly over
 *   the burst.
 * Evidence: func_07B5E0 is the named routine PAR_Emit and func_0EBEC0 the
 *   named routine VEC_LookAtUpLeft. The effect groups come from D_002F2D20,
 *   which LEVEL_15:0x127328 fills for three effects, and the radii from the
 *   matching record in D_0015D3F8. What the effect looks like in the game is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x126A18, LEVEL_21.REL + 0x126A18; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x126A18 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 left;
    Vec3 up;
    Vec3 forward;
} Axes;

typedef struct {
    int pad00;
    float size_min;
    char pad08[8];
    float spin_min;
    int pad14;
    float bend_min;
    int pad1C;
    float spread;
    float size_range;
    float spin_range;
    float bend_range;
} Settings;

typedef struct {
    char pad00[0x14];
    Settings *settings;
    char pad18[8];
    Vec3 position;
    char pad2C[0xC];
} Group;

typedef struct {
    int key;
    Group group;
} Effect;

typedef struct {
    Effect effects[3];
    int tag;
} EffectTable;

typedef struct {
    int key;
    unsigned int flags;
    char pad08[0xC];
    float radius_min;
    float radius_max;
    char pad1C[0x60];
} EffectKind;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} View;

typedef struct {
    float age;
    Vec3 position;
    Vec3 start;
    Vec3 control;
    float roll_cosine;
    float roll_sine;
    float spin_cosine;
    float spin_sine;
} Particle;

extern EffectTable D_002F2D20;
extern EffectKind D_0015D3F8[];
extern View D_002F3D98;

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern float fabsf(float value);
extern float floorf(float value);
extern Particle *func_07B5E0(int *count, Group *group, int wanted);
extern void func_0EBEC0(Vec3 *left, Vec3 *up, const Vec3 *forward);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ View *GetView(void)
{
    return &D_002F3D98;
}

static __inline__ void NormalizeOr(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.3841858e-07f) {
        Copy(out, fallback);
    } else {
        float inverse = 1.0f / Sqrt(square);

        out->x = inverse * v->x;
        out->y = inverse * v->y;
        out->z = inverse * v->z;
    }
}

static __inline__ void MakeAxes(Axes *axes, const Vec3 *forward)
{
    func_0EBEC0(&axes->left, &axes->up, forward);
    Copy(&axes->forward, forward);
}

static __inline__ float NextSeed(float seed)
{
    float k = (float)(int)(seed * 7.826379e-06f);

    return fabsf((seed - k * 127773.0f) * 16807.0f - k * 2836.0f);
}

static __inline__ float RandomAngle(float seed)
{
    return seed * 2.9258362e-09f + -3.1415927f;
}

static __inline__ float RandomSign(float seed)
{
    return 1.0f - 2.0f * floorf(seed * 4.656613e-10f + 0.5f);
}

void func_126A18(int kind, const Vec3 *target, int wanted, float scale)
{
    Group *group = &D_002F2D20.effects[kind].group;
    Settings *settings = group->settings;
    float radius_min = scale * D_0015D3F8[kind].radius_min;
    float size_min = settings->size_min;
    float size_range = settings->size_range;
    float spin_min = settings->spin_min;
    float spin_range = settings->spin_range;
    float bend_min = settings->bend_min;
    float bend_range = settings->bend_range;
    float radius_range = (scale * D_0015D3F8[kind].radius_max - radius_min) * 4.656613e-10f;
    Axes axes;
    Vec3 offset;
    Vec3 direction;
    float step;
    float phase;
    float seed;

    Sub(&offset, target, &group->position);
    NormalizeOr(&direction, &offset, &GetView()->forward);
    MakeAxes(&axes, &direction);
    step = settings->spread * (1.0f / wanted);
    phase = 1.0f - settings->spread;
    seed = rand();
    while (wanted > 0) {
        int count;
        Particle *list = func_07B5E0(&count, group, wanted);
        Particle *particle;
        Particle *end;

        if (count == 0) {
            break;
        }
        end = list + count;
        for (particle = list; particle != end; particle++) {
            float size;
            float radius;
            float up;
            float yaw;
            float roll;
            float spin;
            float bend;
            float turn;
            float yaw_cosine, yaw_sine;
            float turn_cosine, turn_sine;
            float roll_cosine, roll_sine;
            float spin_cosine, spin_sine;
            float across;
            float dx, dy;
            float ox, oy, oz;
            float aside, above;
            float px, py, pz;
            float bx, by, bz;
            float cx, cy, cz;

            seed = NextSeed(seed);
            size = size_min + size_range * seed;
            seed = NextSeed(seed);
            radius = radius_min + radius_range * seed;
            seed = NextSeed(seed);
            up = seed * 9.313226e-10f + -1.0f;
            seed = NextSeed(seed);
            yaw = RandomAngle(seed);
            seed = NextSeed(seed);
            roll = RandomAngle(seed);
            seed = NextSeed(seed);
            spin = spin_min + spin_range * seed;
            seed = NextSeed(seed);
            bend = bend_min + bend_range * seed;
            seed = NextSeed(seed);
            turn = RandomAngle(seed);
            yaw_cosine = cosf(yaw);
            yaw_sine = Sqrt(1.0f - yaw_cosine * yaw_cosine);
            if (yaw < 0.0f) {
                yaw_sine = -yaw_sine;
            }
            across = Sqrt(1.0f - up * up);
            dx = yaw_cosine * across;
            dy = yaw_sine * across;
            turn_cosine = cosf(turn);
            turn_sine = Sqrt(1.0f - turn_cosine * turn_cosine);
            if (turn < 0.0f) {
                turn_sine = -turn_sine;
            }
            above = turn_sine * bend;
            aside = turn_cosine * bend;
            bx = axes.left.x * aside + axes.up.x * above;
            by = axes.left.y * aside + axes.up.y * above;
            bz = axes.left.z * aside + axes.up.z * above;
            ox = dx * radius;
            oy = dy * radius;
            oz = up * radius;
            px = target->x + ox;
            py = target->y + oy;
            pz = target->z + oz;
            cx = 2.0f * (px + bx) - ox;
            cy = 2.0f * (py + by) - oy;
            cz = 2.0f * (pz + bz) - oz;
            seed = NextSeed(seed);
            spin *= RandomSign(seed);
            roll_cosine = cosf(roll);
            roll_sine = Sqrt(1.0f - roll_cosine * roll_cosine);
            if (roll < 0.0f) {
                roll_sine = -roll_sine;
            }
            spin_cosine = cosf(spin);
            spin_sine = Sqrt(1.0f - spin_cosine * spin_cosine);
            if (spin < 0.0f) {
                spin_sine = -spin_sine;
            }
            particle->age = phase;
            Set(&particle->position, px, py, pz);
            particle->spin_cosine = spin_cosine;
            particle->spin_sine = spin_sine;
            particle->roll_cosine = roll_cosine * size;
            particle->roll_sine = roll_sine * size;
            Set(&particle->start, px, py, pz);
            Set(&particle->control, cx, cy, cz);
            phase += step;
        }
        wanted -= count;
    }
}
