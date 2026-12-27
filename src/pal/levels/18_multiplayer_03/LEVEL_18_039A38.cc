/* RAC5 role
 * Symbol: func_039A38
 * Name: EnterPlayerState
 * Kind: descriptive
 * Subsystem: Hero / State
 * Confidence: high
 * Behavior: Applies the state that was requested for the player. If the new
 *   state differs from the current one it first runs the cleanup of the old
 *   state. A switch over 80 values then starts the animation and the sound of
 *   the new state and sets its vertical speed, gravity, frame limits and
 *   flags; some states hand over to their own function, hold the camera, or
 *   are refused while a cooldown runs. At the end the new state becomes the
 *   current one and the request is cleared.
 * Evidence: It calls the accepted LeavePlayerState (LEVEL_16_03B028) with
 *   the same record and reads the state at 0x100 and the request at 0x102.
 *   func_047C30 stores an animation index and starts it on the model at 0x59C,
 *   func_072BC8 plays a sound. The meaning of the single state values is not
 *   confirmed.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x039B28
 *   share this behavior
 */

/* LEVEL_18.REL:0x039B28 */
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
    Vec4 right;
    Vec4 up;
    Vec4 front;
} Basis;

typedef struct {
    float f[16];
} Matrix;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad00[8];
    float speed;
} Animation;

typedef struct {
    char pad00[0x20];
    unsigned int hash;
    char pad24[0x10];
} Part;

typedef struct {
    int pad00;
    Part *parts;
} Class;

typedef struct {
    char pad00[0x10];
    Vec4 up;
    char pad20[0x14];
    float height;
    char pad38[8];
    Class *type;
    unsigned char part;
    char pad45[3];
    Animation *animation;
    char pad4C[0x18];
    unsigned int flags;
    char pad68[8];
    float time;
    char pad74[4];
    unsigned int drawFlags;
} Object;

typedef struct {
    int pad00;
    void (*enter)(void *hero);
} Handler;

typedef struct {
    char pad000[0x10];
    Vec4 up;
    Vec4 front;
    Vec4 position;
    char pad040[0x60];
    Vec4 motion;
    char pad0B0[0x50];
    short state;
    short nextState;
    char pad104[0x2];
    short previousState;
    short attack;
    short attackStep;
    char pad10C[0x4];
    float jumpSpeed;
    float jumpSpeedB;
    float jumpSpeedC;
    float jumpSpeedD;
    float gravity;
    float fallSpeed;
    float frames;
    float frameLimit;
    float control;
    char pad134[0x4];
    float turnRate;
    float hangFrames;
    float landFrames;
    float slide;
    Vec4 direction;
    char pad158[0x4];
    float swingSpeed;
    int field160;
    char pad164[0x4];
    int airborne;
    float elapsed;
    float duration;
    char pad174[0x40];
    Vec4 velocity;
    Basis basis;
    char pad1F4[0xC];
    Basis target;
    char pad230[0xC];
    Vec4 push;
    char pad24C[0x90];
    float field2DC;
    float field2E0;
    float field2E4;
    char pad2E8[0x4C];
    Object *partner;
    char pad338[0x34];
    int animation;
    char pad370[0x22];
    unsigned char field392;
    char pad393[0x1E5];
    float cooldown;
    char pad57C[0x20];
    Object *model;
    Object *pack;
    Object *gadget;
    Object *shield;
    Object *ornament;
    char pad5B0[0x28];
    void *field5D8;
    void *field5DC;
    char pad5E0[0x4];
    void *field5E4;
    char pad5E8[0x378];
    unsigned long flags;
    char pad968[0xC];
    Vec4 aim;
    char pad984[0x1C];
    int gadgetMode;
    char pad9A4[0x29];
    unsigned char gadgetReady;
    unsigned char gadgetBusy;
    char pad9CF[0xBD];
    float idleLimit;
    float idleWait;
    char padA94[0x44];
    float spin;
    char padADC[0x40];
    Vec4 anchor;
    char padB2C[0x8];
    void *loop;
    char padB38[0x25C];
    float fieldD94;
    char padD98[0x1C];
    int savedMode;
    char padDB8[0x1C];
    Handler *handler;
} Hero;

