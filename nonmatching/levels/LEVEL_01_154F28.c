/* LEVEL_01 0x154F28. Initializes a particle settings block and caches
   the trigonometric values. The pinned link gives 660 of 668 bytes,
   with 145 differing words from +0 at this placement. The other ten
   comparison placements also differ in module-local data bindings.
   Reopen when the original global grouping and named import sites
   can be reproduced and the data bindings can be verified per module. */

typedef struct {
    float offset[3];
    float scale;
} Transform;

typedef struct {
    float field_00;
    float field_04;
    float field_08;
    float field_0c;
    float field_10;
    float field_14;
    float field_18;
    float field_1c;
    float field_20;
    float field_24;
    int field_28;
    float field_2c;
    float field_30;
    float field_34;
    float field_38;
    float field_3c;
    int field_40;
    char reserved_44[0x10];
} ParticleSettings;

extern Transform D_00391B18;
extern float D_00391B28;
extern float D_00391B2C;
extern float D_00391B30;
extern float D_00391B34;
extern ParticleSettings D_00391B38;
extern float D_00391B8C;
extern float D_00391B90;

extern float sinf(float);
extern float cosf(float);
extern float powf(float, float);
extern void *memset(void *, int, unsigned int);

void func_154F28(int enable, int event)
{
    ParticleSettings settings;

    if (event != 0xffff || !enable)
        return;

    D_00391B18.offset[0] = 0;
    D_00391B18.scale = 1.0f;
    D_00391B18.offset[1] = 0;
    D_00391B18.offset[2] = 0;
    D_00391B28 = sinf(0.01f);
    D_00391B2C = cosf(0.01f);
    D_00391B30 = sinf(0.030000001f);
    D_00391B34 = cosf(0.030000001f);
    memset(&settings, 0, sizeof(settings));

    settings.field_00 = -0.016666668f;
    settings.field_04 = powf(0.01f, 1.0f);
    settings.field_08 = 0.95f;
    settings.field_0c = 0.5f;
    settings.field_10 = 0.5f;
    settings.field_14 = 0.6f;
    settings.field_18 = 0.0066666673f;
    settings.field_1c = 0.95f;
    settings.field_20 = 0.85f;
    settings.field_24 = 4.5f;
    settings.field_28 = 2;
    settings.field_2c = 3.0f;
    settings.field_34 = 0.051f;
    settings.field_38 = 5.0f;
    settings.field_3c = 100.0f;
    settings.field_40 = 0x868;

    D_00391B38 = settings;
    D_00391B8C = sinf(0.10000001f);
    D_00391B90 = cosf(0.10000001f);
}
