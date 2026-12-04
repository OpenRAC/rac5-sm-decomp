/* USA LEVEL_16:0x1447D0. Initialize three effect parameter records.
 *
 * The default profile emits 1360 of 1300 bytes and differs at +0x0.
 * Check the struct copy and the placement bindings for the parameter array.
 * The accepted LEVEL_16_1425F8 uses the 0x50-byte entries by index.
 */
typedef struct Parameters {
    float value_00;
    float value_04;
    float value_08;
    float value_0C;
    float value_10;
    float value_14;
    float value_18;
    float value_1C;
    float value_20;
    float value_24;
    float value_28;
    float value_2C;
    float value_30;
    float value_34;
    float value_38;
    float value_3C;
    unsigned int start_color;
    unsigned int end_color;
    int count_48;
    int count_4C;
} Parameters;

extern float D_002E4A50[4];
extern float D_002E4A60;
extern Parameters D_002E4A68[3];
extern void *memset(void *destination, int value, unsigned int bytes);
extern float powf(float base, float exponent);

static __inline__ void Initialize(Parameters *out, unsigned int start, unsigned int end)
{
    Parameters p;

    memset(&p, 0, sizeof(p));
    p.value_04 = powf(1.0f, 1.0f);
    p.value_08 = 0.25f;
    p.value_0C = 0.08f;
    p.value_10 = 0.16f;
    p.value_14 = 0.2f;
    p.value_18 = 0.3f;
    p.value_24 = -2.0f;
    p.value_28 = 2.0f;
    p.value_34 = 7.5f;
    p.value_38 = 9.90000057220458984375f;
    p.value_3C = 1.0f;
    p.start_color = start;
    p.end_color = end;
    p.count_48 = 8;
    p.count_4C = 12;
    *out = p;
}

void func_1447D0(int slot, int value)
{
    if (value != 0xFFFF || !slot)
        return;

    D_002E4A50[0] = 0.0f;
    D_002E4A50[3] = 1.0f;
    D_002E4A50[1] = 0.0f;
    D_002E4A50[2] = 0.0f;
    D_002E4A60 = powf(5.0f, 1.0f);

    Initialize(&D_002E4A68[0], 0xFF00FFFF, 0xFF40C0FF);
    Initialize(&D_002E4A68[1], 0xFF606060, 0xFFA0A0A0);
    Initialize(&D_002E4A68[2], 0xFF00FFFF, 0xFF0000FF);
}
