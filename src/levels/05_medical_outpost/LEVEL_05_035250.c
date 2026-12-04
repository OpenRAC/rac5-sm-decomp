/* LEVEL_05:0x035250 -- placement copy of LEVEL_01_037540.c: lazily loads a set of cached assets and darkens the scale of four more. */
struct WAD_FILE_SOUND_BLOCK {
    unsigned int signature;
    char reserved_04[0xC];
    unsigned int flags;
    float value_14;
    float value_18;
    float value_1c;
    float value_20;
    int cleared_24;
};

extern struct WAD_FILE_SOUND_BLOCK *D_001E397C;
extern struct WAD_FILE_SOUND_BLOCK *D_001E3980;
extern struct WAD_FILE_SOUND_BLOCK *D_001E3984;
extern struct WAD_FILE_SOUND_BLOCK *D_001E398C;
extern struct WAD_FILE_SOUND_BLOCK *D_001E3990;
extern struct WAD_FILE_SOUND_BLOCK *D_001E3994;
extern struct WAD_FILE_SOUND_BLOCK *D_001E3998;
extern struct WAD_FILE_SOUND_BLOCK *D_001E39A0[3];
extern struct WAD_FILE_SOUND_BLOCK *D_001E39AC;

extern struct GDE_Sound *func_1259E0(unsigned int signature);

void func_035250(void)
{
    if (!D_001E397C)
        {
            struct GDE_Sound *resolved_sound = func_1259E0(0x1298E61B);
            D_001E397C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
        }
    if (!D_001E3980)
        {
            struct GDE_Sound *resolved_sound = func_1259E0(0xF4F95945);
            D_001E3980 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
        }
    if (!D_001E3984)
        {
            struct GDE_Sound *resolved_sound = func_1259E0(0x090979AC);
            D_001E3984 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
        }
    if (!D_001E398C)
        {
            struct GDE_Sound *resolved_sound = func_1259E0(0xF5F63C3D);
            D_001E398C = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
        }
    if (!D_001E3990)
        {
            struct GDE_Sound *resolved_sound = func_1259E0(0x5B9C5FD5);
            D_001E3990 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
        }
    if (!D_001E3994)
        {
            struct GDE_Sound *resolved_sound = func_1259E0(0x4DABDBB6);
            D_001E3994 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
        }
    if (!D_001E3998)
        {
            struct GDE_Sound *resolved_sound = func_1259E0(0xB84BF700);
            D_001E3998 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
        }
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0xC8DA3575);
        D_001E39A0[0] = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    if (D_001E39A0[0])
        D_001E39A0[0]->value_14 *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0x23ED8E76);
        D_001E39A0[1] = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    if (D_001E39A0[1])
        D_001E39A0[1]->value_14 *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0xCC2FE548);
        D_001E39A0[2] = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    if (D_001E39A0[2])
        D_001E39A0[2]->value_14 *= 0.7f;
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0x8569B635);
        D_001E39AC = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    if (D_001E39AC)
        D_001E39AC->value_14 *= 0.7f;
}
