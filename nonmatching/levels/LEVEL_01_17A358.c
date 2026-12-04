/* USA LEVEL_01.REL:0x17A358, measured with the pinned compiler.
 * 652 bytes, 58 differing words, first at +0x08.
 * Use the frame of the related teardown to recover burst record lifetimes.
 */
typedef struct Link Link;

struct Link {
    Link *next;
    char pad_04[0x10];
    Link *prev;
};

typedef struct State {
    char pad_00[4];
    Link proxy;
    char pad_1C[0x9C];
    char *parts[3];
    unsigned char active[3];
} State;

typedef struct Obj {
    char pad_00[0x10];
    float direction[3];
    char pad_1C[0x14];
    float position[3];
    char pad_3C[0x1C];
    State *state;
} Obj;

typedef struct SoundPreset {
    char pad_00[0x14];
    float args[4];
} SoundPreset;

typedef struct Burst {
    float position[3];
    int flags[3];
    const void *secondary;
    int mode;
    float one;
    float height;
    const void *primary;
} Burst;

typedef struct Voice Voice;

extern const char D_00221F70[];
extern const char D_00221FA8[];
extern float D_00207A38;

extern void func_06E400(char *record);
extern void func_06DEC8(char *record);
extern SoundPreset *func_024238(int id);
extern void func_0809D0(Obj *, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_100DE0(int frames, Burst *, int count, float, float);

static __inline__ void offset_position(float *out, const float *position, const float *direction, float scale)
{
    out[0] = position[0] + direction[0] * scale;
    out[1] = position[1] + direction[1] * scale;
    out[2] = position[2] + direction[2] * scale;
}

/* The burst record also appears in LEVEL_01:0x165320. */
void func_17A358(Obj *obj)
{
    State *state = obj->state;
    Link *proxy = &state->proxy;
    const float *position = obj->position;
    const float *direction = obj->direction;
    Burst burst;
    SoundPreset *preset;
    unsigned int i;

    if (proxy->prev != 0) {
        proxy->prev->next = proxy->next;
        if (proxy->next != 0)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }

    for (i = 0; i < 3; ++i) {
        if (state->active[i]) {
            func_06E400(state->parts[i]);
            func_06DEC8(state->parts[i]);
        }
    }

    burst.primary = D_00221F70;
    burst.height = obj->position[1];
    burst.one = 1.0f;
    burst.secondary = D_00221FA8;
    burst.mode = 0;
    burst.flags[0] = 0;
    burst.flags[1] = 0;
    burst.flags[2] = 0;
    preset = func_024238(6);
    if (preset != 0)
        func_0809D0(obj, (int)preset, 0, 0, 0, 0, 0, 1,
                    preset->args[0], preset->args[1], preset->args[2], preset->args[3]);

    offset_position(burst.position, position, direction, 0.165f);
    func_100DE0((int)D_00207A38, &burst, 10, 0.0f, 0.0f);
    offset_position(burst.position, position, direction, 0.33f);
    func_100DE0((int)D_00207A38, &burst, 10, 0.0f, 0.0f);
    offset_position(burst.position, position, direction, 0.55f);
    func_100DE0((int)D_00207A38, &burst, 10, 0.0f, 0.0f);
}
