/* LEVEL_16.REL USA 0x08F148.
 * Isolated pinned route, GNU EE assembler. 396/384 linked bytes, 88 unequal words, first +0x14.
 * Use accepted pad callers and the single-player analogue to recover player and command lifetimes and align the named sites.
 */
typedef struct {
    unsigned char actuators[2];
    char pad02[10];
    float strength;
    float channel_a;
    float channel_b;
    char pad18[0x104];
} Pad;

typedef struct {
    char pad00[0x50];
    int vibration_enabled;
    char pad54[0x5A4];
} PlayerSettings;

extern Pad D_002541D0[2];
extern PlayerSettings *D_001A1AB8;
extern void func_079398(int index);
extern int func_018BD8(int state);
extern int scePadGetState(int port, int slot);
extern int scePadSetActDirect(int port, int slot, unsigned char *actuators);

extern float fabsf(float value);

/* The pointer selection preserves the order and tie case of the scalar tests. */
static __inline__ const float *max_ref(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ int near_zero(float value, float epsilon)
{
    return fabsf(value) <= epsilon;
}

static __inline__ const float *min_ref(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

void func_08F148(void)
{
    unsigned int port;

    for (port = 0; port < 2; port++) {
        Pad *pad = &D_002541D0[port];
        float strength;
        float level;
        float full_strength = 1.0f;

        func_079398(port);
        if (scePadGetState(port, 0) != 6)
            continue;

        pad->actuators[1] = 0;
        pad->actuators[0] = 0;
        level = *max_ref(&pad->channel_a, &pad->channel_b) / 10.0f;
        strength = *min_ref(&level, &full_strength);

        if (D_001A1AB8[port].vibration_enabled != 0 &&
            !(unsigned char)near_zero(strength, 0.01f) && func_018BD8(6) == 0) {
            pad->actuators[0] = 0;
            pad->actuators[1] = (int)(strength * 255.0f);
        }
        scePadSetActDirect(port, 0, pad->actuators);
        pad->strength = strength;
        pad->channel_b = 0.0f;
        pad->channel_a = 0.0f;
    }
    func_079398(0);
}
