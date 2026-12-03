/* LEVEL_18:0x031F88 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct GDE_Sound {
    char pad00[0x14];
    float volume_ratio;
    float pitch_ratio;
    float distance_ratio;
    float falloff_ratio;
} GDE_Sound;

extern GDE_Sound *D_001A35B4;
extern GDE_Sound *D_001A35B8;
extern GDE_Sound *D_001A35BC;
extern GDE_Sound *D_001A35C4;
extern GDE_Sound *D_001A35C8;
extern GDE_Sound *D_001A35CC;
extern GDE_Sound *D_001A35D0;
extern GDE_Sound *D_001A35D8[3];
extern GDE_Sound *D_001A35E4;

extern struct GDE_Sound *func_105B48(unsigned hash);

void func_031F88(void)
{
    if (!D_001A35B4)
        {
            struct GDE_Sound *resolved_sound = func_105B48(0x1298E61B);
            D_001A35B4 = (GDE_Sound *)resolved_sound;
        }
    if (!D_001A35B8)
        {
            struct GDE_Sound *resolved_sound = func_105B48(0xF4F95945);
            D_001A35B8 = (GDE_Sound *)resolved_sound;
        }
    if (!D_001A35BC)
        {
            struct GDE_Sound *resolved_sound = func_105B48(0x090979AC);
            D_001A35BC = (GDE_Sound *)resolved_sound;
        }
    if (!D_001A35C4)
        {
            struct GDE_Sound *resolved_sound = func_105B48(0xF5F63C3D);
            D_001A35C4 = (GDE_Sound *)resolved_sound;
        }
    if (!D_001A35C8)
        {
            struct GDE_Sound *resolved_sound = func_105B48(0x5B9C5FD5);
            D_001A35C8 = (GDE_Sound *)resolved_sound;
        }
    if (!D_001A35CC)
        {
            struct GDE_Sound *resolved_sound = func_105B48(0x4DABDBB6);
            D_001A35CC = (GDE_Sound *)resolved_sound;
        }
    if (!D_001A35D0)
        {
            struct GDE_Sound *resolved_sound = func_105B48(0xB84BF700);
            D_001A35D0 = (GDE_Sound *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_105B48(0xC8DA3575);
        D_001A35D8[0] = (GDE_Sound *)resolved_sound;
    }
    if (D_001A35D8[0])
        D_001A35D8[0]->volume_ratio *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_105B48(0x23ED8E76);
        D_001A35D8[1] = (GDE_Sound *)resolved_sound;
    }
    if (D_001A35D8[1])
        D_001A35D8[1]->volume_ratio *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_105B48(0xCC2FE548);
        D_001A35D8[2] = (GDE_Sound *)resolved_sound;
    }
    if (D_001A35D8[2])
        D_001A35D8[2]->volume_ratio *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_105B48(0x8569B635);
        D_001A35E4 = (GDE_Sound *)resolved_sound;
    }
    if (D_001A35E4)
        D_001A35E4->volume_ratio *= 0.7f;
}
