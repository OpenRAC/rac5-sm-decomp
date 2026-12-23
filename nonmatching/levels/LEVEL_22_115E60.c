/* RAC5 role
 * Symbol: func_115E60
 * Name: AirRaceRings_Update
 * Kind: descriptive
 * Subsystem: Air race / Rings
 * Confidence: high
 * Behavior: In mode 0 it converts the two spin settings from degrees per
 *   second to radians per frame, builds the ring's rotation and a scaled
 *   copy of its transform, stores the length of the forward axis and the
 *   attached object, clears the progress values and enters mode 2 through
 *   func_116588. Mode 1 only draws the ring. Mode 2 moves the ring, starts
 *   its sound once when the passed flag is set and stops it otherwise, then
 *   draws it.
 * Evidence: Class callback AirRaceRings::update. func_0FCF78 builds a
 *   rotation from an axis and an angle, func_0FFB18 scales a transform,
 *   func_0733A8 starts and func_073510 stops a sound voice. The meaning of
 *   the four cleared values is still unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x115E60; 2 USA placements
 */

/* USA LEVEL_22.REL:0x115E60, 572 bytes, 2 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 572 bytes; 29 differing words by position, 27 after alignment; first difference
 * +0x24. No matching credit.
 * Remaining difference: order and registers of the two conversions from degrees. In retail
 * a block ends right after the two stores of the settings. A test of the third setting
 * against 1.0 there, as in the accepted ring drawing LEVEL_22:0x116590, that chooses a size
 * which is replaced before it is read makes the body exact, but retail holds no instruction
 * of it.
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_22:0x115E60 -- update callback of the AirRaceRings class: converts the ring settings to radians per frame and builds the ring transform on the first call, then runs the ring state each frame and starts or stops its sound. */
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

extern Sound *D_002E799C;

extern float sqrtf(float x);
extern void func_0FCF78(void *rotation, Vec3 *axis, float angle);
extern void func_0FCD58(Transform *out, Object *object);
extern void func_0FFB18(Transform *out, Transform *in, int unused, float x, float y, float z);
extern Object *func_116B90(Object *object);
extern void func_116588(Object *object, int unused, unsigned char mode);
extern void func_116D48(Object *object);
extern void func_1161A8(Object *object);
extern void func_116590(Object *object);
extern void func_1160A0(Object *object);
extern void func_0733A8(Object *object, Sound *sound, char **voice, int loop, int c4, int b1, unsigned char priority, int b0, float ratio0, float ratio1, float ratio2, float ratio3);
extern void func_073510(char *voice);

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
        func_0733A8(object, sound, voice, 0, 0, 0, 0, 1, sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
    }
}

static __inline__ float Radians(float degrees)
{
    return degrees * 3.1415927f / 180.0f;
}

void func_115E60(Object *object)
{
    Settings *settings = object->settings;
    State *state = object->state;

    switch (object->mode) {
    case 0:
        settings->spinY = Radians(settings->spinY) * 0.033333335f;
        settings->spinX = Radians(settings->spinX) * 0.033333335f;
        func_0FCF78(state->rotation, (Vec3 *)object->forward, settings->spinX);
        func_0FCD58(&state->transform, object);
        func_0FFB18(&state->transform, &state->transform, 0, 10.0f, 10.0f, 10.0f);
        Copy(&state->transform.position, (Vec3 *)object->position);
        state->length = Length((Vec3 *)object->forward);
        state->attached = func_116B90(object);
        state->value90 = 0.0f;
        state->value94 = 0.0f;
        state->passed = 0;
        state->value98 = 0.0f;
        state->value9C = 0.0f;
        func_116588(object, object->mode, 2);
        break;
    case 1:
        func_116D48(object);
        break;
    case 2:
        func_1161A8(object);
        if (state->passed) {
            func_116590(object);
            if (state->voice == 0) {
                StartSound(object, D_002E799C, &state->voice);
            }
            state->passed = 0;
        } else if (state->voice != 0) {
            func_073510(state->voice);
        }
        func_1160A0(object);
        func_116D48(object);
        break;
    }
}
