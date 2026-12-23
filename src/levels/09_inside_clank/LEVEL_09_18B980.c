/* RAC5 role
 * Symbol: func_18B980
 * Name: DrawNanoBotEffects
 * Kind: descriptive
 * Subsystem: World objects / Nano Bot
 * Confidence: medium
 * Behavior: Drawing callback of the bot. When the bot is marked visible it
 *   draws two small lights beside bones 5 and 4 and a third one at bone 7 with
 *   full alpha, all in the color of the bot. It creates the thruster particles
 *   once, gives every particle bone 15 as its source and a velocity along a
 *   constant direction, and clears the mark.
 * Evidence: NanoBotActivate installs this body as a handler. func_18BF08
 *   returns one of two colors by the state, func_079A38 fills a bone matrix,
 *   func_0E4EE8 creates particles that follow a source and func_0E5028 updates
 *   one of them. That bone 15 is a thruster is inferred from the particles.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x18B980; one complete USA placement
 */

/* LEVEL_09.REL:0x18B980 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Motion {
    Vec4 velocity;
    Matrix *source;
} Motion;

typedef struct Follower {
    char pad_00[0x30];
    Motion motion;
} Follower;

typedef struct FollowerConfig {
    char pad_00[0x2C];
    unsigned int count;
} FollowerConfig;

typedef struct State {
    char pad_00[0x24];
    unsigned char visible;
    Follower *followers[4];
} State;

typedef struct Settings {
    char pad_00[0x67];
    unsigned char followers_created;
} Settings;

typedef struct Object {
    char pad_00[0x54];
    Settings *settings;
    State *data;
} Object;

typedef struct RenderContext RenderContext;

extern unsigned int D_001E0274;
extern unsigned int D_001F2730;
extern Vec4 D_00201A98;
extern const FollowerConfig D_0020D850;
extern float func_079A38(Object *object, Matrix *matrix, int bone);
extern unsigned int func_18BF08(Object *object);
extern RenderContext *func_095BD8(unsigned int slot, int alternate);
extern void func_097070(RenderContext *context, const Vec4 *position, unsigned int texture, float width, float height,
                        unsigned int color, int depth_offset);
extern int func_0E4EE8(Follower **out, const FollowerConfig *config, Matrix *source, int kind, int silent, int first);
extern void func_0E5028(Follower *follower);

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Scale(Vec4 *out, const Vec4 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static inline void DrawLight(const Vec4 *position, unsigned int color, unsigned int texture, int depth_offset)
{
    unsigned int slot;

    for (slot = 0; slot < 1; slot++) {
        if (D_001E0274 & (1 << slot))
            func_097070(func_095BD8(slot, 0), position, texture, 0.1f, 0.1f, color, depth_offset);
    }
}

static inline void SetMotion(Motion *motion, Matrix *source)
{
    motion->source = source;
    Scale(&motion->velocity, &D_00201A98, -0.4f);
}

void func_18B980(Object *object)
{
    State *data = object->data;
    Settings *settings = object->settings;
    Matrix matrix;
    Vec4 position;
    Follower *follower;
    unsigned int i;

    if (!data->visible)
        return;
    func_079A38(object, &matrix, 5);
    AddScaled(&position, &matrix.position, &matrix.up, 0.11f);
    DrawLight(&position, func_18BF08(object), D_001F2730, 0);
    func_079A38(object, &matrix, 4);
    AddScaled(&position, &matrix.position, &matrix.up, -0.11f);
    DrawLight(&position, func_18BF08(object), D_001F2730, 0);
    func_079A38(object, &matrix, 7);
    DrawLight(&matrix.position, (func_18BF08(object) & 0xFFFFFF) | 0xFF000000, D_001F2730, 500);
    func_079A38(object, &matrix, 15);
    if (!settings->followers_created) {
        func_0E4EE8(data->followers, &D_0020D850, &matrix, 1, 1, 1);
        settings->followers_created = 1;
    }
    for (i = 0; i < D_0020D850.count; i++) {
        follower = data->followers[i];
        if (follower) {
            SetMotion(&follower->motion, &matrix);
            func_0E5028(follower);
        }
    }
    data->visible = 0;
}
