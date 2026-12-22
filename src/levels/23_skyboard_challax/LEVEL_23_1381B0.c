/* RAC5 role
 * Symbol: func_1381B0
 * Name: SetSkyboardObjectState
 * Kind: inferred
 * Subsystem: Moby / Skyboard
 * Confidence: medium
 * Behavior: Changes the state of a skyboard object: starts an effect with
 *   its sound and sets a value from the ground distance, or stores the lap and
 *   the time.
 * Evidence: Its case table has 5 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1381B0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1381B0 */
struct Vec {
    float x;
    float y;
    float z;
};

struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
};

struct Data {
    char pad000[0x148];
    struct Vec direction;
    char pad154[0x9C];
    int lap;
    float time;
    char pad1F8[0xC];
    float light;
    float fade;
};

struct Moby {
    char pad00[0x30];
    struct Vec position;
    char pad3C[9];
    unsigned char state;
    char pad46[0x12];
    struct Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

struct Hit {
    struct Vec position;
    struct Vec normal;
    int material;
    float part;
};

extern struct {
    struct Sound *sound;
} D_00363004;
extern struct {
    int lap;
} D_001C73B8;
extern float sqrtf(float x);
extern void func_138018(struct Moby *moby);
extern void func_139EE8(struct Moby *moby);
extern void func_059148(void);
extern void func_077DD0(struct Moby *moby, struct Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f, float volume, float pitch, float near, float far);
extern int func_01F0E8(float distance, float *out, struct Hit *hit, struct Vec *origin, struct Vec *direction, unsigned int mask, unsigned int value, unsigned int reject);
extern float func_17E7E0(void *record);

static inline void PlaySound(struct Moby *moby, struct Sound *sound)
{
    if (sound != 0) {
        func_077DD0(moby, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

static inline void Copy(struct Vec *to, struct Vec *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static inline void Scale(struct Vec *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void Normalize(struct Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        Scale(v, 1.0f / sqrtf(square));
    }
}

static inline float *Clamp(float *value, float *low, float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

void func_1381B0(struct Moby *moby, unsigned char from, unsigned char to)
{
    struct Data *data;
    struct Vec direction;
    struct Hit hit;
    float distance;
    float ratio;
    float low;
    float high;

    if (from == to) {
        return;
    }
    data = moby->data;
    switch (to) {
    case 0:
        moby->timer = 0.0f;
        data->fade = 1.0f;
        break;
    case 1:
        moby->timer = 0.0f;
        moby->flags &= ~0x20;
        data->fade = 1.0f;
        break;
    case 2:
        moby->timer = 0.0f;
        break;
    case 3:
        func_138018(moby);
        func_139EE8(moby);
        func_059148();
        PlaySound(moby, D_00363004.sound);
        Copy(&direction, &data->direction);
        Normalize(&direction);
        if (func_01F0E8(12.0f, &distance, &hit, &moby->position, &direction, 120, 0, 0) != 0) {
            ratio = (distance - 4.0f) / 8.0f;
            low = 0.0f;
            high = 1.0f;
            ratio = *Clamp(&ratio, &low, &high);
            data->light = ratio * (0.3f - 0.2f) + 0.2f;
        } else {
            data->light = 0.3f;
        }
        moby->timer = 0.0f;
        moby->flags |= 0x20;
        break;
    case 4:
        moby->timer = 0.0f;
        moby->flags |= 0x20;
        data->fade = 1.0f;
        data->lap = D_001C73B8.lap;
        data->time = func_17E7E0(0) + 0.5f;
        break;
    }
    moby->state = to;
}
