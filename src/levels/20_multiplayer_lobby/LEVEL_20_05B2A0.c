/* RAC5 role
 * Symbol: func_05B2A0
 * Name: EmitBoneParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Walks the 54 bone lines of D_00106270 and handles every line
 *   whose bone is marked in the given byte map. For each it transforms both
 *   end points with the character's matrix and allocates one particle at each
 *   third of the line. Every particle gets its owner, a random life of about
 *   one second, a random rise, turn and size, its distance from the
 *   character's vertical axis, and two mixed colors.
 * Evidence: func_0DC938 transforms a point by a matrix and func_075968
 *   allocates particles of the given emitter and returns the number granted.
 *   The table rows hold a bone index and two points in the character's space.
 *   The effect that owns the emitter is not identified.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x05B2A0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x05B2A0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 position;
} Matrix;

typedef struct {
    char pad_000[0x59C];
    Matrix *matrix;
} Character;

typedef struct {
    int bone;
    Vec3 start;
    Vec3 end;
} BoneLine;

typedef struct {
    Character *owner;
    float age;
    float rate;
    float rise;
    float radius;
    float spin;
    float angle;
    float top;
    float height;
    float drift;
    float size;
    unsigned int start_color;
    unsigned int end_color;
    float turn;
} Particle;

extern const BoneLine D_00106270[54];

extern int rand(void);
extern float sqrtf(float x);
extern Particle *func_075968(int *count, int emitter, int wanted);
extern void func_0DC938(Vec3 *out, const Matrix *matrix, const Vec3 *v);

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomFraction(void)
{
    return (float)rand() * 4.6566123179658803e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float ToRadians(float degrees)
{
    return degrees * 3.1415927f / 180.0f;
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Mix(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static inline float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static inline unsigned int MixColor(int from, int to, float t)
{
    float s = 1.0f - t;
    int r = (from & 0xFF) * s + (to & 0xFF) * t;
    int g = ((from >> 8) & 0xFF) * s + ((to >> 8) & 0xFF) * t;
    int b = ((from >> 16) & 0xFF) * s + ((to >> 16) & 0xFF) * t;
    int a = ((from >> 24) & 0xFF) * s + ((to >> 24) & 0xFF) * t;

    return (a << 24) | (b << 16) | (g << 8) | r;
}

void func_05B2A0(int emitter, Character *character, const unsigned char *bones)
{
    Matrix *matrix = character->matrix;
    Vec3 center;
    Vec3 axis;
    Vec3 end;
    Vec3 start;
    Vec3 point;
    Vec3 foot;
    unsigned int i;

    Copy(&center, &matrix->position);
    Set(&axis, center.x, 0.0f, center.z);
    for (i = 0; i < 54; i++) {
        if (bones && bones[D_00106270[i].bone]) {
            float along;

            func_0DC938(&start, matrix, &D_00106270[i].start);
            func_0DC938(&end, matrix, &D_00106270[i].end);
            for (along = 0.0f; along < 1.0f; along += 0.33333334f) {
                int count;
                Particle *list = func_075968(&count, emitter, 1);
                Particle *particle;
                Particle *last;

                if (count == 0)
                    break;
                last = list + count;
                Mix(&point, &start, &end, along);
                Set(&foot, point.x, 0.0f, point.z);
                for (particle = list; particle != last; particle++) {
                    float seconds;

                    particle->owner = character;
                    particle->age = 1.0f;
                    seconds = RandomRange(0.95f, 1.0f);
                    particle->rate = 1.0f / (seconds * 30.0f);
                    particle->rise = RandomRange(2.0f, 4.0f);
                    particle->radius = Distance(&axis, &foot);
                    particle->spin = ToRadians(RandomRange(720.0f, 1440.0f));
                    particle->angle = RandomRange(-3.1415927f, 3.1415927f);
                    particle->height = point.y - center.y;
                    particle->top = particle->height + RandomRange(1.0f, 3.0f);
                    particle->drift = RandomRange(0.1f, 0.8f);
                    particle->size = RandomRange(0.05f, 0.1f);
                    particle->start_color = MixColor(0x00FFFFFF, 0x000000FF, RandomFraction());
                    particle->end_color = MixColor(0x800000FF, 0x60FF0000, RandomFraction());
                    particle->turn = RandomRange(-720.0f, 720.0f) * 3.1415927f / 180.0f * seconds / 30.0f;
                }
            }
        }
    }
}
