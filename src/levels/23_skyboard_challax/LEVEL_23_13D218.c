/* RAC5 role
 * Symbol: func_13D218
 * Name: AirRaceRingsUpdate
 * Kind: descriptive
 * Subsystem: Mobys / AirRaceRings
 * Confidence: high
 * Behavior: Update callback of the air race rings. On the first call it
 *   converts the two spin settings from degrees per second to radians per
 *   frame, builds the ring transform, stores the length of the forward axis,
 *   clears the counters and moves on to state 2. In state 2 it runs the ring
 *   each frame, draws the passing effect and starts its sound when the ring
 *   was passed, stops the sound otherwise, and in both running states updates
 *   the ring drawing.
 * Evidence: It is the update method of the class AirRaceRings. The factor
 *   3.1415927 / 180 / 30 gives radians per frame at 30 frames, func_13D940
 *   changes the state, func_077DD0 starts a sound from D_003635B4 and
 *   func_077F38 stops it. func_13D948 draws the rings and uses the third
 *   setting, a scale. One marked statement of the source is a guess and has no
 *   effect.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x13D218; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x13D218 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct {
    float spinX;
    float spinY;
    float scale;
} Settings;

typedef struct {
    char pad00[0x14];
    float ratios[4];
} Sound;

typedef struct Object Object;

typedef struct {
    float rotation[4][4];
    Transform transform;
    Object *attached;
    char pad74[0x18];
    float length;
    float value90;
    float value94;
    float value98;
    float value9C;
    char padA0[5];
    unsigned char passed;
    char padA6[2];
    char *voice;
} State;

struct Object {
    float right[4];
    float up[4];
    float forward[4];
    float position[4];
    char pad40[5];
    unsigned char mode;
    char pad46[0xE];
    Settings *settings;
    State *state;
};

extern Sound *D_003635B4;

extern float sqrtf(float x);
extern void func_114BD0(void *rotation, Vec3 *axis, float angle);
extern void func_1149B0(Transform *out, Object *object);
extern void func_119AF8(Transform *out, Transform *in, int unused, float x, float y, float z);
extern Object *func_13DF48(Object *object);
extern void func_13D940(Object *object, int unused, unsigned char mode);
extern void func_13E100(Object *object);
extern void func_13D560(Object *object);
extern void func_13D948(Object *object);
extern void func_13D458(Object *object);
extern void func_077DD0(Object *object, Sound *sound, char **voice, int loop, int c4, int b1, unsigned char priority, int b0, float ratio0, float ratio1, float ratio2, float ratio3);
extern void func_077F38(char *voice);

static __inline__ void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void StartSound(Object *object, Sound *sound, char **voice)
{
    if (sound != 0) {
        func_077DD0(object, sound, voice, 0, 0, 0, 0, 1, sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
    }
}

void func_13D218(Object *object)
{
    Settings *settings = object->settings;
    State *state = object->state;
    float size;

    switch (object->mode) {
    case 0:
        settings->spinX = settings->spinX * 3.1415927f / 180.0f * 0.033333335f;
        settings->spinY = settings->spinY * 3.1415927f / 180.0f * 0.033333335f;
        /* FAKEMATCH: size is set again before its first use. Registers and order in retail show a branch on this
         * setting here that leaves no instruction. The comparison is the one of the drawing function
         * LEVEL_22:0x116590; what it chooses is a guess. */
        if (settings->scale != 1.0f)
            size = settings->scale;
        func_114BD0(state->rotation, (Vec3 *)object->forward, settings->spinX);
        func_1149B0(&state->transform, object);
        func_119AF8(&state->transform, &state->transform, 0, 10.0f, 10.0f, 10.0f);
        Copy(&state->transform.position, (Vec3 *)object->position);
        size = Length((Vec3 *)object->forward);
        state->length = size;
        state->attached = func_13DF48(object);
        state->value90 = 0.0f;
        state->value94 = 0.0f;
        state->passed = 0;
        state->value98 = 0.0f;
        state->value9C = 0.0f;
        func_13D940(object, object->mode, 2);
        break;
    case 1:
        func_13E100(object);
        break;
    case 2:
        func_13D560(object);
        if (state->passed) {
            func_13D948(object);
            if (state->voice == 0) {
                StartSound(object, D_003635B4, &state->voice);
            }
            state->passed = 0;
        } else if (state->voice != 0) {
            func_077F38(state->voice);
        }
        func_13D458(object);
        func_13E100(object);
        break;
    }
}
