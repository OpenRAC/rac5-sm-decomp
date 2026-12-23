/* RAC5 role
 * Symbol: func_138DA0
 * Name: UpdateAirRaceMineSparks
 * Kind: descriptive
 * Subsystem: Moby classes / AirRaceMine
 * Confidence: high
 * Behavior: Keeps four electric arcs around a mine. When the mine is not
 *   drawn or farther than 100 units it releases them. A running arc is updated
 *   and, when it has finished, released with a short random pause. When the
 *   pause is over a new arc starts 0.75 units from the centre of the mine:
 *   toward a random point one unit around its target when the mine holds one,
 *   down to the ground inside a cone that widens with the height, cut where a
 *   line test hits something, or 4 units in a random direction when no height
 *   is known.
 * Evidence: AirRaceMine::update (LEVEL_22:0x110758) calls this function in
 *   states 1 and 2 with the same object, func_067730 is the accepted segment
 *   emitter update, func_067680 starts a record from two points and an axis,
 *   func_01F0E8 is the line test, and func_139EE8 releases the four records.
 *   That the height 0x1EC is the distance to the ground follows from its use
 *   as a negative y offset.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x138DA0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x138DA0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float range;
    float value_04;
    float length;
} Settings;

typedef struct Object Object;

typedef struct {
    char pad_00[0x30];
    signed char state;
    char pad_31[0xB];
} Beam;

typedef struct {
    Beam beams[4];
    char pad_0F0[0x70];
    Vec3 starts[4];
    Vec3 ends[4];
    float timers[4];
    char pad_1D0[0x10];
    Object *target;
    char pad_1E4[4];
    float distance;
    float height;
    char pad_1F0[8];
    unsigned char active[4];
} Mine;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0xE];
    Settings *settings;
    Mine *mine;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x20];
} Contact;

extern char D_00362F90[];
extern char D_001EB008[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_139EE8(Object *object);
extern void func_067BA8(Beam *beam);
extern void func_067730(Beam *beam);
extern int func_01F0E8(float *reached, Contact *contact, const Vec3 *origin, const Vec3 *direction, float distance, unsigned int mask, unsigned int value, unsigned int reject);
extern void func_067680(Beam *beam, void *kind, Vec3 *start, Vec3 *end, void *axis);

static __inline__ float Random(void)
{
    return rand() * 4.6566129e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle, cosine, sine, ring;

    out->z = rand() * 9.3132257e-10f - 1.0f;
    angle = rand() * 2.9258362e-09f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    ring = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float scale = length / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float scale = 1.0f / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void CopyWithLength(Vec3 *out, const Vec3 *in, float length)
{
    float scale = length / Sqrt(in->x * in->x + in->y * in->y + in->z * in->z);

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ int IsFinished(const Beam *beam)
{
    return beam->state == 3;
}

static __inline__ float Blend(const float *from, const float *to, float t)
{
    return (*to - *from) * t + *from;
}

static __inline__ float Limit(float value, float twice)
{
    float low = value + __builtin_fabsf(value);

    return (low + twice - __builtin_fabsf(twice - low)) * 0.25f;
}

static __inline__ float GetSpread(float t)
{
    float narrow = 1.5f;
    float wide = 7.0f;

    return Blend(&narrow, &wide, t);
}

void func_138DA0(Object *object)
{
    Mine *mine = object->mine;
    Settings *settings = object->settings;
    int i;

    if (mine == 0 || settings == 0)
        return;
    if (!(object->flags & 0x200) || mine->distance > 100.0f) {
        func_139EE8(object);
        return;
    }
    for (i = 0; i < 4; i++) {
        if (mine->active[i]) {
            if (IsFinished(&mine->beams[i])) {
                func_067BA8(&mine->beams[i]);
                mine->timers[i] = RandomRange(0.001f, 0.05f);
                mine->active[i] = 0;
            } else {
                func_067730(&mine->beams[i]);
            }
        } else {
            mine->timers[i] -= 0.033333335f;
            if (!(mine->timers[i] > 0.0f)) {
                Vec3 start;
                Vec3 end;

                if (object->state == 2 && mine->target != 0) {
                    float length;

                    RandomDirection(&end);
                    Add(&end, &end, &mine->target->position);
                    Subtract(&start, &object->position, &end);
                    length = Length(&start);
                    SetLength(&start, length - 0.75f);
                    Add(&start, &start, &end);
                } else if (mine->height != -1.0f) {
                    Vec3 direction;
                    Contact contact;
                    float reached;
                    float length;

                    RandomDirection(&start);
                    start.y = -__builtin_fabsf(start.y);
                    Normalize(&start);
                    end.y = -mine->height;
                    end.x = start.x * GetSpread(mine->height / settings->range);
                    end.z = start.z * GetSpread(mine->height / settings->range);
                    SetLength(&start, 0.75f);
                    Add(&start, &start, &object->position);
                    Add(&end, &end, &object->position);
                    Subtract(&direction, &end, &start);
                    length = Length(&direction);
                    Normalize(&direction);
                    if (func_01F0E8(&reached, &contact, &start, &direction, length, 0x78, 0, 0)) {
                        Scale(&direction, reached);
                        Add(&end, &start, &direction);
                    } else {
                        Scale(&direction, Limit(length, settings->length * 2.0f));
                        Add(&end, &start, &direction);
                    }
                } else {
                    RandomDirection(&start);
                    SetLength(&start, 0.75f);
                    CopyWithLength(&end, &start, 4.0f);
                    Add(&start, &start, &object->position);
                    Add(&end, &end, &object->position);
                }
                *(mine->starts + i) = start;
                *(mine->ends + i) = end;
                func_067680(&mine->beams[i], D_00362F90, &mine->starts[i], &mine->ends[i], D_001EB008);
                mine->active[i] = 1;
                mine->timers[i] = 0.0f;
            }
        }
    }
}
