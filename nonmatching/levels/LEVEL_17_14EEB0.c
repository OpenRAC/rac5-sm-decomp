/*
 * USA LEVEL_17:14EEB0, 528 bytes. GNU EE trial compiler and assembler.
 * The strict link differs by 55 words beginning at +0x14. The named rand call
 * moves from +0x88 to +0x80. Reopen when the value held across the random
 * call explains its schedule and the vertical values passed to each effect.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Mat4 {
    float m[16];
} Mat4;

typedef struct Object {
    Mat4 transform;
    char pad40[0x30];
    float timer;
} Object;

typedef struct Event {
    void *player;
    Vec3 *direction;
} Event;

typedef struct SoundPreset {
    char pad00[0x14];
    float ratio[4];
} SoundPreset;

struct Voice;

extern Vec3 D_001C6D08;
extern SoundPreset *D_001B11B0;
extern int D_002D63BC;
extern float D_002D63B8;

extern int rand(void);
extern void func_103B00(Vec3 *out, Mat4 *transform, Vec3 *point);
extern void func_102FF8(void *out, void *direction, float angle);
extern void func_0D41C0(int group, Vec3 *pos, Vec3 *direction, unsigned int color,
                        int side, int mode, float a, float b, float c, float d,
                        float e, float f);
extern void func_073C48(Object *object, int sound, struct Voice **handle,
                        int loop, int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);

void func_14EEB0(Object *object, Event *event)
{
    Vec3 position;
    Vec3 direction;
    Vec3 *input;
    SoundPreset *sound;
    float angle, vertical;

    if (0.7f < object->timer) {
        object->timer = 0.0f;
        func_103B00(&position, &object->transform, &D_001C6D08);
        input = event->direction;
        angle = (float)rand() * 4.656612873077393e-10f;
        angle = angle * 0.6981317400932312f + 0.0872664675116539f;
        func_102FF8(&direction, input, angle);
        direction.y = 0.0f;
        direction.z *= 0.05000000447034836f;
        direction.x *= 0.05000000447034836f;
        vertical = direction.y;
        func_0D41C0(D_002D63BC, &position, &direction, 0xFFFFFFFFu,
                    1, 0, 0.06f, 0.16f, vertical, 36.0f, 15.0f, D_002D63B8);
        direction.x = -direction.x;
        direction.z = -direction.z;
        func_0D41C0(D_002D63BC, &position, &direction, 0xFFFFFFFFu,
                    0, 0, 0.06f, 0.16f, vertical, 36.0f, 15.0f, D_002D63B8);
        sound = D_001B11B0;
        if (sound) {
            func_073C48(object, (int)sound, 0, 0, 0, 0, 0, 1,
                        sound->ratio[0], sound->ratio[1], sound->ratio[2], sound->ratio[3]);
        }
    }
}
