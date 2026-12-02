/* USA LEVEL_08.REL [0x188ED8, 0x189358). GNU EE divpad link has 1156 of
 * 1152 expected bytes and first differs at +0x68. Recheck how the three
 * angle pairs share their sine calculations and live ranges.
 */
typedef struct Object Object;

typedef struct {
    float cosine;
    float sine;
} AnglePair;

typedef struct {
    AnglePair spin;
    AnglePair tilt;
} Orientation;

typedef struct {
    unsigned char pad_00[0x1C];
    Object *owner;
    Orientation first;
    Orientation second;
    Orientation initial;
    unsigned char active;
    unsigned char pad_51[3];
} Blade;

typedef struct {
    int count;
    Blade blades[10];
} BladeState;

struct Object {
    unsigned char pad_00[0x46];
    unsigned char state;
    unsigned char pad_47[0x11];
    BladeState *blades;
    unsigned char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    float period;
} BladeParams;

extern int D_00250AFC;
extern BladeParams D_00250B08;
extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern void func_0F83D8(Blade *blade, int group_id, BladeParams *params);

static inline float random_fraction(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float sine_from_cosine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    return angle < 0.0f ? -sine : sine;
}

static inline void initialize_motion(Orientation *motion)
{
    float speed = random_fraction() * 0.100000009f + 0.05f;
    float tilt = random_fraction() * 0.41887906f + 0.41887906f;
    float spin = random_fraction() * 6.28318548f - 3.14159274f;
    float spin_cosine = cosf(spin);
    float spin_sine = sine_from_cosine(spin, spin_cosine);
    float tilt_cosine = cosf(tilt);

    motion->tilt.sine = sine_from_cosine(tilt, tilt_cosine);
    motion->tilt.cosine = tilt_cosine;
    motion->spin.cosine = spin_cosine * speed;
    motion->spin.sine = spin_sine * speed;
}

int func_188ED8(Object *object)
{
    BladeState *state = object->blades;
    unsigned int i;

    for (i = 0; i < 10; i++) {
        Blade *blade = &state->blades[i];
        float tilt;
        float spin;
        float cosine;

        func_0F83D8(blade, D_00250AFC, &D_00250B08);
        tilt = random_fraction() * 0.104719743f + 0.209439531f;
        spin = random_fraction() * 6.28318548f - 3.14159274f;
        cosine = cosf(spin);
        blade->initial.spin.sine = sine_from_cosine(spin, cosine);
        blade->initial.spin.cosine = cosine;
        cosine = cosf(tilt);
        blade->initial.tilt.cosine = cosine;
        blade->initial.tilt.sine = sine_from_cosine(tilt, cosine);
        initialize_motion(&blade->first);
        initialize_motion(&blade->second);
        blade->active = 0;
        blade->owner = object;
    }
    state->count = 0;
    object->state = 0;
    object->flags |= 0x400;
    return 1;
}
