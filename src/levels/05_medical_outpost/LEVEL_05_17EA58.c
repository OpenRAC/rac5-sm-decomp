/* RAC5 role
 * Symbol: func_17EA58
 * Name: UpdateEyeBeam
 * Kind: inferred
 * Subsystem: Enemies / Eye beam
 * Confidence: medium
 * Behavior: Runs the firing state of the eye object. It starts the beam
 *   sound once, turns the object toward a point 0.75 above the player
 *   position, builds three perpendicular axes, and moves a charge value up to
 *   1. When the first charge is full the second starts, then the player is hit
 *   through func_03A100 with code 0x2A and the counter D_001F76BC goes up to
 *   at most 10. It draws a glow and a flare in front of the object, and the
 *   beam after the first charge.
 * Evidence: The caller is the update of the same object and calls it only in
 *   state 1; func_17E888 draws the beam model along the third axis with the
 *   charge as its length; func_07E070 starts a sound. The meaning of code 0x2A
 *   and of D_001F76BC is only partly known: the caller slows the turn rate
 *   with that counter.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17EA58; one complete USA placement
 */

/* LEVEL_05.REL:0x17EA58 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x30];
    Vec4 position;
} Player;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    int volume;
    unsigned char slowed;
} Definition;

typedef struct {
    char pad00[0x78];
    int voice;
} State;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x46 - 0x40];
    unsigned char beam;
    char pad47[0x54 - 0x47];
    Definition *definition;
    State *state;
    char pad5C[0x70 - 0x5C];
    float charge;
} Object;

extern Player D_00220E40;
extern Vec4 D_00206D88;
extern Sound *D_001F76C4;
extern unsigned int D_001F76BC;
extern int D_001F76EC;
extern int D_001F76F0;

extern float sqrtf(float x);
extern void func_07E070(Object *object, Sound *sound, int *voice, int a3, int a4, int a5, int a6, int a7, float volume, float pitch,
                        float near, float far);
extern void func_03A100(Player *player, int code);
extern void func_0997E0(Vec4 *position, Object *object, int texture, float length, unsigned int color, float size);
extern void func_0989B0(Vec4 *position, unsigned int texture, float width, float height, unsigned int color, int b);
extern void func_17E888(Object *object, float length);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline Player *GetPlayer(void)
{
    return &D_00220E40;
}

static inline void PlaySound(Object *object, Sound *sound, int *voice)
{
    if (sound != 0)
        func_07E070(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void LookAt(Object *object, const Vec4 *target, const Vec4 *up)
{
    Subtract(&object->forward, target, &object->position);
    Normalize(&object->forward);
    object->forward.w = 0.0f;
    Cross(&object->right, up, &object->forward);
    object->right.w = 0.0f;
    Normalize(&object->right);
    Cross(&object->up, &object->forward, &object->right);
    object->up.w = 0.0f;
}

void func_17EA58(Object *object)
{
    Definition *definition = object->definition;
    State *state = object->state;
    Vec4 target;
    Vec4 glow;
    Vec4 flare;
    float length;
    float full;

    if (state->voice == 0)
        PlaySound(object, D_001F76C4, &state->voice);
    Copy(&target, &GetPlayer()->position);
    target.y += 0.75f;
    target.w = 1.0f;
    LookAt(object, &target, &D_00206D88);
    length = 1.25f;
    full = 1.0f;
    if (object->beam == 0) {
        object->charge += 0.3333333432674408f;
        if (object->charge > full)
            object->charge = full;
        if (object->charge == full) {
            object->charge = 0.0f;
            object->beam = 1;
        }
        length = object->charge * 1.25f + 0.0f;
    } else if (object->beam == 1) {
        object->charge += 0.13333334028720856f;
        if (object->charge > full)
            object->charge = full;
        if (object->charge == full)
            object->beam = 2;
    } else if (object->beam == 2) {
        func_03A100(GetPlayer(), 0x2A);
        if (definition->slowed) {
            if (D_001F76BC < 10)
                D_001F76BC++;
        }
        object->beam = 3;
    }
    AddScaled(&glow, &object->position, &object->forward, length);
    glow.y += -0.10000000149011612f;
    func_0997E0(&glow, object, D_001F76EC, length, 0xFFFFFFFF, 0.20000000298023224f);
    AddScaled(&flare, &object->position, &object->forward, length * 2.0f);
    func_0989B0(&flare, D_001F76F0, 0.4000000059604645f, 0.4000000059604645f, 0xFFFFFFFF, 0);
    if (object->beam != 0)
        func_17E888(object, object->charge);
}