typedef struct {
    char pad00[10];
    unsigned char target;
    char pad0B[3];
    unsigned char timer;
} Zoom;

typedef struct {
    unsigned char on;
} Flag;

extern "C" {
extern Sound *D_001A35B4[];
extern Sound *D_001A35B8[];
extern Sound *D_001A35BC[];
extern Sound *D_001A35C0[];
extern Sound *D_001A35D0[];
extern Sound *D_001A38C4[];
extern float D_001A35A0[];
extern float D_001A36E4[];
extern float D_001A36E8[];
extern float D_001A36EC[];
extern float D_001A36F0[];
extern float D_001A36F4[];
extern float D_001A36F8[];
extern Matrix D_001CE200;
extern char D_001CE240[];
extern Vec4 D_001CE2B8;
extern const int D_001D1A20;
extern Zoom D_001DFFB0;
extern char D_001E4410[];
extern Matrix D_001EB7F0;
extern Matrix D_001EB830;
extern int D_PAL_L18_001ECBF0;
extern unsigned char g_bRenderPlayerShadow;

extern int rand(void);
extern float sqrtf(float x);
extern void func_000CF0(int slot, int (*update)(int, int, int, int), Matrix *matrix);
extern Matrix *func_000E40(void);
extern int func_PAL_L18_000FD8(int, int, int, int);
extern void func_002DD8(float rate, Vec3 *position, int snap);
extern void func_013010(Basis *out, Basis *in, int normalize);
extern void func_020BC0(Hero *hero, int slot);
extern int func_033690(void *game);
extern void func_034F90(Hero *hero);
extern void func_0365E0(int value);
extern void func_036608(Hero *hero);
extern void func_0366D0(Hero *hero, int value);
extern void func_0367A0(int value);
extern void func_0367C8(Hero *hero, int value);
extern void func_036858(Hero *hero, int value);
extern void func_036990(Hero *hero);
extern void func_036A08(Hero *hero);
extern void func_036A40(Hero *hero);
extern void func_036DD0(Hero *hero, float a, float b, float c);
extern void func_039868(Hero *hero);
extern int func_044278(Hero *hero, float *ground, float *water, int *kind, Vec4 *normal, float reach, float scale);
extern int func_047C30(Hero *hero, unsigned int index, float blend, int first, int second, float rate);
extern int func_047C60(Hero *hero, float blend, unsigned int index);
extern void func_0490F0(Hero *hero);
extern void func_04A048(Hero *hero);
extern void func_04AA18(Hero *hero, float depth);
extern void func_04B8C8(Hero *hero);
extern void func_04F2C0(Hero *hero);
extern int func_054828(Hero *hero);
extern void func_056478(Hero *hero);
extern void func_056FE8(Hero *hero, int kind);
extern void func_05A2C8(Hero *hero, void *source);
extern void func_06F298(Object *object, float time, unsigned int index);
extern void func_06F370(Object *object, unsigned int index, float blend, int first, int second, float rate);
extern void func_072BC8(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, int prio, int b0,
                        float volume, float pitch, float near, float far);
extern void func_072D30(void *sound);
extern void func_10CF58(Object *object);
extern void func_111130(Hero *hero);
extern void func_124940(Object *object);
extern void func_124A20(Object *object);
extern void func_124A28(Object *object);
extern int func_154D08(Object *object);
}

