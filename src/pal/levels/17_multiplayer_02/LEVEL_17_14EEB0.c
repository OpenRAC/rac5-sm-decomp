/* RAC5 role
 * Symbol: func_14EEB0
 * Name: EmitBeaconSparks
 * Kind: descriptive
 * Subsystem: Multiplayer / Beacon effects
 * Confidence: medium
 * Behavior: When the timer of the object is past 0.7 it sets the timer to
 *   zero, takes a fixed point of the object to world space and turns the
 *   direction of the message by a random angle between 5 and 45 degrees. It
 *   starts one effect along that direction, flattened and scaled to 0.05, and
 *   a second one the opposite way, and plays the sound of the object when it
 *   is loaded. Returns nothing.
 * Evidence: The function at LEVEL_17:0x14F3A8 calls it for flag 2 of the
 *   state, next to three notification texts for players. func_103B00
 *   transforms a point by a matrix, func_102FF8 rotates a vector and
 *   func_073C48 starts a sound. The type of the object is not confirmed; the
 *   code lies between the callbacks of HomingBeacon and HoverMine. What the
 *   effect group D_002D63BC contains is not established.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1501A8
 */

/* LEVEL_17.REL:0x1501A8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    Matrix matrix;
    char pad40[0x30];
    float timer;
} Object;

typedef struct {
    int id;
    Vec3 *direction;
} Message;

extern Sound *D_001B11B0;
extern Vec3 D_001C6D08;
extern float D_002D63B8;
extern int D_002D63BC;

extern int rand(void);
extern void func_103B00(Vec3 *out, const Matrix *matrix, const Vec3 *point);
extern void func_102FF8(void *out, void *direction, float angle);
extern void func_0D41C0(int group, Vec3 *position, Vec3 *velocity, float a, float b, float c, float d, float e, float f, unsigned int color, int h, int i);
extern void func_073C48(Object *object, Sound *sound, float volume, float pitch, float near_distance, float far_distance, int *handle, int a, int b, int c, int d, int e);

static inline float RandRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * 4.656612873077393e-10f);
}

void func_14EEB0(Object *object, Message *message)
{
    Vec3 position;
    Vec3 velocity;
    Vec3 *direction;

    if (object->timer > 0.7f) {
        object->timer = 0.0f;
        func_103B00(&position, &object->matrix, &D_001C6D08);
        direction = message->direction;
        func_102FF8(&velocity, direction, RandRange(0.08726647f, 0.7853982f));
        velocity.y = 0.0f;
        velocity.x *= 0.06f;
        velocity.z *= 0.06f;
        func_0D41C0(D_002D63BC, &position, &velocity, 0.06f, 0.16f, 0.0f, (36.0f / STEP), 12.5f, D_002D63B8, 0xFFFFFFFF, 1, 0);
        velocity.x = -velocity.x;
        velocity.z = -velocity.z;
        func_0D41C0(D_002D63BC, &position, &velocity, 0.06f, 0.16f, 0.0f, (36.0f / STEP), 12.5f, D_002D63B8, 0xFFFFFFFF, 0, 0);
        if (D_001B11B0 != 0)
            func_073C48(object, D_001B11B0, D_001B11B0->volume, D_001B11B0->pitch, D_001B11B0->near_distance, D_001B11B0->far_distance, 0, 0, 0, 0, 0, 1);
    }
}
