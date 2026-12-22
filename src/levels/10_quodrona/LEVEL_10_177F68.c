/* RAC5 role
 * Symbol: func_177F68
 * Name: DeactivateGravityCrystal
 * Kind: descriptive
 * Subsystem: Objects / Gravity crystal
 * Confidence: high
 * Behavior: Shuts down a gravity crystal. It unlinks the proxy node of the
 *   state from its list, stops and releases each of the three effect parts
 *   that is active, plays one sound and then emits three bursts of ten at
 *   0.165, 0.33 and 0.55 units along the direction of the object. It returns
 *   nothing.
 * Evidence: The class table names the slot GravityCrystal::deactivate.
 *   func_06D618 and func_06D0E0 release the parts, func_023BA0 returns the
 *   sound preset passed to func_081000, and func_100720 receives the burst
 *   record with its position for each distance and the frame count D_00210670.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x177F68; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x177F68 */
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

extern const char D_0022A8C0[];
extern const char D_0022A8F8[];
extern float D_00210670;

extern void func_06D618(char *record);
extern void func_06D0E0(char *record);
extern unsigned int func_023BA0(unsigned int index);
extern void func_081000(Obj *, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_100720(int frames, Burst *, int count, float, float);

static __inline__ void offset_position(float *out, const float *position, const float *direction, float scale)
{
    out[0] = position[0] + direction[0] * scale;
    out[1] = position[1] + direction[1] * scale;
    out[2] = position[2] + direction[2] * scale;
}

void func_177F68(Obj *obj)
{
    State *state = obj->state;
    Link *proxy = &state->proxy;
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
            func_06D618(state->parts[i]);
            func_06D0E0(state->parts[i]);
        }
    }

    burst.primary = D_0022A8C0;
    burst.height = obj->position[1];
    burst.one = 1.0f;
    burst.secondary = D_0022A8F8;
    burst.mode = 0;
    burst.flags[0] = 0;
    burst.flags[1] = 0;
    burst.flags[2] = 0;
    preset = (SoundPreset *)func_023BA0(6);
    if (preset != 0)
        func_081000(obj, (int)preset, 0, 0, 0, 0, 0, 1,
                    preset->args[0], preset->args[1], preset->args[2], preset->args[3]);

    offset_position(burst.position, obj->position, obj->direction, 0.165f);
    func_100720((int)D_00210670, &burst, 10, 0.0f, 0.0f);
    offset_position(burst.position, obj->position, obj->direction, 0.33f);
    func_100720((int)D_00210670, &burst, 10, 0.0f, 0.0f);
    offset_position(burst.position, obj->position, obj->direction, 0.55f);
    func_100720((int)D_00210670, &burst, 10, 0.0f, 0.0f);
}
