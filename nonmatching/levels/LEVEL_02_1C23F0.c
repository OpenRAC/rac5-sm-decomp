/* USA LEVEL_02.REL:1C23F0. Initializes two 80-byte parameter records exposed to the scene's effect calls.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_02.REL:1C23F0: 1052/1008 linked bytes,
 * 261 differing words, first difference +0x0.
 * LEVEL_17.REL:166978: 1052/1008 linked bytes,
 * 261 differing words, first difference +0x0.
 * Reopen when the following can be tested. Separate the constants written
 * after each powf from the record initializer and check the compiler's
 * aligned and unaligned aggregate copies.
 */

struct SoundParams {
    float field00;
    float field04;
    float field08;
    float field0c;
    float field10;
    float field14;
    float field18;
    float field1c;
    float field20;
    float field24;
    float field28;
    float field2c[2];
    float field34;
    float field38;
    float field3c;
    unsigned int field40;
    unsigned int field44;
    int field48;
    int field4c;
};

extern float D_003AF028[4];
extern float D_003AF038;
extern struct SoundParams D_003AF040;
extern struct SoundParams D_003AF090;

extern float powf(float base, float exponent);
extern void *memset(void *dest, int value, unsigned int size);

static __inline__ void InitParams(struct SoundParams *params, float value14,
                                 float value18, int value48, int value4c)
{
    memset(params, 0, sizeof(*params));
    params->field00 = 0.01111111231148242950439453125f;
    params->field04 = powf(0.97f, 1.0f);
    params->field08 = 0.3f;
    params->field0c = 0.13333334028720855712890625f;
    params->field10 = 0.26666667f;
    params->field14 = value14;
    params->field18 = value18;
    params->field1c = value14;
    params->field20 = value18;
    params->field24 = -0.104719765484333038330078125f;
    params->field28 = 0.104719765484333038330078125f;
    params->field34 = 30.0f;
    params->field38 = 45.0f;
    params->field3c = 0.5f;
    params->field40 = 0xff2f4ac7;
    params->field44 = 0xff4064cf;
    params->field48 = value48;
    params->field4c = value4c;
}

void func_1C23F0(int initialize, int pass)
{
    struct SoundParams params;

    if (pass == 0xffff && initialize != 0) {
        D_003AF028[0] = 0.0f;
        D_003AF028[1] = 0.0f;
        D_003AF028[2] = 0.0f;
        D_003AF028[3] = 1.0f;
        D_003AF038 = powf(0.975f, 1.0f);

        InitParams(&params, 0.05f, 0.15f, 10, 15);
        D_003AF040 = params;

        InitParams(&params, 0.03f, 0.1f, 4, 8);
        D_003AF090 = params;
    }
}
