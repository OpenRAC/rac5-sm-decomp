/* RAC5 role
 * Symbol: func_0465A0
 * Name: EnterNextHeroState
 * Kind: descriptive
 * Subsystem: Hero / Movement states
 * Confidence: medium
 * Behavior: Does nothing while the requested state at 0xC6C equals the
 *   current one. Otherwise it runs the entry actions of the requested state, 1
 *   to 10: it starts the matching animation, and for some states plays a
 *   sound, sets a push vector from the forward direction or a constant, speeds
 *   up the hero and weapon animations, resets a timer, repositions the hero,
 *   or removes the part of the velocity along the up vector. States 7 and 8
 *   return early while the timer is below D_00123EBC. At the end the requested
 *   state is stored as the current one.
 * Evidence: func_042A18 stores an animation index and blends to it,
 *   func_0624D8 creates a positional sound from the records D_00104818 and
 *   D_00104820, and func_054DE8 resets the pose at a camera transform. The
 *   caller runs it once per hero update. The names of the states are not
 *   established.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x046668
 */

/* LEVEL_20.REL:0x046668 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0x14];
    float values[4];
} Sound;

typedef struct {
    char pad00[8];
    float speed;
} Animation;

typedef struct {
    char pad00[0x48];
    Animation *animation;
} Object;

typedef struct {
    char data[0x30];
} Camera;

typedef struct {
    char pad000[0x10];
    Vec3 up;
    char pad01C[0xEC];
    unsigned short state;
    unsigned short previous;
    char pad10C[0x5C];
    int moving;
    char pad16C[0x48];
    Vec3 velocity;
    char pad1C0[0x134];
    Vec3 forward;
    char pad300[0x278];
    float timer;
    char pad57C[0x20];
    Object *object;
    char pad5A0[4];
    Object *weapon;
    char pad5A8[0x6B4];
    Vec4 push;
    int next;
} Hero;

extern struct {
    Sound *value;
} D_00104818;
extern struct {
    Sound *value;
} D_00104820;
extern Vec4 D_0012DDB8;
extern float D_00123EBC;

extern void func_0E1388(Object *object);
extern int func_042A18(Hero *hero, unsigned int index, float blend, int first, int second, float rate);
extern void func_05EBD8(Object *object, float time, unsigned int index);
extern void func_0624D8(Object *object, Sound *sound, void *handle, int loop, int c, int b, unsigned char priority, int d,
                        float f0, float f1, float f2, float f3);
extern void func_032060(Hero *hero);
extern void func_003018(Camera *camera);
extern void func_054DE8(Hero *hero, Camera *camera);

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void SubtractScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x - b->x * k;
    out->y = a->y - b->y * k;
    out->z = a->z - b->z * k;
}

static __inline__ void Play(Object *object, Sound *sound)
{
    if (sound != 0)
        func_0624D8(object, sound, 0, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}

void func_0465A0(Hero *hero)
{
    Camera camera;

    if (hero->state == hero->next)
        return;
    switch (hero->next) {
    case 0:
        break;
    case 1:
        func_042A18(hero, 0x29, 0.125f, 0, 1, 0.0f);
        break;
    case 5:
        func_0E1388(hero->weapon);
        if (func_042A18(hero, 0xC, 0.10000000149011612f, 0, 1, 0.4000000059604645f))
            hero->object->animation->speed = 1.600000023841858f;
        if (hero->weapon != 0) {
            func_05EBD8(hero->weapon, 0.0f, 3);
            hero->weapon->animation->speed = 1.600000023841858f;
        }
        break;
    case 6:
        func_042A18(hero, 0x1A, 0.05000000074505806f, 0, 1, 0.0f);
        break;
    case 2:
        Play(hero->object, D_00104818.value);
        hero->moving = 1;
        Scale((Vec3 *)&hero->push, &hero->forward, 0.16799998f);
        func_042A18(hero, 4, 0.20000000298023224f, 0, 1, 0.0f);
        break;
    case 3:
        func_042A18(hero, 5, 0.20000000298023224f, 0, 1, 0.0f);
        break;
    case 4:
        Copy4(&hero->push, &D_0012DDB8);
        hero->moving = 0;
        Play(hero->object, D_00104820.value);
        func_042A18(hero, 6, 0.10000000149011612f, 0, 1, 0.0f);
        break;
    case 7:
        func_042A18(hero, 0x12, 0.15000000596046448f, 0, 1, 0.0f);
        if (hero->timer < D_00123EBC)
            return;
        hero->timer = 0.0f;
        break;
    case 8:
        hero->moving = 1;
        Scale((Vec3 *)&hero->push, &hero->forward, (0.07999999821186066f * STEP));
        func_042A18(hero, 0x13, 0.15000000596046448f, 0, 1, 0.0f);
        if (hero->timer < D_00123EBC)
            return;
        hero->timer = 0.0f;
        break;
    case 9:
        func_032060(hero);
        func_003018(&camera);
        func_054DE8(hero, &camera);
        break;
    case 10:
        func_042A18(hero, 0x5C, 0.05000000074505806f, 0, 1, 0.0f);
        SubtractScaled(&hero->velocity, &hero->velocity, &hero->up, Dot(&hero->velocity, &hero->up));
        break;
    }
    hero->state = hero->next;
    hero->previous = hero->next;
}
