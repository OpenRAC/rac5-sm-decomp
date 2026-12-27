/* RAC5 role
 * Symbol: func_1C9250
 * Name: InitEffectPresets
 * Kind: inferred
 * Subsystem: Particles
 * Confidence: medium
 * Behavior: Runs once at start-up and fills constant data of this module. It
 *   sets a rotation to the identity and builds three effect presets. A preset
 *   holds the lower and upper limit of the start color, end color, life in
 *   frames, speed, start and end size, spin per frame and damping. The first
 *   preset is a bluish mist that lives 12 to 18 frames, the second a white
 *   flash of 6 to 9 frames and the third a grey cloud of 25 to 37 frames.
 * Evidence: The four records D_003E89E8, D_003E89F8, D_003E8A38 and
 *   D_003E8A78 are written only here; the pairs of values and the units
 *   (steps of 1/25 second, 90 and 180 degrees per second) suggest the field
 *   meanings. The code that reads the presets has not been read, so the field
 *   names are inferred.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1CA728
 */

/* LEVEL_08.REL:0x1CA728 */
#define PER_FRAME (1.0f / 25.0f)
#define DEGREES 0.017453292f

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    unsigned int start_color_00[2];
    unsigned int end_color_08[2];
    int life_10[2];
    float speed_18[2];
    float start_size_20[2];
    float end_size_28[2];
    float spin_30[2];
    float damping_38[2];
} Preset;

extern Quat D_003E89E8;
extern Preset D_003E89F8;
extern Preset D_003E8A38;
extern Preset D_003E8A78;

extern void *memset(void *s, int value, int size);
extern float powf(float base, float exponent);

static __inline__ void SetIdentity(Quat *q)
{
    q->x = 0.0f;
    q->y = 0.0f;
    q->z = 0.0f;
    q->w = 1.0f;
}

static __inline__ float Power(const float *base, const float *exponent)
{
    return powf(*base, *exponent);
}

static __inline__ float PerFrame(float damping, float frames)
{
    return Power(&damping, &frames);
}

static __inline__ Preset MakeFirst(void)
{
    Preset p;

    memset(&p, 0, sizeof(p));
    p.start_color_00[0] = 0xB08080A0;
    p.start_color_00[1] = 0xB080A0A0;
    p.end_color_08[0] = 0x008080A0;
    p.end_color_08[1] = 0x0080A0A0;
    p.life_10[0] = 12;
    p.life_10[1] = 18;
    p.speed_18[0] = 1.5f * PER_FRAME;
    p.speed_18[1] = 2.5f * PER_FRAME;
    p.start_size_20[0] = 0.1f;
    p.start_size_20[1] = 0.15f;
    p.end_size_28[0] = 0.2f;
    p.end_size_28[1] = 0.3f;
    p.spin_30[0] = 90.0f * DEGREES * PER_FRAME;
    p.spin_30[1] = 180.0f * DEGREES * PER_FRAME;
    p.damping_38[0] = PerFrame(0.99f, 30.0f * (1.0f / 25.0f));
    p.damping_38[1] = PerFrame(0.995f, 30.0f * (1.0f / 25.0f));
    return p;
}

static __inline__ Preset MakeSecond(void)
{
    Preset p;

    memset(&p, 0, sizeof(p));
    p.start_color_00[0] = 0xFFFFFFFF;
    p.start_color_00[1] = 0xFFFFFFFF;
    p.end_color_08[0] = 0x00FFFFFF;
    p.end_color_08[1] = 0x00FFFFFF;
    p.life_10[0] = 6;
    p.life_10[1] = 9;
    p.speed_18[0] = 3.0f * PER_FRAME;
    p.speed_18[1] = 5.0f * PER_FRAME;
    p.start_size_20[0] = 0.1f;
    p.start_size_20[1] = 0.15f;
    p.end_size_28[0] = 0.3f;
    p.end_size_28[1] = 0.4f;
    p.spin_30[0] = 90.0f * DEGREES * PER_FRAME;
    p.spin_30[1] = 180.0f * DEGREES * PER_FRAME;
    p.damping_38[0] = PerFrame(0.99f, 30.0f * (1.0f / 25.0f));
    p.damping_38[1] = PerFrame(0.995f, 30.0f * (1.0f / 25.0f));
    return p;
}

static __inline__ Preset MakeThird(void)
{
    Preset p;

    memset(&p, 0, sizeof(p));
    p.start_color_00[0] = 0xAA666666;
    p.start_color_00[1] = 0xBB888888;
    p.end_color_08[0] = 0x00DDDDDD;
    p.end_color_08[1] = 0x00FFFFFF;
    p.life_10[0] = 25;
    p.life_10[1] = 37;
    p.speed_18[0] = 1.5f * PER_FRAME;
    p.speed_18[1] = 2.0f * PER_FRAME;
    p.start_size_20[0] = 0.1f;
    p.start_size_20[1] = 0.15f;
    p.end_size_28[0] = 0.3f;
    p.end_size_28[1] = 0.4f;
    p.spin_30[0] = 90.0f * DEGREES * PER_FRAME;
    p.spin_30[1] = 180.0f * DEGREES * PER_FRAME;
    p.damping_38[0] = PerFrame(0.99f, 30.0f * (1.0f / 25.0f));
    p.damping_38[1] = PerFrame(0.995f, 30.0f * (1.0f / 25.0f));
    return p;
}

void func_1C9250(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        SetIdentity(&D_003E89E8);
        D_003E89F8 = MakeFirst();
        D_003E8A38 = MakeSecond();
        D_003E8A78 = MakeThird();
    }
}
