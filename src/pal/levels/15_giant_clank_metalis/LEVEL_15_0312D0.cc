/* RAC5 role
 * Symbol: func_0312D0
 * Name: EnterPlayerState
 * Kind: descriptive
 * Subsystem: Player / States
 * Confidence: high
 * Behavior: Finishes a pending state change of the player. When the next
 *   state differs from the current one, the code that leaves the old state
 *   runs first; nothing more happens while the current state is one of the ten
 *   scripted states 41 to 50. A switch over the next state then starts what
 *   the new state needs: an animation with its blend time, a sound, the
 *   vertical speed, gravity and limits of a jump or fall, flags of the
 *   attachments, a fixed camera, or a separate start routine of the state.
 *   Last, the next state becomes the current and the last state and the
 *   request is cleared.
 * Evidence: func_031110 is accepted code that leaves the old state.
 *   func_03EDA8 and func_03EDD8 store an animation index and start it on the
 *   model, func_065480 starts a sound at an object, func_002CC8 sets a camera
 *   target and func_000BE0 installs a camera routine. LEVEL_01:0x03EB20 calls
 *   this function once per frame. The names of the single states are not
 *   known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x031370
 */

/* LEVEL_15.REL:0x031370 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    Vec4 row[4];
};

struct Sound {
    char pad_00[0x14];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};

struct SoundRef {
    Sound *sound;
};

struct FloatRef {
    float value;
};

struct Pose {
    char pad_00[8];
    float speed;
};

struct Component {
    char pad_00[0x20];
    unsigned int name;
    char pad_24[0x10];
};

struct ComponentTable {
    char pad_00[4];
    Component *components;
};

struct Object {
    char pad_00[0x10];
    Vec3 offset;
    char pad_1C[0x18];
    float height;
    char pad_38[8];
    ComponentTable *table;
    unsigned char index;
    char pad_45[3];
    Pose *pose;
    char pad_4C[0x18];
    unsigned int flags;
    char pad_68[8];
    float field_70;
};

struct Player;

struct Handler {
    char pad_00[4];
    void (*start)(Player *player);
};

struct Player {
    char pad_000[0x20];
    Vec3 front;
    char pad_02C[4];
    Vec3 position;
    char pad_03C[0x64];
    Vec3 field_0A0;
    char pad_0AC[0x54];
    short state;
    short next_state;
    char pad_104[2];
    short last_state;
    short field_108;
    short field_10A;
    char pad_10C[4];
    float field_110;
    float field_114;
    float field_118;
    float field_11C;
    float gravity;
    float field_124;
    float field_128;
    float field_12C;
    float field_130;
    char pad_134[4];
    float field_138;
    float field_13C;
    float field_140;
    float field_144;
    Vec3 field_148;
    char pad_154[8];
    float field_15C;
    float field_160;
    char pad_164[4];
    int field_168;
    float field_16C;
    float field_170;
    char pad_174[0x40];
    Vec3 velocity;
    char pad_1C0[4];
    Vec4 field_1C4[3];
    char pad_1F4[0x0C];
    Vec4 field_200;
    Vec3 field_210;
    char pad_21C[0x20];
    float field_23C;
    float field_240;
    float field_244;
    char pad_248[0x94];
    float field_2DC;
    float field_2E0;
    float field_2E4;
    char pad_2E8[0x4C];
    Object *ground;
    char pad_338[0x34];
    unsigned int animation;
    char pad_370[0x22];
    unsigned char field_392;
    char pad_393[0x209];
    Object *model;
    Object *field_5A0;
    Object *field_5A4;
    Object *field_5A8;
    Object *field_5AC;
    char pad_5B0[0x28];
    Object *field_5D8;
    Object *field_5DC;
    char pad_5E0[4];
    Object *field_5E4;
    char pad_5E8[0x378];
    unsigned long flags;
    char pad_968[0x0C];
    Vec3 field_974;
    char pad_980[0x20];
    int mode;
    char pad_9A4[0x29];
    unsigned char field_9CD;
    unsigned char field_9CE;
    char pad_9CF[0xBD];
    float field_A8C;
    float field_A90;
    char pad_A94[0x44];
    float field_AD8;
    char pad_ADC[0x40];
    Vec3 field_B1C;
    char pad_B28[0x26C];
    float field_D94;
    char pad_D98[0x1C];
    int field_DB4;
    char pad_DB8[0x1C];
    Handler *handler;
};

struct Settings {
    char pad_00[0x0A];
    unsigned char field_0A;
    char pad_0B[3];
    unsigned char field_0E;
};

extern "C" {
extern char D_00000E58[];
extern FloatRef D_0014926C;
extern SoundRef D_0014927C;
extern SoundRef D_00149280;
extern SoundRef D_00149284;
extern SoundRef D_00149288;
extern SoundRef D_00149298;
extern FloatRef D_001493AC;
extern FloatRef D_001493B0;
extern FloatRef D_001493B4;
extern FloatRef D_001493B8;
extern FloatRef D_001493BC;
extern FloatRef D_001493C0;
extern SoundRef D_00149674;
extern Matrix D_0016C540;
extern char D_0016C580[];
extern const Vec3 D_0016C5F8;
extern const int D_0016EF70;
extern Settings D_001790B0;
extern char D_0017D2C0[];
extern Matrix D_00180CB0;
extern Matrix D_00180CF0;
extern int D_00180D30;
extern unsigned char g_bRenderPlayerShadow;

extern int rand(void);
extern float sqrtf(float x);
extern void func_000BE0(int slot, char *update, Matrix *context);
extern Matrix *func_000CC0(void);
extern void func_002CC8(float rate, Vec3 *position, int snap);
extern void func_012AE8(Vec4 *out, const Vec4 *in, int with_position);
extern void func_01E050(Player *player, int mode);
extern int func_02E170(char *object);
extern void func_02F6B0(int value);
extern void func_02F6D8(Player *player);
extern void func_02F778(Player *player, int value);
extern void func_02F848(int value);
extern void func_02F870(Player *player, unsigned int enabled);
extern void func_02F918(Player *player, int enabled);
extern void func_02FA48(Player *player);
extern void func_02FAC0(Player *player);
extern void func_02FAF0(Player *player);
extern void func_02FCA0(Player *player, float a, float b, float c);
extern void func_031110(Player *player);
extern int func_03BC10(Player *player, float *height, float *water, int *status, Vec3 *normal, float reach, float scale);
extern int func_03EDA8(Player *player, unsigned int index, float blend, int first, int second, float time);
extern int func_03EDD8(Player *player, float time, unsigned int index);
extern void func_03F968(Player *player);
extern void func_040F28(Player *player);
extern void func_042068(Player *player);
extern void func_042A98(Player *player);
extern void func_044758(Player *player, float value);
extern void func_045608(Player *player);
extern void func_048F90(Player *player);
extern void func_04E850(Player *player, int play_sound);
extern int func_0544A0(Player *player);
extern void func_056220(Player *player);
extern void func_056C38(Player *player, int target);
extern void func_059EF0(Player *player, char *source);
extern void func_061910(Object *object, float time, unsigned int index);
extern void func_0619E8(Object *object, unsigned int index, float blend, int first, int second, float time);
extern void func_065480(Object *object, Sound *sound, void *handle, int loop, int c4, int b1, unsigned char priority, int b0, float f0, float f1, float f2, float f3);
extern void func_0F0630(Object *object);
extern void func_0F4CF0(Object *object);
extern void func_0F4DB0(Object *object);
extern void func_0F4DB8(Object *object);
extern int func_0F4DE8(Object *object);
void func_0312D0(Player *player);
}

#define FLAG_45 0x200000000000UL
#define FLAG_59 0x800000000000000UL

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = b->x;
    out->x = a->x + x;
    float y = b->y;
    out->y = a->y + y;
    float z = b->z;
    out->z = a->z + z;
}

static inline void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 2.3841858e-7f)) {
        float scale = 1.0f / sqrtf(length);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline bool NormalizeTo(Vec3 *out, const Vec3 *in)
{
    float length = in->x * in->x + in->y * in->y + in->z * in->z;

    if (length < 2.3841858e-7f)
        return false;

    float scale = 1.0f / sqrtf(length);

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return true;
}

static inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.65661287e-10f);
}

static inline void PlaySound(Object *object, Sound *sound, int positional)
{
    if (sound)
        func_065480(object, sound, 0, 0, 0, 0, 0, positional, sound->field_14, sound->field_18, sound->field_1C, sound->field_20);
}

static inline int Animate(Player *player, unsigned int index, float blend, float time)
{
    return func_03EDA8(player, index, blend, 0, 1, time);
}

static inline void ResetModelTimer(Player *player, unsigned int index)
{
    Object *model = player->model;

    model->field_70 = 0.0f;
    Animate(player, index, 0.125f, model->field_70);
}

static inline void SetFlag(Object *object, unsigned int flag)
{
    if (object)
        object->flags |= flag;
}

static inline void HideWeapon(Player *player)
{
    if (player->field_5AC)
        func_0F4DB8(player->field_5AC);
}

static inline void ShowWeapon(Player *player)
{
    if (player->field_5AC)
        func_0F4DB0(player->field_5AC);
}

static inline bool HasActiveGadget(const Player *player)
{
    return player->field_5A4 && player->field_9CD && player->mode == 1;
}

static inline void StartFixedCamera()
{
    func_000BE0(0, D_00000E58, &D_00180CF0);
    CopyMatrix(&D_00180CF0, func_000CC0() ? func_000CC0() : &D_0016C540);
    D_00180CB0 = D_00180CF0;
    D_00180D30 = 0;
    func_02F6B0(1);
}

void func_0312D0(Player *player)
{
    if (player->next_state != -1 && player->next_state != player->state)
        func_031110(player);
    if ((unsigned int)((unsigned short)player->state - 41) < 10)
        return;

    switch (player->next_state) {
    case -1:
        return;

    case 0:
        player->field_A8C = 24.0004787f;
        player->field_A90 = RandomRange(10.000199f, 24.0004787f);
        player->velocity.y = 0.0f;
        break;

    case 23: {
        float start = 0.0f;

        Animate(player, 26, 0.05f, start);
        player->velocity.y = start;
        break;
    }

    case 62: {
        float start = 0.0f;

        Animate(player, 76, 0.05f, start);
        player->velocity.y = start;
        break;
    }

    case 56: {
        float start = 0.0f;

        Animate(player, 72, 0.05f, start);
        player->velocity.y = start;
        break;
    }

    case 30: {
        float start = 0.0f;

        if (Animate(player, 39, 0.2f, start))
            player->model->pose->speed = 2.0f;
        player->velocity.y = start;
        break;
    }

    case 69: {
        float start = 0.0f;

        Animate(player, 90, 0.05f, start);
        player->velocity.y = start;
        break;
    }

    case 72: {
        if ((player->flags >> 52) & 1) {
            Vec3 direction;

            direction.x = player->field_0A0.x;
            direction.y = 0.0f;
            direction.z = player->field_0A0.z;
            if (NormalizeTo(&player->field_210, &direction))
                func_02FCA0(player, 0.5f, 0.3f, 10000.0f);
            player->field_392 = 0;
        }

        float start = 0.0f;

        Animate(player, 92, 0.05f, start);
        player->velocity.y = start;
        break;
    }

    case 52:
        Negate((Vec3 *)&player->field_1C4[0], &player->field_0A0);
        player->field_1C4[0].y = 0.0f;
        Normalize((Vec3 *)&player->field_1C4[0]);
        Copy((Vec3 *)&player->field_1C4[1], (const Vec3 *)&player->field_1C4[0]);
        Copy((Vec3 *)&player->field_1C4[2], &D_0016C5F8);
        player->velocity.y = 0.0f;
        break;

    case 2:
        player->velocity.y = 0.0f;
        break;

    case 53:
        PlaySound(player->model, D_00149284.sound, 1);
        player->field_168 = 1;
        player->gravity = -0.01728f;
        player->velocity.y = (0.163555562f * STEP);
        player->field_13C = 0.0f;
        player->field_128 = 0.0f;
        player->field_12C = 12.500001f;
        Animate(player, 65, 0.1f, player->field_13C);
        func_012AE8(player->field_1C4, &player->field_200, 0);
        break;

    case 3:
        player->flags |= FLAG_45;
        PlaySound(player->model, D_00149280.sound, 1);
        player->gravity = -0.01728f;
        player->field_13C = 3.4722917f;
        player->field_168 = 1;
        player->velocity.y = player->field_110;
        player->field_128 = 12.500001f;
        player->field_12C = 12.500001f;
        player->field_130 = (2.0f / STEP);
        Animate(player, 4, 0.2f, 0.0f);
        func_012AE8(player->field_1C4, &player->field_200, 0);
        break;

    case 54:
        player->field_140 = 0.0f;
        Animate(player, 5, 0.2f, player->field_140);
        player->field_148.y = 0.0f;
        Normalize(&player->field_148);
        break;

    case 64:
        Animate(player, 5, 0.2f, 0.0f);
        break;

    case 4:
        player->field_140 = 6.9445834f;
    case 29:
        player->next_state = 4;
        Animate(player, 5, 0.2f, 0.0f);
        break;

    case 5: {
        player->velocity.y = 0.0f;
        player->field_168 = 0;
        PlaySound(player->model, D_00149288.sound, 1);

        float start = 0.0f;

        Animate(player, 6, 0.1f, start);
        if (player->field_5A0)
            func_0619E8(player->field_5A0, 0, 0.2f, 0, 1, start);
        HideWeapon(player);
        break;
    }

    case 6:
        player->flags &= ~FLAG_45;
        PlaySound(player->model, D_00149284.sound, 1);
        player->field_168 = 1;
        player->velocity.y = player->field_114;
        player->field_128 = 0.0f;
        player->field_140 = (10.0002003f / STEP);
        Animate(player, 7, 0.1f, player->field_128);
        player->field_138 = 0.01152f;
        break;

    case 58:
        func_02F778(player, 0);
        player->flags |= FLAG_45;
        PlaySound(player->model, D_00149284.sound, 1);
        player->gravity = -0.01728f;
        player->field_168 = 1;
        player->velocity.y = (0.16f * STEP);
        player->field_128 = 0.0f;
        player->field_140 = (10.0002003f / STEP);
        Animate(player, 56, 0.1f, player->field_128);
        player->field_138 = 0.01152f;
        break;

    case 16:
        player->field_168 = 1;
        player->gravity = -0.01728f;
        func_02F778(player, 1);
        player->velocity.y = (1.5f - player->gravity * 0.5f * 11.666667f * 11.666667f) / 11.666667f;
        player->field_12C = 0.0f;
        Animate(player, 10, 0.2f, player->field_12C);
        HideWeapon(player);
        break;

    case 18:
        player->field_128 = 0.0f;
        if (player->field_5A4) {
            func_0F0630(player->field_5A4);
            func_061910(player->field_5A4, 0.0f, 3);
        }
        break;

    case 19:
        player->velocity.y = 0.0f;
        player->field_144 = 0.23333797f;
        player->field_168 = 0;
        break;

    case 15: {
        player->field_160 = 0.0f;
        if (D_0016EF70 == 8) {
            if ((unsigned int)(D_001790B0.field_0E - 1) < 63)
                D_001790B0.field_0A = 0;
        }
        player->flags &= ~FLAG_45;

        float start = 0.0f;

        Animate(player, 11, 0.1f, start);
        if (player->field_5A0)
            func_0619E8(player->field_5A0, 1, 0.2f, 0, 1, start);
        ShowWeapon(player);
        break;
    }

    case 7:
        player->flags &= ~FLAG_45;
        player->field_168 = 1;
        player->velocity.y = player->field_118;
        player->field_23C = player->field_240 = player->field_244 = 0.0f;
        Animate(player, 8, 0.125f, 0.3f);
        player->gravity = -0.021903122f;
        player->velocity.y = (0.297872365f * STEP * STEP);
        ShowWeapon(player);
        break;

    case 14:
        player->flags &= ~FLAG_45;
        player->field_168 = 1;
        player->velocity.y = player->field_11C;
        Animate(player, 9, 0.125f, 0.233333334f);
        player->velocity.y = -(player->field_124 * 16.666668f);
        D_0014926C.value = (0.224999979f * 30.0f / 25.0f);
        ShowWeapon(player);
        break;

    case 8:
        player->flags &= ~FLAG_45;
        player->field_168 = 1;
        player->velocity.y = player->field_11C;
        player->field_128 = 0.0f;
        break;

    case 36:
        if (Animate(player, 55, 0.1f, 0.4f))
            player->model->pose->speed = 2.3f;
        player->velocity.y = 0.0f;
        break;

    case 9:
        player->flags &= ~FLAG_59;
        if (HasActiveGadget(player))
            func_0F0630(player->field_5A4);
        if (Animate(player, 12, 0.1f, 0.4f))
            player->model->pose->speed = 1.6f;
        player->velocity.y = 0.0f;
        break;

    case 10: {
        float start = 0.0f;

        player->flags &= ~FLAG_59;
        func_0F0630(player->field_5A4);
        if (Animate(player, 13, 0.15f, start))
            player->model->pose->speed = 1.6f;
        player->velocity.y = start;
        player->field_9CE = 0;
        break;
    }

    case 11: {
        float start = 0.0f;

        player->flags &= ~FLAG_59;
        func_0F0630(player->field_5A4);
        if (Animate(player, 14, 0.15f, start))
            player->model->pose->speed = 1.6f;
        player->velocity.y = start;
        player->field_9CE = 0;
        break;
    }

    case 13:
        func_04E850(player, 1);
        break;

    case 20: {
        float start = 0.0f;

        if (Animate(player, 18, 0.15f, start))
            player->model->pose->speed = 2.2f;
        player->velocity.y = start;
        break;
    }

    case 21:
        player->flags &= ~FLAG_45;
        player->field_168 = 1;
        player->velocity.y = (0.15f * STEP);
        Animate(player, 19, 0.15f, 0.0f);
        break;

    case 22:
        if (player->field_5A4)
            func_0619E8(player->field_5A4, 4, 0.3f, 0, 1, 0.0f);
        func_03F968(player);
        player->velocity.y = 0.0f;
        break;

    case 24:
        func_040F28(player);
        HideWeapon(player);
        player->velocity.y = 0.0f;
        break;

    case 25:
        func_042068(player);
        break;

    case 55:
        player->velocity.y = 0.0f;
        func_048F90(player);
        break;

    case 26:
        func_042A98(player);
        break;

    case 28:
        func_044758(player, -0.3f);
        player->next_state = 27;
        break;

    case 27:
        func_044758(player, -0.05f);
        g_bRenderPlayerShadow = 0;
        break;

    case 41:
        SetFlag(player->model, 8);
        player->handler = 0;
        Copy(&player->field_B1C, &player->position);
        if (player->model) {
            Vec3 target;

            func_02F6D8(player);
            Add(&target, &player->position, &player->model->offset);
            func_002CC8(0.0f, &target, 0);
            SetFlag(player->model, 0x20);
        }
        if (player->field_5A4)
            player->field_5A4->height += 10000.0f;
        if (player->field_5A8)
            player->field_5A8->height += 10000.0f;
        if (player->field_5A0)
            player->field_5A0->height += 10000.0f;
        if (player->field_5AC)
            player->field_5AC->height += 10000.0f;
        if (player->field_5D8)
            func_02FA48(player);
        if (player->field_5DC)
            func_02FAC0(player);
        if (player->field_5E4)
            func_02FAF0(player);
        func_02F870(player, 0);
        player->field_AD8 = 125.002495f;
        func_03EDD8(player, 0.0f, 0);
        g_bRenderPlayerShadow = 0;
        break;

    case 31:
        player->velocity.y = 0.0f;
        func_045608(player);
        break;

    case 34:
        func_056220(player);
        break;

    case 33:
        func_0544A0(player);
        break;

    case 37:
        player->velocity.y = 0.0f;
        func_056C38(player, func_0F4DE8(player->field_5A4));
        break;

    case 35:
        player->velocity.y = 0.0f;
        func_059EF0(player, D_0016C580);
        break;

    case 38:
        HideWeapon(player);
        Animate(player, 60, 0.125f, 0.0f);
        break;

    case 39:
        player->velocity.y = 0.0f;
        Animate(player, 18, 0.125f, player->velocity.y);
        break;

    case 42:
        player->velocity.y = 0.0f;
        Animate(player, 62, 0.125f, player->velocity.y);
        Copy(&player->field_B1C, &player->position);
        SetFlag(player->model, 8);
        break;

    case 44:
    case 45: {
        StartFixedCamera();
        ResetModelTimer(player, 5);
        Copy(&player->field_B1C, &player->position);

        unsigned char in_water = func_02E170(D_0017D2C0);

        PlaySound(player->model, in_water ? D_00149674.sound : D_0014927C.sound, 0);
        HideWeapon(player);
        SetFlag(player->model, 8);
        break;
    }

    case 43:
        Animate(player, 61, 0.125f, 0.0f);
        Copy(&player->field_B1C, &player->position);
        SetFlag(player->model, 8);
        break;

    case 46:
        StartFixedCamera();
        ResetModelTimer(player, 63);
        Copy(&player->field_B1C, &player->position);
        SetFlag(player->model, 8);
        PlaySound(player->model, D_00149298.sound, 1);
        g_bRenderPlayerShadow = 0;
        break;

    case 49:
        StartFixedCamera();
        player->model->flags &= ~0x200000;
        Animate(player, 0, 0.125f, 0.0f);
        Copy(&player->field_B1C, &player->position);
        SetFlag(player->model, 8);
        break;

    case 57:
        player->handler->start(player);
        break;

    case 59: {
        float start = 0.0f;
        float blend = 0.5f;

        player->field_168 = 2;
        Animate(player, 77, blend, start);
        player->field_138 = blend;
        func_02F848(0);
        player->field_2DC = start;
        player->field_2E4 = start;
        player->field_108 = 0;
        player->field_10A = 0;
        Set(&player->velocity, start, start, start);
        break;
    }

    case 60:
        Animate(player, 5, 0.5f, 0.0f);
        break;

    case 61:
        Animate(player, 78, 0.2f, 0.0f);
        break;

    case 65:
    case 74:
        player->velocity.y = 0.0f;
        if (player->handler)
            player->handler->start(player);
        break;

    case 66:
        Animate(player, 61, 0.15f, 0.0f);
        break;

    case 68:
        player->velocity.y = 0.0f;
        Animate(player, 82, 0.15f, player->velocity.y);
        Copy(&player->field_974, &player->front);
        break;

    case 70: {
        Object *ground = player->ground;

        player->field_15C = 0.0f;
        player->velocity.y = 0.0f;
        player->field_168 = 0;
        func_0F4CF0(ground);
        if (ground->table->components[ground->index].name == 0x71E93128)
            player->animation = 85;
        else
            player->animation = 86;
        PlaySound(player->model, D_00149288.sound, 1);

        float start = 0.0f;

        func_03EDD8(player, start, player->animation);
        if (player->field_5A0)
            func_0619E8(player->field_5A0, 0, 0.2f, 0, 1, start);
        HideWeapon(player);
        break;
    }

    case 67:
        HideWeapon(player);
        break;

    case 71:
        player->flags |= FLAG_45;
        PlaySound(player->model, D_00149280.sound, 1);
        player->field_13C = 3.4722917f;
        player->field_168 = 1;
        player->velocity.y = player->field_15C;
        player->field_128 = 12.500001f;
        player->field_12C = 12.500001f;
        Animate(player, 4, 0.2f, 0.0f);
        func_012AE8(player->field_1C4, &player->field_200, 0);
        break;

    case 50: {
        float start = 0.0f;
        float height;
        float water;
        int status;

        Animate(player, 82, 0.125f, start);
        Copy(&player->field_B1C, &player->position);
        player->field_AD8 = start;
        player->field_2DC = player->position.y;
        height = start;
        water = start;

        bool found = func_03BC10(player, &height, &water, &status, &player->field_148, 10.0f, 0.75f) == 1;

        if (!found)
            player->field_2E0 = height;
        else
            player->field_2E0 = player->position.y;
        break;
    }

    case 73: {
        float start = 0.0f;
        float time;
        float gravity;

        player->flags &= ~FLAG_45;
        player->field_168 = 1;
        player->velocity.y = player->field_118;
        player->field_244 = start;
        player->field_240 = start;
        player->field_23C = start;
        Animate(player, 8, D_001493C0.value, D_001493BC.value);
        time = D_001493B8.value * 25.0f * 0.0166666675f * 2.0f;
        player->field_170 = D_001493AC.value;
        gravity = -(D_001493B0.value / (time * time) * 60.0f * (1.0f / 25.0f) * 0.5f);
        player->velocity.y = -(gravity * time);
        player->gravity = gravity * D_001493B4.value;
        player->field_16C = start;
        ShowWeapon(player);
        break;
    }

    case 75: {
        HideWeapon(player);
        player->field_DB4 = player->mode;
        player->field_168 = 0;
        player->velocity.y = 0.0f;
        func_01E050(player, 20);

        float start = 0.0f;

        Animate(player, 94, 0.1f, start);
        player->field_D94 = start;
        func_02F918(player, 1);
        break;
    }

    case 76:
        func_02F918(player, 0);
        player->field_D94 = 0.0f;
        break;

    case 77: {
        HideWeapon(player);

        float start = 0.0f;

        func_03EDD8(player, start, 0);
        player->field_168 = 0;
        player->velocity.y = start;
        func_02F918(player, 0);
        player->field_D94 = start;
        break;
    }

    case 78: {
        float start = 0.0f;

        func_03EDD8(player, start, 95);
        player->field_D94 = start;
        func_01E050(player, 20);
        func_02F918(player, 1);
        break;
    }

    case 63:
        player->flags &= ~FLAG_45;
        player->field_128 = 12.500001f;
        player->field_12C = 12.500001f;
        player->gravity = -(0.00666666776f * STEP * STEP);
        PlaySound(player->model, D_00149280.sound, 1);
        player->field_168 = 1;
        Animate(player, 4, 0.2f, 0.0f);
        func_012AE8(player->field_1C4, &player->field_200, 0);
        player->ground = 0;
        break;
    }

    unsigned short state = player->next_state;

    player->next_state = -1;
    player->state = state;
    player->last_state = state;
}
