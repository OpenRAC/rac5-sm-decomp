/* LEVEL_02:0x03BF88 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct GDE_Sound {
    char reserved[0x14];
    float volume_ratio, pitch_ratio, distance_ratio, falloff_ratio;
} GDE_Sound;

extern GDE_Sound *D_002095BC;
extern GDE_Sound *D_002095C0;
extern GDE_Sound *D_002095C4;
extern GDE_Sound *D_002095CC;
extern GDE_Sound *D_002095D0;
extern GDE_Sound *D_002095D4;
extern GDE_Sound *D_002095D8;
extern GDE_Sound *D_002095E0[3];
extern GDE_Sound *D_002095EC;

extern struct GDE_Sound *func_130418(unsigned hash);

void func_03BF88(void)
{
    if (!D_002095BC)
        {
            struct GDE_Sound *resolved_sound = func_130418(0x1298E61B);
            D_002095BC = (GDE_Sound *)resolved_sound;
        }
    if (!D_002095C0)
        {
            struct GDE_Sound *resolved_sound = func_130418(0xF4F95945);
            D_002095C0 = (GDE_Sound *)resolved_sound;
        }
    if (!D_002095C4)
        {
            struct GDE_Sound *resolved_sound = func_130418(0x090979AC);
            D_002095C4 = (GDE_Sound *)resolved_sound;
        }
    if (!D_002095CC)
        {
            struct GDE_Sound *resolved_sound = func_130418(0xF5F63C3D);
            D_002095CC = (GDE_Sound *)resolved_sound;
        }
    if (!D_002095D0)
        {
            struct GDE_Sound *resolved_sound = func_130418(0x5B9C5FD5);
            D_002095D0 = (GDE_Sound *)resolved_sound;
        }
    if (!D_002095D4)
        {
            struct GDE_Sound *resolved_sound = func_130418(0x4DABDBB6);
            D_002095D4 = (GDE_Sound *)resolved_sound;
        }
    if (!D_002095D8)
        {
            struct GDE_Sound *resolved_sound = func_130418(0xB84BF700);
            D_002095D8 = (GDE_Sound *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_130418(0xC8DA3575);
        D_002095E0[0] = (GDE_Sound *)resolved_sound;
    }
    if (D_002095E0[0])
        D_002095E0[0]->volume_ratio *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_130418(0x23ED8E76);
        D_002095E0[1] = (GDE_Sound *)resolved_sound;
    }
    if (D_002095E0[1])
        D_002095E0[1]->volume_ratio *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_130418(0xCC2FE548);
        D_002095E0[2] = (GDE_Sound *)resolved_sound;
    }
    if (D_002095E0[2])
        D_002095E0[2]->volume_ratio *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_130418(0x8569B635);
        D_002095EC = (GDE_Sound *)resolved_sound;
    }
    if (D_002095EC)
        D_002095EC->volume_ratio *= 0.7f;
}
