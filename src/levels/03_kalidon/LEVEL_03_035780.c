/* LEVEL_03:0x035780 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
typedef struct GDE_Sound {
    char reserved[0x14];
    float volume_ratio, pitch_ratio, distance_ratio, falloff_ratio;
} GDE_Sound;

extern GDE_Sound *D_0020CC7C;
extern GDE_Sound *D_0020CC80;
extern GDE_Sound *D_0020CC84;
extern GDE_Sound *D_0020CC8C;
extern GDE_Sound *D_0020CC90;
extern GDE_Sound *D_0020CC94;
extern GDE_Sound *D_0020CC98;
extern GDE_Sound *D_0020CCA0[3];
extern GDE_Sound *D_0020CCAC;

extern struct GDE_Sound *func_1282D0(unsigned hash);

void func_035780(void)
{
    if (!D_0020CC7C)
        {
            struct GDE_Sound *resolved_sound = func_1282D0(0x1298E61B);
            D_0020CC7C = (GDE_Sound *)resolved_sound;
        }
    if (!D_0020CC80)
        {
            struct GDE_Sound *resolved_sound = func_1282D0(0xF4F95945);
            D_0020CC80 = (GDE_Sound *)resolved_sound;
        }
    if (!D_0020CC84)
        {
            struct GDE_Sound *resolved_sound = func_1282D0(0x090979AC);
            D_0020CC84 = (GDE_Sound *)resolved_sound;
        }
    if (!D_0020CC8C)
        {
            struct GDE_Sound *resolved_sound = func_1282D0(0xF5F63C3D);
            D_0020CC8C = (GDE_Sound *)resolved_sound;
        }
    if (!D_0020CC90)
        {
            struct GDE_Sound *resolved_sound = func_1282D0(0x5B9C5FD5);
            D_0020CC90 = (GDE_Sound *)resolved_sound;
        }
    if (!D_0020CC94)
        {
            struct GDE_Sound *resolved_sound = func_1282D0(0x4DABDBB6);
            D_0020CC94 = (GDE_Sound *)resolved_sound;
        }
    if (!D_0020CC98)
        {
            struct GDE_Sound *resolved_sound = func_1282D0(0xB84BF700);
            D_0020CC98 = (GDE_Sound *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_1282D0(0xC8DA3575);
        D_0020CCA0[0] = (GDE_Sound *)resolved_sound;
    }
    if (D_0020CCA0[0])
        D_0020CCA0[0]->volume_ratio *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1282D0(0x23ED8E76);
        D_0020CCA0[1] = (GDE_Sound *)resolved_sound;
    }
    if (D_0020CCA0[1])
        D_0020CCA0[1]->volume_ratio *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1282D0(0xCC2FE548);
        D_0020CCA0[2] = (GDE_Sound *)resolved_sound;
    }
    if (D_0020CCA0[2])
        D_0020CCA0[2]->volume_ratio *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1282D0(0x8569B635);
        D_0020CCAC = (GDE_Sound *)resolved_sound;
    }
    if (D_0020CCAC)
        D_0020CCAC->volume_ratio *= 0.7f;
}