#define FLAG_JUMP 0x200000000000
#define FLAG_AIM 0x800000000000000
#define FLAG_MOVED 0x10000000000000

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomUnit(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Negate(Vec4 *out, const Vec4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static inline void Advance(Vec3 *out, const Vec4 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float scale = 1.0f / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline bool GetDirection(Vec4 *out, const Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f)
        return false;
    float length = Sqrt(square);
    float scale = 1.0f / length;

    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return true;
}

static inline void PlaySound(Object *object, Sound *sound, int follow)
{
    if (sound != 0)
        func_072BC8(object, sound, 0, 0, 0, 0, 0, follow, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline void Stow(Object *object)
{
    if (object != 0)
        func_124A28(object);
}

static inline void Deploy(Object *object)
{
    if (object != 0)
        func_124A20(object);
}

static inline void Lift(Object *object)
{
    if (object != 0)
        object->height += 10000.0f;
}

static inline void Freeze(Hero *hero)
{
    if (hero->model != 0)
        hero->model->flags |= 8;
}

static inline unsigned char IsReplay(void)
{
    return func_033690(D_001E4410);
}

static inline Flag IsAiming(const Hero *hero)
{
    Flag aiming;

    aiming.on = 0;
    if (hero->gadget != 0 && hero->gadgetReady)
        aiming.on = hero->gadgetMode == 1;
    return aiming;
}

static inline void CopyMatrix(float *out, const float *in)
{
    out[8] = in[8];
    out[9] = in[9];
    out[10] = in[10];
    out[11] = in[11];
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
    out[4] = in[4];
    out[5] = in[5];
    out[6] = in[6];
    out[7] = in[7];
    out[12] = in[12];
    out[13] = in[13];
    out[14] = in[14];
    out[15] = in[15];
}

static inline Matrix *GetCamera(void)
{
    return func_000E40() ? func_000E40() : &D_001CE200;
}

static inline void HoldCamera(void)
{
    func_000CF0(0, func_PAL_L18_000FD8, &D_001EB830);
    CopyMatrix(D_001EB830.f, GetCamera()->f);
    D_001EB7F0 = D_001EB830;
    D_PAL_L18_001ECBF0 = 0;
}

extern "C" void func_039A38(Hero *hero)
{
    if (hero->nextState != -1 && hero->nextState != hero->state)
        func_039868(hero);
    switch (hero->nextState) {
    case 0:
        hero->idleLimit = 12.000239372253418f;
        hero->idleWait = RandomRange(5.0000997f, 12.000239372253418f);
        hero->velocity.y = 0.0f;
        break;
    case 2:
        hero->velocity.y = 0.0f;
        break;
    case 23:
        func_047C30(hero, 0x1A, 0.05f, 0, 1, 0.0f);
        hero->velocity.y = 0.0f;
        break;
    case 62:
        func_047C30(hero, 0x4C, 0.05f, 0, 1, 0.0f);
        hero->velocity.y = 0.0f;
        break;
    case 56:
        func_047C30(hero, 0x48, 0.05f, 0, 1, 0.0f);
        hero->velocity.y = 0.0f;
        break;
    case 30:
        if (func_047C30(hero, 0x27, 0.2f, 0, 1, 0.0f))
            hero->model->animation->speed = 2.0f;
        hero->velocity.y = 0.0f;
        break;
    case 69:
        func_047C30(hero, 0x5A, 0.05f, 0, 1, 0.0f);
        hero->velocity.y = 0.0f;
        break;
    case 72:
        if ((hero->flags >> 52) & 1) {
            Vec3 along;

            along.x = hero->motion.x;
            along.y = 0.0f;
            along.z = hero->motion.z;
            if (GetDirection(&hero->target.up, &along))
                func_036DD0(hero, 0.5f, 0.3f, 10000.0f);
            hero->field392 = 0;
        }
        func_047C30(hero, 0x5C, 0.05f, 0, 1, 0.0f);
        hero->velocity.y = 0.0f;
        break;
    case 52:
        Negate(&hero->basis.right, &hero->motion);
        hero->basis.right.y = 0.0f;
        Normalize(&hero->basis.right);
        Copy(&hero->basis.up, &hero->basis.right);
        Copy(&hero->basis.front, &D_001CE2B8);
        hero->velocity.y = 0.0f;
        break;
    case 53:
        PlaySound(hero->model, D_001A35BC[0], 1);
        hero->hangFrames = 0.0f;
        hero->frames = 0.0f;
        hero->airborne = 1;
        hero->gravity = -0.06912f;
        hero->velocity.y = (0.3271111249923706f * STEP);
        hero->frameLimit = 6.2500005f;
        func_047C30(hero, 0x41, 0.1f, 0, 1, 0.0f);
        func_013010(&hero->basis, &hero->target, 0);
        break;
    case 3:
        hero->flags |= FLAG_JUMP;
        PlaySound(hero->model, D_001A35B8[0], 1);
        hero->gravity = -0.06912f;
        hero->hangFrames = 1.7361459f;
        hero->airborne = 1;
        hero->velocity.y = hero->jumpSpeed;
        hero->frames = 6.2500005f;
        hero->frameLimit = 6.2500005f;
        hero->control = (1.0f / STEP);
        func_047C30(hero, 4, 0.2f, 0, 1, 0.0f);
        func_013010(&hero->basis, &hero->target, 0);
        break;
    case 54:
        hero->landFrames = 0.0f;
        func_047C30(hero, 5, 0.2f, 0, 1, 0.0f);
        hero->direction.y = 0.0f;
        Normalize(&hero->direction);
        break;
    case 64:
        func_047C30(hero, 5, 0.2f, 0, 1, 0.0f);
        break;
    case 4:
        hero->landFrames = 3.4722917f;
    case 29:
        hero->nextState = 4;
        func_047C30(hero, 5, 0.2f, 0, 1, 0.0f);
        break;
    case 5:
        hero->velocity.y = 0.0f;
        hero->airborne = 0;
        PlaySound(hero->model, D_001A35C0[0], 1);
        func_047C30(hero, 6, 0.1f, 0, 1, 0.0f);
        if (hero->pack != 0)
            func_06F370(hero->pack, 0, 0.2f, 0, 1, 0.0f);
        Stow(hero->ornament);
        break;
    case 6:
        hero->flags &= ~FLAG_JUMP;
        PlaySound(hero->model, D_001A35BC[0], 1);
        hero->frames = 0.0f;
        hero->landFrames = (5.000100135803223f / STEP);
        hero->airborne = 1;
        hero->velocity.y = hero->jumpSpeedB;
        func_047C30(hero, 7, 0.1f, 0, 1, 0.0f);
        hero->turnRate = 0.04608f;
        break;
    case 58:
        func_0366D0(hero, 0);
        hero->flags |= FLAG_JUMP;
        PlaySound(hero->model, D_001A35BC[0], 1);
        hero->frames = 0.0f;
        hero->gravity = -0.06912f;
        hero->airborne = 1;
        hero->velocity.y = (0.32f * STEP);
        hero->landFrames = (5.000100135803223f / STEP);
        func_047C30(hero, 0x38, 0.1f, 0, 1, 0.0f);
        hero->turnRate = 0.04608f;
        break;
    case 16:
        hero->gravity = -0.06912f;
        hero->airborne = 1;
        func_0366D0(hero, 1);
        hero->frameLimit = 0.0f;
        hero->velocity.y = (1.5f - hero->gravity * 0.5f * (0.23333333432674408f * 25.0f) * (0.23333333432674408f * 25.0f)) / (0.23333333432674408f * 25.0f);
        func_047C30(hero, 0xA, 0.2f, 0, 1, 0.0f);
        Stow(hero->ornament);
        break;
    case 18:
        hero->frames = 0.0f;
        if (hero->gadget != 0) {
            func_10CF58(hero->gadget);
            func_06F298(hero->gadget, 0.0f, 3);
        }
        break;
    case 19:
        hero->velocity.y = 0.0f;
        hero->slide = 0.23333797f;
        hero->airborne = 0;
        break;
    case 15:
        hero->field160 = 0;
        if (D_001D1A20 == 8 && D_001DFFB0.timer - 1U < 63)
            D_001DFFB0.target = 0;
        hero->flags &= ~FLAG_JUMP;
        func_047C30(hero, 0xB, 0.1f, 0, 1, 0.0f);
        if (hero->pack != 0)
            func_06F370(hero->pack, 1, 0.2f, 0, 1, 0.0f);
        Deploy(hero->ornament);
        break;
    case 7:
        hero->flags &= ~FLAG_JUMP;
        hero->airborne = 1;
        hero->velocity.y = hero->jumpSpeedC;
        hero->push.x = hero->push.y = hero->push.z = 0.0f;
        func_047C30(hero, 8, 0.125f, 0, 1, 0.3f);
        hero->gravity = -0.17522497f;
        hero->velocity.y = (1.1914894580841064f * STEP * STEP);
        Deploy(hero->ornament);
        break;
    case 14:
        hero->flags &= ~FLAG_JUMP;
        hero->airborne = 1;
        hero->velocity.y = hero->jumpSpeedD;
        func_047C30(hero, 9, 0.125f, 0, 1, 0.23333333432674408f);
        hero->velocity.y = -(hero->fallSpeed * (10.0f / STEP));
        D_001A35A0[0] = (0.44999995827674866f * 30.0f / 25.0f);
        Deploy(hero->ornament);
        break;
    case 8:
        hero->flags &= ~FLAG_JUMP;
        hero->airborne = 1;
        hero->velocity.y = hero->jumpSpeedD;
        hero->frames = 0.0f;
        break;
    case 36:
        if (func_047C30(hero, 0x37, 0.1f, 0, 1, 0.4f))
            hero->model->animation->speed = 2.3f;
        hero->velocity.y = 0.0f;
        break;
    case 9:
        hero->flags &= ~FLAG_AIM;
        if (IsAiming(hero).on)
            func_10CF58(hero->gadget);
        if (func_047C30(hero, 0xC, 0.1f, 0, 1, 0.4f))
            hero->model->animation->speed = 1.6f;
        hero->velocity.y = 0.0f;
        break;
    case 10:
        hero->flags &= ~FLAG_AIM;
        func_10CF58(hero->gadget);
        if (func_047C30(hero, 0xD, 0.15f, 0, 1, 0.0f))
            hero->model->animation->speed = 1.6f;
        hero->velocity.y = 0.0f;
        hero->gadgetBusy = 0;
        break;
    case 11:
        hero->flags &= ~FLAG_AIM;
        func_10CF58(hero->gadget);
        if (func_047C30(hero, 0xE, 0.15f, 0, 1, 0.0f))
            hero->model->animation->speed = 1.6f;
        hero->velocity.y = 0.0f;
        hero->gadgetBusy = 0;
        break;
    case 20:
        if (hero->cooldown < 2.0f)
            return;
        hero->cooldown = 0.0f;
        if (func_047C30(hero, 0x12, 0.15f, 0, 1, 0.0f))
            hero->model->animation->speed = 2.2f;
        hero->velocity.y = 0.0f;
        break;
    case 21:
        if (hero->cooldown < 2.0f)
            return;
        hero->flags &= ~FLAG_JUMP;
        hero->cooldown = 0.0f;
        hero->airborne = 1;
        hero->velocity.y = (0.3f * STEP);
        func_047C30(hero, 0x13, 0.15f, 0, 1, 0.0f);
        break;
    case 22:
        if (hero->gadget != 0)
            func_06F370(hero->gadget, 4, 0.3f, 0, 1, 0.0f);
        func_0490F0(hero);
        hero->velocity.y = 0.0f;
        break;
    case 25:
        func_04A048(hero);
        break;
    case 55:
        hero->velocity.y = 0.0f;
        func_04F2C0(hero);
        break;
    case 28:
        func_04AA18(hero, -0.3f);
        hero->nextState = 27;
        break;
    case 27:
        func_04AA18(hero, -0.05f);
        g_bRenderPlayerShadow = 0;
        hero->model->drawFlags &= 0xFFF0FFFF;
        break;
    case 41:
        Freeze(hero);
        hero->handler = 0;
        Copy(&hero->anchor, &hero->position);
        if (hero->model != 0) {
            Vec3 point;

            func_036608(hero);
            Advance(&point, &hero->position, &hero->model->up, 1.0f);
            func_002DD8(0.0f, &point, 0);
            if (hero->model != 0)
                hero->model->flags |= 0x20;
        }
        Lift(hero->gadget);
        Lift(hero->shield);
        Lift(hero->pack);
        Lift(hero->ornament);
        if (hero->field5D8 != 0)
            func_036990(hero);
        if (hero->field5DC != 0)
            func_036A08(hero);
        if (hero->field5E4 != 0)
            func_036A40(hero);
        func_0367C8(hero, 0);
        hero->spin = 62.501247f;
        func_047C60(hero, 0.0f, 0);
        func_034F90(hero);
        break;
    case 31:
        hero->velocity.y = 0.0f;
        func_04B8C8(hero);
        break;
    case 34:
        func_056478(hero);
        break;
    case 33:
        func_054828(hero);
        break;
    case 37:
        hero->velocity.y = 0.0f;
        func_056FE8(hero, func_154D08(hero->gadget));
        break;
    case 35:
        hero->velocity.y = 0.0f;
        func_05A2C8(hero, D_001CE240);
        break;
    case 38:
        Stow(hero->ornament);
        func_047C30(hero, 0x3C, 0.125f, 0, 1, 0.0f);
        break;
    case 39:
        hero->velocity.y = 0.0f;
        func_047C30(hero, 0x12, 0.125f, 0, 1, 0.0f);
        break;
    case 42:
        hero->velocity.y = 0.0f;
        func_047C30(hero, 0x3E, 0.125f, 0, 1, 0.0f);
        Copy(&hero->anchor, &hero->position);
        Freeze(hero);
        break;
    case 44:
    case 45:
        HoldCamera();
        func_0365E0(1);
        hero->model->time = 0.0f;
        func_047C30(hero, 5, 0.125f, 0, 1, 0.0f);
        Copy(&hero->anchor, &hero->position);
        PlaySound(hero->model, IsReplay() ? D_001A38C4[0] : D_001A35B4[0], 0);
        Stow(hero->ornament);
        Freeze(hero);
        break;
    case 43:
        func_047C30(hero, 0x3D, 0.125f, 0, 1, 0.0f);
        Copy(&hero->anchor, &hero->position);
        Freeze(hero);
        break;
    case 46:
        HoldCamera();
        func_0365E0(1);
        hero->model->time = 0.0f;
        func_047C30(hero, 0x3F, 0.125f, 0, 1, 0.0f);
        Copy(&hero->anchor, &hero->position);
        Freeze(hero);
        PlaySound(hero->model, D_001A35D0[0], 1);
        break;
    case 48:
        hero->velocity.y = 0.0f;
        func_111130(hero);
        Copy(&hero->anchor, &hero->position);
        Freeze(hero);
        if (hero->loop != 0) {
            func_072D30(hero->loop);
            hero->loop = 0;
        }
        break;
    case 49:
        HoldCamera();
        func_0365E0(1);
        hero->model->flags &= 0xFFDFFFFF;
        func_047C30(hero, 0, 0.125f, 0, 1, 0.0f);
        Copy(&hero->anchor, &hero->position);
        Freeze(hero);
        break;
    case 57:
        hero->handler->enter(hero);
        break;
    case 59:
        hero->airborne = 2;
        func_047C30(hero, 0x4D, 0.5f, 0, 1, 0.0f);
        hero->turnRate = 0.5f;
        func_0367A0(0);
        hero->field2DC = 0.0f;
        hero->field2E4 = 0.0f;
        hero->attack = 0;
        hero->attackStep = 0;
        Set(&hero->velocity, 0.0f, 0.0f, 0.0f);
        break;
    case 60:
        func_047C30(hero, 5, 0.5f, 0, 1, 0.0f);
        break;
    case 61:
        func_047C30(hero, 0x4E, 0.2f, 0, 1, 0.0f);
        break;
    case 65:
    case 74:
        hero->velocity.y = 0.0f;
        if (hero->handler != 0)
            hero->handler->enter(hero);
        break;
    case 66:
        func_047C30(hero, 0x3D, 0.15f, 0, 1, 0.0f);
        break;
    case 68:
        hero->velocity.y = 0.0f;
        func_047C30(hero, 0x52, 0.15f, 0, 1, 0.0f);
        Copy(&hero->aim, &hero->front);
        break;
    case 70: {
        Object *partner = hero->partner;

        hero->swingSpeed = 0.0f;
        hero->velocity.y = 0.0f;
        hero->airborne = 0;
        func_124940(partner);
        if (partner->type->parts[partner->part].hash == 0x71E93128)
            hero->animation = 0x55;
        else
            hero->animation = 0x56;
        PlaySound(hero->model, D_001A35C0[0], 1);
        func_047C60(hero, 0.0f, hero->animation);
        if (hero->pack != 0)
            func_06F370(hero->pack, 0, 0.2f, 0, 1, 0.0f);
    }
    case 67:
        Stow(hero->ornament);
        break;
    case 71:
        hero->flags |= FLAG_JUMP;
        PlaySound(hero->model, D_001A35B8[0], 1);
        hero->hangFrames = 1.7361459f;
        hero->airborne = 1;
        hero->velocity.y = hero->swingSpeed;
        hero->frames = 6.2500005f;
        hero->frameLimit = 6.2500005f;
        func_047C30(hero, 4, 0.2f, 0, 1, 0.0f);
        func_013010(&hero->basis, &hero->target, 0);
        break;
    case 50: {
        float ground;
        float water;
        int kind;
        int missing;

        func_047C30(hero, 0x52, 0.125f, 0, 1, 0.0f);
        Copy(&hero->anchor, &hero->position);
        hero->spin = 0.0f;
        hero->field2DC = hero->position.y;
        ground = 0.0f;
        water = 0.0f;
        missing = func_044278(hero, &ground, &water, &kind, &hero->direction, 10.0f, 0.75f) ^ 1;
        if (missing)
            hero->field2E0 = ground;
        else
            hero->field2E0 = hero->position.y;
    }
    break;
    case 73: {
        float half;
        float pull;

        hero->flags &= ~FLAG_JUMP;
        hero->airborne = 1;
        hero->velocity.y = hero->jumpSpeedC;
        hero->push.x = hero->push.y = hero->push.z = 0.0f;
        func_047C30(hero, 8, D_001A36F8[0], 0, 1, D_001A36F4[0]);
        half = D_001A36F0[0] * 25.0f * 0.01666666753590107f * 2.0f * 0.5f;
        hero->duration = D_001A36E4[0];
        pull = -(D_001A36E8[0] / (half * half) * 60.0f * 0.04f * 0.5f * 2.0f);
        hero->velocity.y = -(pull * half);
        hero->gravity = pull * D_001A36EC[0];
        hero->elapsed = 0.0f;
        Deploy(hero->ornament);
    }
    break;
    case 75:
        Stow(hero->ornament);
        hero->airborne = 0;
        hero->velocity.y = 0.0f;
        hero->savedMode = hero->gadgetMode;
        func_020BC0(hero, 0x14);
        func_047C30(hero, 0x5E, 0.1f, 0, 1, 0.0f);
        hero->fieldD94 = 0.0f;
        func_036858(hero, 1);
        break;
    case 76:
        func_036858(hero, 0);
        hero->fieldD94 = 0.0f;
        break;
    case 77:
        Stow(hero->ornament);
        func_047C60(hero, 0.0f, 0);
        hero->airborne = 0;
        hero->velocity.y = 0.0f;
        func_036858(hero, 0);
        hero->fieldD94 = 0.0f;
        break;
    case 78:
        func_047C60(hero, 0.0f, 0x5F);
        hero->fieldD94 = 0.0f;
        func_020BC0(hero, 0x14);
        func_036858(hero, 1);
        break;
    case 63:
        hero->flags &= ~FLAG_JUMP;
        hero->frames = 6.2500005f;
        hero->frameLimit = 6.2500005f;
        hero->gravity = -(0.02666667103767395f * STEP * STEP);
        PlaySound(hero->model, D_001A35B8[0], 1);
        hero->airborne = 1;
        func_047C30(hero, 4, 0.2f, 0, 1, 0.0f);
        func_013010(&hero->basis, &hero->target, 0);
        hero->partner = 0;
        break;
    case -1:
        return;
    }
    hero->state = hero->nextState;
    hero->previousState = hero->state;
    hero->nextState = -1;
}
