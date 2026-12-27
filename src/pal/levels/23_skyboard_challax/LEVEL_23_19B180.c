/* RAC5 role
 * Symbol: func_19B180
 * Name: UpdateTitaniumBolt
 * Kind: descriptive
 * Subsystem: Pickups / Titanium bolt
 * Confidence: high
 * Behavior: Update callback of the titanium bolt pickup. While it waits, it
 *   turns the object, steps and draws two rotating glows, and when the player
 *   stands within one and a half units it either releases the bolt or starts
 *   the pick-up scene: the player enters mode 0x43, its skeleton callback is
 *   replaced and restored later, and the camera or a prompt animation is
 *   started. The second state waits for that animation, the third shows a
 *   prompt and frees the object when it is confirmed.
 * Evidence: The function is the update slot of the TitaniumBolt class and
 *   shares its scene code with the update callback of ArmorPickup
 *   (LEVEL_01:0x142F50). func_091988 draws each glow with a color from
 *   D_001F7310, func_073ED0 tests the player animation, and func_0CDD80 with
 *   func_0CD888 run the prompt from the texts of keys 0x1901 and 0x164B. The
 *   meaning of the player mode 0x43 is not named.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x19C5A0
 */

/* LEVEL_23.REL:0x19C5A0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[12];
} Rotation;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Pickup Pickup;

typedef struct {
    float height;
    float distance;
    float lift;
    float pitch;
    float yaw;
    unsigned char special;
    unsigned char taken;
} PickupConfig;

typedef struct {
    float angle;
    float spin;
    float phase;
    float phaseStep;
    float size;
    float amplitude;
    float pad18;
} Glow;

typedef struct {
    Matrix matrix;
    Glow glows[2];
    char pad78[0x1C];
    void (*update)(void *moby);
} PickupState;

struct Pickup {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0x0E];
    PickupConfig *config;
    PickupState *data;
};

typedef struct {
    char pad00[0xDC];
    void (*update)(void *moby);
} Hooks;

typedef struct {
    char pad00[0x48];
    Hooks *hooks;
} PlayerMoby;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0xC4];
    short mode;
    short nextMode;
    char pad104[0x498];
    PlayerMoby *moby;
} Player;

typedef struct {
    char pad00[0xB0];
    int texture;
} Sprites;

extern char D_00001370[];
extern Pickup *D_001DC264;
extern Vec4 D_001F72F8;
extern int D_001F7310[2];
extern Player D_002025C0;
extern Sprites D_00269200;
extern char D_00366658[];

extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern void func_0010F0(int index, char *update, char *camera);
extern void func_00D6C0(char *camera, Vec4 *target, float yaw, float pitch, float height, float distance, float lift);
extern void func_021EF0(Player *player, int mode);
extern int func_031F68(Player *player);
extern void func_035278(int value);
extern void func_045288(Player *player, Matrix *matrix);
extern void func_04DEB8(Player *player);
extern void func_0641F8(Player *player, int flag);
extern int func_064338(Player *player);
extern void func_073A88(Pickup *pickup, int notify);
extern int func_073ED0(PlayerMoby *moby, int mode);
extern void func_073F58(PlayerMoby *moby, float time, unsigned int animation);
extern void func_074128(PlayerMoby *moby, unsigned int animation, float blend, int a, int b, float rate);
extern void func_074950(float value);
extern void func_07DCA8(unsigned int mode);
extern void func_091988(Vec4 *position, unsigned int flags, float width, float height, int color, float cosine, float sine, int depth);
extern unsigned int func_0CD888(void);
extern void func_0CDD80(int mode, const char *text, const char *first, const char *second);
extern void func_114EC8(Rotation *out, float angle);
extern void func_115C70(Matrix *out, Matrix *a, Rotation *b);
extern void func_116B28(Vec3 *out, Matrix *matrix, Vec4 *in);
extern char *func_123C28(int key);
extern void func_19B690(Pickup *pickup);
extern void func_19B7F8(void *moby);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set3(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(Vec4 *out, Vec4 *a, Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float DistanceSquared(Vec4 *a, Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    else if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    return angle;
}

static __inline__ void DrawGlow(Vec4 *point, unsigned int flags, int color, float size, float angle)
{
    float cosine = cosf(angle);
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    func_091988(point, flags, size, size, color, cosine, sine, -100);
}

static __inline__ void StepGlow(Glow *glow)
{
    glow->angle = WrapAngle(glow->angle + glow->spin);
    glow->phase = WrapAngle(glow->phase + glow->phaseStep);
}

void func_19B180(Pickup *pickup)
{
    PickupConfig *config = pickup->config;
    PickupState *data = pickup->data;
    Player *player = &D_002025C0;

    switch (pickup->state) {
    case 0: {
        Rotation rotation;
        Vec4 point;
        unsigned int i;
        Glow *glow;
        unsigned int flags;
        int color;
        float size;

        func_114EC8(&rotation, (0.10471976548433304f * STEP));
        func_115C70(&pickup->matrix, &pickup->matrix, &rotation);
        AddScaled(&point, &pickup->matrix.position, &pickup->matrix.right, 0.6f);
        for (i = 0; i < 2; i++) {
            StepGlow(&data->glows[i]);
            glow = &data->glows[i];

            flags = (D_00269200.texture << 16) | 0x80007045;
            color = D_001F7310[i];
            size = glow->size + glow->amplitude * sinf(glow->phase);
            DrawGlow(&point, flags, color, size, glow->angle);
        }
        if (DistanceSquared(&pickup->matrix.position, &player->position) <= 2.25f) {
            Vec3 position;

            if ((unsigned char)func_031F68(&D_002025C0) || config->taken) {
                func_19B690(pickup);
                return;
            }
            if (func_064338(player))
                func_0641F8(player, 1);
            pickup->state = 1;
            player->mode = 0x43;
            player->nextMode = 0x43;
            func_021EF0(player, 0);
            data->update = player->moby->hooks->update;
            player->moby->hooks->update = func_19B7F8;
            D_001DC264 = pickup;
            func_074950(0.0f);
            func_116B28(&position, &data->matrix, &D_001F72F8);
            Set3(&pickup->matrix.position, position.x, position.y, position.z);
            if (config->special) {
                func_074128(player->moby, 0x50, 0.125f, 0, 1, 0.0f);
                func_04DEB8(player);
            } else {
                func_00D6C0(D_00366658, &pickup->matrix.position, config->yaw, config->pitch, config->height, config->distance, config->lift);
                func_0010F0(0, D_00001370, D_00366658);
                func_045288(&D_002025C0, &data->matrix);
                func_073F58(D_002025C0.moby, 0.0f, 0x50);
                func_035278(1);
            }
        }
        break;
    }
    case 1:
        if (func_073ED0(player->moby, 0))
            func_19B690(pickup);
        else if (config->special)
            func_04DEB8(player);
        else
            func_035278(1);
        break;
    case 2: {
        const char *text;

        func_07DCA8(0x400);
        text = func_123C28(0x1901);
        func_0CDD80(1, text, func_123C28(0x164B), 0);
        if (func_0CD888() == 1) {
            func_07DCA8(2);
            func_073A88(pickup, 1);
        }
        break;
    }
    }
}
