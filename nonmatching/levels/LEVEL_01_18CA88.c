/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x18CA88. 1360 of 1336 bytes, first differing word at +0x8 in the save sequence. Reopen when the shared stack slot and aggregate copies can be compared under a supported profile. */
typedef struct {
    float first;
    float decay;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    unsigned int color0;
    unsigned int color1;
    int kind;
    int mode;
} Settings;

typedef struct {
    float decay;
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    unsigned int color0;
    unsigned int color1;
    int kind;
    int mode;
} ShortSettings;

extern float D_00396BF0[4];
extern Settings D_00396C00;
extern Settings D_00396C50;
extern ShortSettings D_00396CA0;

extern void *memset(void *dest, int value, unsigned int size);
extern float powf(float base, float exponent);

void func_18CA88(int initialize, int priority)
{
    union {
        Settings settings;
        ShortSettings short_settings;
    } entry;

    if (priority != 65535 || initialize == 0)
        return;

    D_00396BF0[0] = 0.0f;
    D_00396BF0[3] = 1.0f;
    D_00396BF0[1] = 0.0f;
    D_00396BF0[2] = 0.0f;

    memset(&entry.settings, 0, sizeof(entry.settings));
    entry.settings.first = 0.008f;
    entry.settings.decay = powf(1.0f, 1.0f);
    entry.settings.f08 = 0.2f;
    entry.settings.f0C = 0.060000002f;
    entry.settings.f10 = 0.08f;
    entry.settings.f14 = 0.25f;
    entry.settings.f18 = 0.7f;
    entry.settings.f20 = 1.5f;
    entry.settings.f34 = 30.0f;
    entry.settings.f38 = 45.0f;
    entry.settings.f3C = 1.0f;
    entry.settings.color0 = 0xffffffffu;
    entry.settings.color1 = 0xffffbbbbu;
    entry.settings.kind = 1;
    entry.settings.mode = 2;
    entry.settings.f1C = 1.0f;
    D_00396C00 = entry.settings;

    memset(&entry.settings, 0, sizeof(entry.settings));
    entry.settings.decay = powf(0.97f, 1.0f);
    entry.settings.f08 = 0.2f;
    entry.settings.f10 = 0.16f;
    entry.settings.f14 = 0.25f;
    entry.settings.f18 = 0.7f;
    entry.settings.f1C = 1.75f;
    entry.settings.f20 = 2.0f;
    entry.settings.f28 = 0.10000001f;
    entry.settings.f34 = 45.0f;
    entry.settings.f38 = 60.0f;
    entry.settings.f3C = 1.0f;
    entry.settings.color0 = 0xffffffffu;
    entry.settings.color1 = 0x80ffffffu;
    entry.settings.mode = 1;
    entry.settings.f0C = 0.10000001f;
    entry.settings.kind = 1;
    D_00396C50 = entry.settings;

    memset(&entry.short_settings, 0, sizeof(entry.short_settings));
    entry.short_settings.decay = powf(0.97f, 1.0f);
    entry.short_settings.f04 = 0.2f;
    entry.short_settings.f08 = 0.10000001f;
    entry.short_settings.f0C = 0.16f;
    entry.short_settings.f10 = 0.5f;
    entry.short_settings.f14 = 4.0f;
    entry.short_settings.f18 = 3.0f;
    entry.short_settings.f1C = 5.0f;
    entry.short_settings.f20 = -0.17453294f;
    entry.short_settings.f24 = 0.17453294f;
    entry.short_settings.f28 = -0.02f;
    entry.short_settings.f2C = 0.02f;
    entry.short_settings.f30 = 60.0f;
    entry.short_settings.f34 = 90.0f;
    entry.short_settings.color0 = 0x88ffffffu;
    entry.short_settings.color1 = 0x44ffffffu;
    entry.short_settings.mode = 1;
    entry.short_settings.kind = 1;
    D_00396CA0 = entry.short_settings;
}
