/* USA LEVEL_16.REL 0x138380, 540-byte body.
 * Measured pinned links 536 bytes with 95 differing words.
 * The first differing byte is at +0x4.
 * Recover the original timer branch and call scheduling, and verify the descriptor-to-model installation path.
 */
typedef struct Obj Obj;
typedef struct AnimSet AnimSet;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char bytes[0x68];
} Pool;

typedef struct {
    char padding00[0x30];
    AnimSet *animation;
} Config;

typedef struct {
    char padding00[0x10];
    unsigned short handle;
    char padding12;
    unsigned char pool;
    char padding14[0x20];
    Vec4 reaction;
    char padding44[0x20];
    float timer;
    char padding68[8];
    unsigned char slot;
} State;

struct Obj {
    char padding00[0x45];
    unsigned char mode;
    char padding46[0xe];
    Config *config;
    State *data;
};

extern Pool D_001DE3F8[];
extern float D_001D20A8[], D_001D20B8[];
extern void func_0155D8(Obj *obj, int enabled, AnimSet *animation,
                        unsigned int slot);
extern void func_013F70(Vec4 *out, Obj *obj, Vec3 *position, Vec4 *direction,
                        Obj *source);
extern void func_1868C8(Vec4 *out, Obj *obj, Vec3 *position, Vec4 *direction,
                        Obj *source, float horizontal, float vertical);
extern void func_1394D0(Obj *obj, unsigned char oldMode, unsigned char mode);
extern void func_086440(Pool *pool, unsigned short handle);
extern void func_14B0E0(AnimSet *animation, unsigned int slot);
extern void func_113708(Obj *obj, int points);

int func_138380(Obj *obj, int mode, int variant, Vec3 *position,
                Vec4 *direction, Obj *source, float step)
{
    Config *config = obj->config;
    State *state = obj->data;
    float timer;

    if ((unsigned int)(obj->mode - 0x19) < 2U && mode != 7)
        return 1;
    if (mode != 10) {
        if (mode == 6 && 0.0f < state->timer)
            func_0155D8(obj, 1, config->animation, state->slot);
        else if (mode == 7)
            func_0155D8(obj, 0, config->animation, state->slot);

        timer = state->timer - step;
        state->timer = timer;
        if (!(timer <= 0.0f)) {
            if (variant) {
                func_013F70(&state->reaction, obj, position, direction, source);
                state->reaction.w = 0.0f;
                func_1394D0(obj, obj->mode, 0x18);
            }
            return 2;
        }
        if (mode != 11) {
            func_0155D8(obj, 0, config->animation, state->slot);
            func_1868C8(&state->reaction, obj, position, direction, source,
                        D_001D20A8[variant], D_001D20B8[variant]);
            func_1394D0(obj, obj->mode, 0x19);
            func_113708(source, 1);
            return 3;
        }
    }

    if (state->handle != 0xffffU) {
        func_086440(&D_001DE3F8[state->pool], state->handle);
        state->handle = 0xffffU;
    }
    func_14B0E0(config->animation, state->slot);
    func_113708(source, 1);
    return 3;
}
