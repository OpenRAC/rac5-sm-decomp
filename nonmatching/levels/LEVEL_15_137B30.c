/* LEVEL_15/21:0x137B30 emits timed particles and can play a positional sound. */

/* USA LEVEL_15 and LEVEL_21, gnu-ee-trial with -mno-check-zero-division.
 * 572 of 576 linked bytes in length, 71 differing words.
 * First differing word at body offset 0x80.
 * Reopen when further source evidence is available. Review the anchor-index ABI at the transform helper and recover the live origin and jitter temporaries.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[4];
    float progress, particleTime, soundTime;
} Effect;

typedef struct Ship Ship;
typedef struct Voice Voice;
typedef struct {
    char pad00[0x10];
    float distanceSquared;
} SoundObject;

typedef struct {
    float factor, pitch, volume;
    char pad14[0x14];
    float range;
} SoundFields;

typedef struct {
    char pad00[8];
    SoundFields fields;
} SoundPreset;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Listener;

extern Ship *D_002F4F88;
extern unsigned int D_00170E78;
extern int D_0015DE08[];
extern SoundObject D_002F2FE0[];
extern SoundPreset D_0015D5C8[];
extern Listener D_00177D78;

extern int rand(void);
extern unsigned int func_070360(void);
extern void func_061D40(Ship *, Vec3 *, int);
extern void func_0E6860(Vec3 *);
extern void func_114BB0(unsigned int, float *);
extern Voice *func_12B2C0(int, SoundObject *, void *, void **, float, float, float, float);

void func_137B30(Effect *effect)
{
    float step = effect->progress * 0.017543859779834747f * 3.0f + 1.0f;
    float time = effect->particleTime + step;
    int count = (int)time;
    int anchors;
    Vec3 point, origin, jitter;

    effect->particleTime = time;
    effect->soundTime += step * 0.1f;
    if (count == 0)
        return;

    effect->particleTime = time - (float)count;
    anchors = (int)func_070360();
    do {
        int anchor = anchors ? rand() % anchors : 0;
        func_061D40(D_002F4F88, &origin, anchor);
        --count;
        func_0E6860(&jitter);
        point.x = origin.x + jitter.x;
        point.y = origin.y + jitter.y;
        point.z = origin.z + jitter.z;
        func_114BB0(11, &point.x);
    } while (count != 0);

    if (1.0f <= effect->soundTime) {
        unsigned int limit = D_00170E78;
        unsigned int selected = (unsigned int)rand() % limit;
        float dx = D_00177D78.position.x - point.x;
        float dy = D_00177D78.position.y - point.y;
        float dz = D_00177D78.position.z - point.z;
        float distance = dx * dx + dy * dy + dz * dz;
        int index = D_0015DE08[selected];
        SoundObject *sound = &D_002F2FE0[index];
        if (!(sound->distanceSquared < distance)) {
            SoundFields *fields = &D_0015D5C8[index].fields;
            func_12B2C0(index, sound, &point, 0, fields->pitch, fields->volume,
                        fields->range, fields->factor);
        }
        effect->soundTime -= 1.0f;
    }
}
