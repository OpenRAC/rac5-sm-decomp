/* Local USA REL link with gnu-ee-trial-divpad-blockmove emits 680 of 884 bytes.
 * The first difference is +0x0.
 * Revisit the position snapshot and confirm the local launch tables in both modules.
 */
/* Spawns and launches debris at five transform keys and starts one sound. */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} ClassEntry;

typedef struct {
    char pad00[0x34];
    ClassEntry *entries;
    unsigned int count;
} ClassManager;

typedef struct {
    char pad00[0x24];
    int word24;
} DebrisBody;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    DebrisBody *body;
} Actor;

typedef struct {
    char pad00[0x14];
    float value14, value18, value1C, value20;
} Sound;

typedef struct Voice Voice;

extern ClassManager *D_001F5990;
extern const unsigned int D_00210098[];
extern const int D_002100E0[];
extern char D_002100C8[];
extern Sound *D_001F68AC;

extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern float sqrtf(float);
extern Actor *func_076150(void *entry, unsigned int key, int a, int b);
extern float func_076A90(Actor *self, Matrix *dest, int key);
extern void func_11B638(void *dest, void *local, void *parent);
extern void func_1BBC00(Actor *actor, void *body, char *settings, void *direction, int mode);
extern void func_07A5B0(Actor *actor, int sound, Voice **handle, int loop, int c4, int b1,
                        unsigned char priority, int b0, float value14,
                        float value18, float value1C, float value20);

static __inline__ ClassEntry *FindDebrisClass(void)
{
    ClassManager *manager = D_001F5990;
    unsigned int i;

    for (i = 0; i < manager->count; ++i) {
        if (manager->entries[i].id == 0xF5EC159CU)
            return &manager->entries[i];
    }
    return 0;
}

static __inline__ void SetHorizontalLength(Vec4 *direction, float length)
{
    float squared = direction->x * direction->x + direction->z * direction->z;

    if (!(squared < 2.384185791015625e-07f)) {
        float scale = length / sqrtf(squared);
        direction->x = scale * direction->x;
        direction->z = scale * direction->z;
    }
}

void func_16EAA0(Actor *self)
{
    Vec4 origin = self->matrix.position;
    int played = 0;
    unsigned int i;

    for (i = 0; i < 5; ++i) {
        unsigned int key = D_00210098[i];
        ClassEntry *entry = FindDebrisClass();
        Actor *debris;
        DebrisBody *body;
        Sound *sound;
        Vec4 direction;
        float angle;

        if (entry == 0)
            continue;
        debris = func_076150(entry, key, 0, 0xFF);
        if (debris == 0)
            continue;

        func_076A90(self, &debris->matrix, D_002100E0[i]);
        func_11B638(debris, debris, self);
        direction.x = debris->matrix.position.x - origin.x;
        direction.z = debris->matrix.position.z - origin.z;
        angle = (float)rand() * 4.656612873077393e-10f * 0.2617993950843811f
                + 0.7853981852531433f;
        SetHorizontalLength(&direction, cosf(angle));
        direction.y = sinf(angle);
        body = debris->body;
        body->word24 = 0;
        func_1BBC00(debris, body, D_002100C8, &direction, -1);

        sound = D_001F68AC;
        if (sound != 0 && played == 0) {
            played = 1;
            func_07A5B0(debris, (int)sound, 0, 0, 0, 0, 0, 1, sound->value14,
                        sound->value18, sound->value1C, sound->value20);
        }
    }
}
