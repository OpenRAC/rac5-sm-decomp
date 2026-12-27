/* RAC5 role
 * Symbol: func_185338
 * Name: Lvl05MiniBoss::update
 * Kind: recovered
 * Subsystem: Medical outpost / Mini boss
 * Confidence: high
 * Behavior: Per-frame update of the mini boss. State 1 holds back the
 *   player's weapons outside the arena and jumps to the death state when the
 *   fight was already won, state 2 waits for the player to reach the entrance,
 *   state 3 gives the weapons back and starts the intro. States 4 to 10 are
 *   the fight: a charge, two jumps along a curve that is raised in the middle,
 *   two attacks that drop markers, a pause and a rest. State 11 shrinks the
 *   boss, moves the camera, starts two sounds and runs 150 particles until the
 *   exit object is gone. From state 4 on it also plays the fight music and
 *   sets a flag of the player.
 * Evidence: The function is the update callback of the class in the actor
 *   tables. func_1865E8 enters a state and func_186E08 chooses the next one,
 *   func_187BB0 turns the boss to the player, func_182680 and func_182CB8
 *   create and drop the marker, func_1881B8 places the camera. The meaning of
 *   the weapon calls func_023E88 and func_0240B8 is inferred from their two
 *   index ranges.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x186790
 */

/* LEVEL_05.REL:0x186790 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

struct Volume;

typedef struct {
    Matrix matrix;
    char pad40[0x24];
    int flags;
} Actor;

typedef struct {
    struct Volume *volume;
    Actor *entrance;
    Actor *exit;
} Links;

typedef struct {
    char pad00[8];
    float speed;
} Animation;

typedef struct {
    char pad00[8];
    Vec3 start;
    Vec3 target;
    char pad20[0x18];
    Actor *marker;
    void *voice;
    int particles;
    u8 last_attack;
    u8 dropped;
    char pad46[3];
    signed char finished;
} Data;

typedef struct {
    Matrix matrix;
    char pad40[5];
    u8 state;
    u8 step;
    char pad47;
    Animation *animation;
    char pad4C[8];
    Links *links;
    Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float time;
    char pad74[2];
    u8 delay;
} Object;

typedef struct {
    Matrix matrix;
    char pad040[0x920];
    u64 flags;
    char pad968[0x38];
    int weapon;
    char pad9A4[8];
    int saved_weapon;
} Hero;

typedef struct {
    char pad00000[0x13728];
    int weapon;
} SaveData;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    char data[0x48];
} Particle;

typedef struct {
    int index;
} Chapter;

extern "C" {
extern Chapter D_002096F0;
extern SaveData *D_001E332C;
extern void *D_001F77B0;
extern Sound *D_001F775C;
extern Sound *D_001F7760;
extern char D_0038E2B8[];
extern Hero D_00220E40;

extern float sqrtf(float value);
extern float func_0013D8(void);
extern void func_001088(int slot, char *update, void *record);
extern void func_0036E8(int a, int b, float x, float y);
extern void func_003718(int a, int b, float x, float y);
extern void func_003A18(Vec4 *position, int a, float x, float y);
extern void func_022B60(Hero *hero, int state);
extern int func_023E60(int category, int selector);
extern int func_023E88(int category, int selector);
extern int func_0240B8(unsigned int category, int mode, int selector, int apply);
extern void func_0256B8(int a0, int a1, void (*completion)(Object *), void (*secondary)(Object *), Object *object, int a5, int a6);
extern void func_026210(int index, u8 value, u8 bit);
extern u32 func_026268(int index, u32 bit);
extern int func_0267B0(int arg);
extern void func_039D00(void *view);
extern float func_07A118(Object *object);
extern int func_07A140(Object *object, int mode);
extern void func_07A1C8(Object *object, u32 animation, float time);
extern void func_07A398(Object *object, u32 animation, float blend, int start, int restart, float time);
extern void func_07E070(Object *object, Sound *sound, void **voice, int a3, int a4, int a5, int a6, int a7, float volume, float pitch, float near_distance, float far_distance);
extern void func_07E1D8(void *voice);
extern int func_082088(const struct Volume *volume, const Vec4 *point);
extern void func_085740(u32 mode);
extern int func_0857A0(void);
extern void func_097D60(int slot, void (*function)(int pass, Object *object), Object *object, int layer);
extern void func_101510(void *effect, int count, char *settings, Vec4 *position, float size);
extern Actor *func_182680(Object *object);
extern char *func_182898(Object *object, Vec3 *position);
extern void func_182CB8(Actor *marker);
extern void func_1839D0(Object *object, Vec3 *position, Particle *particle, int index, float size);
extern void func_184320(Particle *particle);
extern void func_1849C0(Particle *particle);
extern Particle *func_185108(int index);
extern void func_1865E8(Object *object, int state);
extern int func_186E08(Object *object);
extern void func_186FB0(Object *object, Vec3 *target, float *direction, float *distance);
extern int func_187BB0(Object *object, float *distance);
extern void func_1880E8(Object *object);
extern void func_1881B8(Object *object);
extern void func_188638(int pass, Object *object);
extern char D_00003008[];
void func_185338(Object *object);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void SetWeapons(u32 first, u32 last, int apply)
{
    for (u32 i = first; i < last; i++) {
        if (func_023E88(i, -1)) {
            func_0240B8(i, 1, -1, apply);
        }
    }
}

static inline void EquipWeapons(u32 first, u32 last, int apply)
{
    for (u32 i = first; i < last; i++) {
        if (func_023E60(i, -1)) {
            func_0240B8(i, 2, -1, apply);
        }
    }
}

static inline int GetChapter(void)
{
    int chapter = D_002096F0.index;

    if (chapter == 0x16) {
        chapter = 3;
    } else if (chapter == 0x17) {
        chapter = 6;
    }
    return chapter;
}

static inline int IsUnlocked(int bit)
{
    return func_026268(GetChapter() * 2 + 2, bit);
}

static inline void NextState(Object *object)
{
    func_1865E8(object, func_186E08(object));
}

static inline void AddScaled(Vec3 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Move(Vec4 *position, const Vec4 *velocity, float time)
{
    position->x += velocity->x * time;
    position->y += velocity->y * time;
    position->z += velocity->z * time;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Offset(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled3(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void PlanarOffset(Vec3 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void SetLength(Vec4 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(squared < 2.3841858e-07f)) {
        float scale = length / Sqrt(squared);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void Curve(Vec4 *out, const Vec3 *from, const Vec3 *middle, const Vec3 *to, float t)
{
    float s = 1.0f - t;
    float a = s * s;
    float b = s * (t + t);
    float c = t * t;

    out->x = from->x * a + middle->x * b + to->x * c;
    out->y = from->y * a + middle->y * b + to->y * c;
    out->z = from->z * a + middle->z * b + to->z * c;
}

static inline void PlaySound(Object *object, Sound *sound, void **voice)
{
    if (sound) {
        func_07E070(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
    }
}

static inline void NormalizeFlat(Vec3 *v)
{
    float squared = v->x * v->x + v->z * v->z;

    if (!(squared < 2.3841858e-07f)) {
        float length = 1.0f;

        squared = length / Sqrt(squared);
        v->x = squared * v->x;
        v->z = squared * v->z;
    }
}

void func_185338(Object *object)
{
    Links *links = object->links;
    Data *data = object->data;

    switch (object->state) {
    case 1: {
        Hero *hero = &D_00220E40;

        if (!func_082088(links->volume, &hero->matrix.position)) {
            SetWeapons(2, 16, 0);
            SetWeapons(16, 20, 0);
            func_0267B0(0);
        }
        if (data->finished) {
            SetWeapons(16, 20, 0);
            SetWeapons(2, 16, 0);
            func_0267B0(0);
            object->state = 11;
            func_0256B8(2, 1, func_1880E8, 0, object, -1, 1);
            return;
        }
        object->delay = 150;
        if (IsUnlocked(3)) {
            func_0036E8(80, 3, 14.0f, 1.0f);
            func_003718(80, 3, 2.0f, 1.0f);
        }
        object->state = 2;
        break;
    }
    case 2: {
        Hero *hero = &D_00220E40;
        Actor *entrance = links->entrance;
        float x = hero->matrix.position.x - entrance->matrix.position.x;
        float z = hero->matrix.position.z - entrance->matrix.position.z;

        if (x * x + z * z < 1.0f) {
            func_022B60(hero, 1);
            hero->saved_weapon = hero->weapon;
            D_001E332C->weapon = hero->weapon;
            object->state = 3;
        }
        if (IsUnlocked(3)) {
            func_0036E8(80, 3, 14.0f, 1.0f);
            func_003718(80, 3, 2.0f, 1.0f);
        }
        break;
    }
    case 3:
        EquipWeapons(2, 16, 1);
        EquipWeapons(16, 20, 0);
        func_07A1C8(object, 16, 0.0f);
        func_026210(0x72, 1, 1);
        D_00220E40.saved_weapon = 0;
        object->flags &= ~0x20;
        object->flags |= 0x10;
        if (!IsUnlocked(3)) {
            func_0256B8(3, 1, func_1880E8, 0, object, -1, 1);
        } else {
            func_0036E8(80, 3, 14.0f, 1.0f);
            func_003718(80, 3, 2.0f, 1.0f);
            object->flags &= ~0x10;
            func_1865E8(object, 4);
        }
        break;
    case 4:
        if (object->step == 0) {
            float distance;

            if (func_187BB0(object, &distance)) {
                func_07A398(object, 16, 0.125f, 0, 1, 0.0f);
                object->time = distance + 3.0f;
                object->step = 1;
                object->animation->speed = 0.25f;
            }
        } else {
            Vec3 point;

            Move(&object->matrix.position, &object->matrix.forward, (2.0f / 25.0f));
            object->time -= (0.33333334f * STEP);
            if (object->time <= 0.0f) {
                NextState(object);
            }
            AddScaled(&point, &object->matrix.position, &object->matrix.forward, object->time * 0.2f);
        }
        break;
    case 5:
    case 6: {
        int flying = 0;

        if (object->step == 0) {
            if (func_187BB0(object, 0)) {
                func_07A398(object, 7, 0.125f, 0, 1, 0.0f);
                Copy(&data->start, &object->matrix.position);
                func_186FB0(object, &data->target, 0, 0);
                object->time = 0.0f;
                object->step = 1;
            }
        } else if (object->step == 1) {
            float time = func_07A118(object);

            if (time >= 0.2f) {
                if (time < 0.23333333f) {
                    func_101510(D_001F77B0, 100, D_0038E2B8, &object->matrix.position, 5.0f);
                }
                flying = 1;
            }
            if (func_07A140(object, 0)) {
                func_07A398(object, 6, 0.125f, 0, 1, 0.0f);
                object->step = 2;
            }
        } else if (object->step == 2) {
            float time = func_07A118(object);

            flying = 1;
            if (time >= 1.2333333f) {
                object->animation->speed = 0.1f;
            }
            if (object->time >= 1.0f) {
                Vec3 point;

                object->step = 3;
                func_07A398(object, 9, 0.125f, 0, 1, 0.0f);
                Copy(&point, &object->matrix.position);
                point.y += 0.5f;
                func_182898(object, &point);
            }
        } else if (func_07A140(object, 0)) {
            NextState(object);
            break;
        }
        if (flying) {
            Vec3 middle;

            func_097D60(10, func_188638, object, 0);
            object->time += (1.0f / 75.0f);
            if (object->time > 1.0f) {
                object->time = 1.0f;
            }
            Sub(&middle, &data->target, &data->start);
            AddScaled3(&middle, &data->start, &middle, 0.5f);
            middle.y += 150.0f;
            Curve(&object->matrix.position, &data->start, &middle, &data->target, object->time);
        }
        break;
    }
    case 7:
        if (object->step == 0) {
            if (func_187BB0(object, 0)) {
                data->marker = func_182680(object);
                func_07A398(object, 0, 0.125f, 0, 1, 0.0f);
                object->animation->speed = 0.5f;
                object->step = 1;
            }
        } else {
            if (data->marker && func_07A118(object) >= 0.76666665f) {
                Vec3 point;
                Vec3 direction;
                Vec3 offset;

                func_186FB0(object, &point, 0, 0);
                direction.y = 0.0f;
                PlanarOffset(&direction, &point, &data->marker->matrix.position);
                NormalizeFlat(&direction);
                Offset(&offset, &data->marker->matrix.position, &object->matrix.position);
                func_182CB8(data->marker);
                data->marker = 0;
            }
            if (func_07A140(object, 0)) {
                data->dropped++;
                if (data->dropped == 2) {
                    NextState(object);
                } else {
                    func_07A398(object, 15, 0.125f, 0, 1, 0.0f);
                    object->animation->speed = 0.5f;
                    object->time = 0.0f;
                    object->step = 0;
                }
            }
        }
        break;
    case 8:
        object->time += (1.0f / 25.0f);
        if (object->time >= 1.5f || (object->flags & 0x200000)) {
            NextState(object);
        }
        break;
    case 9:
        if (object->step == 0) {
            if (func_187BB0(object, 0)) {
                data->marker = func_182680(object);
                func_07A398(object, 0, 0.125f, 0, 1, 0.0f);
                object->step = 1;
            }
        } else {
            if (data->marker && func_07A118(object) >= 0.76666665f) {
                Vec3 point;
                Vec3 direction;

                func_186FB0(object, &point, 0, 0);
                direction.y = 0.0f;
                PlanarOffset(&direction, &point, &data->marker->matrix.position);
                NormalizeFlat(&direction);
                func_182CB8(data->marker);
                data->marker = 0;
            }
            if (func_07A140(object, 0)) {
                data->dropped++;
                if (data->dropped == 3) {
                    func_1865E8(object, 11);
                } else {
                    data->marker = func_182680(object);
                    func_07A398(object, 0, 0.125f, 0, 1, 0.0f);
                    object->step = 1;
                }
            }
        }
        break;
    case 10:
        if (object->step == 0) {
            if (func_187BB0(object, 0)) {
                func_07A398(object, 17, 0.125f, 0, 1, 0.0f);
                object->time = 0.0f;
                object->step = 1;
            }
        } else {
            object->time += (1.0f / 25.0f);
            if (object->time >= 3.0f) {
                NextState(object);
            }
        }
        break;
    case 11:
        if (object->step == 0) {
            float length;

            object->time += 0.008f;
            if (object->time > 1.0f) {
                object->time = 1.0f;
            }
            length = object->time * -4.0f + 5.0f;
            SetLength(&object->matrix.right, length);
            SetLength(&object->matrix.forward, length);
            SetLength(&object->matrix.up, length);
            func_1881B8(object);
            func_039D00(0);
            if (object->time == 1.0f) {
                PlaySound(object, D_001F775C, 0);
                PlaySound(object, D_001F7760, &data->voice);
                object->time = 0.0f;
                object->step = 1;
            }
        } else if (object->step == 1) {
            Particle *particle;
            u32 i;

            if (object->time >= 1.0f && !func_0857A0()) {
                func_001088(0, D_00003008, 0);
                func_085740(2);
            }
            particle = func_185108(data->particles);
            for (i = 0; i < 150; i++) {
                func_184320(particle);
                func_1849C0(particle);
                func_1839D0(object, 0, particle, i, 0.3f);
                particle++;
            }
            object->time += (1.0f / 25.0f);
            if (object->time >= 6.0f) {
                object->step = 2;
                if (data->voice) {
                    func_07E1D8(data->voice);
                    data->voice = 0;
                }
            }
        } else if (object->step == 2) {
            if ((links->exit->flags & 1) == 0) {
                SetWeapons(16, 20, 1);
                SetWeapons(2, 16, 1);
                func_026210(0x72, 1, 0);
                object->flags |= 0x10;
                func_0256B8(2, 1, func_1880E8, 0, object, -1, 1);
            }
        }
        break;
    }
    if (object->state >= 4) {
        func_0036E8(75, 2, 14.0f, 1.0f);
        func_003718(75, 2, 2.0f, 1.0f);
        func_003A18(&object->matrix.position, 0, 10.0f, -func_0013D8());
        D_00220E40.flags |= 1UL << 60;
    }
}
