/* LEVEL_05:0x189A18 -- registers the effect resources: packs the id fields into the shared word, stores the handles and sets the size of the third one. */
typedef struct {
    char pad00[0x1C];
    unsigned int id;
    char pad20[0xAC];
    unsigned int mode;
} Cfg;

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

extern Cfg D_00283C80;
extern unsigned int D_001F7804;
extern unsigned int D_001F7808;
extern unsigned int D_001F780C;
extern struct WAD_FILE_SOUND_BLOCK *D_001F7810;
extern struct WAD_FILE_SOUND_BLOCK *D_001F7814[1];
extern struct WAD_FILE_SOUND_BLOCK *D_001F7818;
extern unsigned int func_0FCC38(unsigned int a);
extern int func_1C38A8(unsigned int value);
extern struct GDE_Sound *func_1259E0(unsigned int signature);

void func_189A18(void)
{
    unsigned int mode;

    mode = D_00283C80.mode;
    D_001F7804 = (D_001F7804 & 0xF800FFFF) | (D_00283C80.id << 16);
    D_001F7808 = func_0FCC38((mode << 16) | 0xC0001041);
    D_001F780C = func_1C38A8((D_001F7804 & 0xF800FFFF) | (D_00283C80.id << 16));
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0xFA0D0516);
        D_001F7810 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0x88742A40);
        D_001F7814[0] = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    {
        struct GDE_Sound *resolved_sound = func_1259E0(0x3DE23313);
        D_001F7818 = (struct WAD_FILE_SOUND_BLOCK *)resolved_sound;
    }
    if (D_001F7814[0] != 0) {
        D_001F7814[0]->value_1c = 50.0f;
        D_001F7814[0]->value_18 = 50.0f;
    }
}
