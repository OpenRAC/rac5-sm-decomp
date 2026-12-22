/* RAC5 role
 * Symbol: func_17E2A0
 * Name: Lvl05Eye_Update
 * Kind: descriptive
 * Subsystem: Moby / Lvl05Eye
 * Confidence: high
 * Behavior: Update callback of the eye. It does nothing while the player is
 *   outside the trigger volume of its definition. Inside, it starts a looped
 *   sound once, hands over to func_17EA58 in phase 1, and otherwise runs the
 *   beam effect and turns the eye about its up axis, slower for a higher
 *   D_001F76BC when the definition asks for it. While the flattened forward
 *   vector is close to the facing kept in its state it chooses state 1 when
 *   the player is almost straight ahead within 10 units and state 2 when not,
 *   and state 0 when it points elsewhere.
 * Evidence: The class callback table binds this address as Lvl05Eye::update.
 *   func_082088 tests a point against a volume, func_07E070 starts a sound,
 *   func_17EF38 draws the beam, func_11FD58 builds a rotation about an axis
 *   and func_17F428 sets the state. D_00220E40 is the player record with its
 *   position at +0x30. What D_001F76BC counts is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x17E2A0; one complete USA placement
 */

/* LEVEL_05.REL:0x17E2A0 */
typedef struct {
    float x, y;
} Vec2;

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
    int pad00[2];
    Vec2 facing;
    char pad10[0x74 - 0x10];
    int voice;
} State;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x45 - 0x40];
    unsigned char phase;
    char pad46[0x54 - 0x46];
    Definition *definition;
    State *state;
} Object;

extern Player D_00220E40;
extern Sound *D_001F76C0;
extern unsigned int D_001F76BC;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_082088(int volume, const Vec4 *point);
extern void func_07E070(Object *object, Sound *sound, int *voice, int a3, int a4, int a5, int a6, int a7, float volume, float pitch,
                        float near, float far);
extern void func_17EA58(Object *object);
extern void func_17EF38(Object *object);
extern void func_17F428(Object *object, unsigned int state);
extern void func_11FD58(Vec4 *matrix, const Vec4 *axis, float angle);
extern void func_121498(Object *out, const Object *in, const Vec4 *matrix);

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

typedef struct {
    unsigned char value;
} Flag;

static inline Flag IsUnit(const Vec4 *v)
{
    Flag unit;

    unit.value = fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 9.999999747378752e-06f;
    return unit;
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

static inline float NormalizeTo(Vec2 *v, float wanted)
{
    float square = v->x * v->x + v->y * v->y;
    float length;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    square = wanted / length;
    v->x = square * v->x;
    v->y = square * v->y;
    return length;
}

static inline void Flatten(Vec2 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->z;
}

static inline float Dot2(const Vec2 *a, const Vec2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static inline void Renormalize(Object *object)
{
    if (!IsUnit(&object->up).value) {
        Normalize(&object->right);
        Normalize(&object->up);
        Normalize(&object->forward);
    }
}

void func_17E2A0(Object *object)
{
    Definition *definition = object->definition;
    State *state = object->state;
    Vec4 matrix[3];
    Vec2 forward;
    Vec2 delta;
    float rate;
    float slow;
    float distance;

    if (!func_082088(definition->volume, &GetPlayer()->position))
        return;
    if (state->voice == 0)
        PlaySound(object, D_001F76C0, &state->voice);
    if (object->phase == 1) {
        func_17EA58(object);
        return;
    }
    func_17EF38(object);
    rate = 0.018000001087784767f;
    if (definition->slowed && D_001F76BC > 2) {
        if (D_001F76BC < 6)
            slow = 0.05000000074505806f;
        else if (D_001F76BC < 9)
            slow = 0.0989999994635582f;
        else
            slow = 0.15000000596046448f;
        rate = (1.0f - slow) * 0.018000001087784767f;
    }
    func_11FD58(matrix, &object->up, rate);
    func_121498(object, object, matrix);
    Renormalize(object);
    Flatten(&forward, &object->forward);
    NormalizeTo(&forward, 1.0f);
    if (Dot2(&forward, &state->facing) >= 0.699999988079071f) {
        Player *player = GetPlayer();

        delta.x = player->position.x - object->position.x;
        delta.y = player->position.z - object->position.z;
        distance = NormalizeTo(&delta, 1.0f);
        if (Dot2(&forward, &delta) >= 0.9900000095367432f && distance <= 10.0f)
            func_17F428(object, 1);
        else
            func_17F428(object, 2);
    } else {
        func_17F428(object, 0);
    }
}
