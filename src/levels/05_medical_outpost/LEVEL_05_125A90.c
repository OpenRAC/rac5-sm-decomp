/* LEVEL_05:0x125A90 -- placement copy of LEVEL_01_12A118.c: picks one of two cached sound-bank slots for a bank id, loading into the next slot when the bank is not resident. */

typedef struct {
    char pad_00[0x7C];
    int id_7C;
} Bank;

typedef struct WAD_FILE_HEADER WadFileHeader;
typedef struct WadLocationID WadLocationID;
typedef WadFileHeader *(*FindWadAsset)(WadLocationID *location, unsigned int signature, int asset_type, int preference);

extern WadFileHeader *func_125E80(WadLocationID *location, unsigned int signature, int asset_type, int preference);

extern char D_00220E40[];
extern int D_001F5F28[2];
extern int D_001F5F18[2][2];
extern int D_0033D850[2][2];

extern Bank *GLOBALWAD_GetTransitionBank__FUi(unsigned int wad);
extern void snd_UnloadBank(int h);
extern void DelayThread(int t);
extern int snd_FlushSoundCommands(void);
extern int SND_FixupSoundSignaturesIOP__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADERb(unsigned int *p, void *context, FindWadAsset find_asset, int flag);

void func_125A90(char *sel, unsigned int *out, unsigned int wad)
{
    int which;
    Bank *bank;
    int id;
    int i;
    int h;
    int r;

    which = sel != D_00220E40;
    bank = GLOBALWAD_GetTransitionBank__FUi(wad);
    if (bank == 0) {
        return;
    }
    id = bank->id_7C;
    for (i = 0; i < 2; i++) {
        if (D_0033D850[which][i] == id) {
            D_001F5F28[which] = i;
            return;
        }
    }
    D_001F5F28[which] = (D_001F5F28[which] + 1) % 2;
    h = D_001F5F18[which][D_001F5F28[which]];
    if (h != 0) {
        snd_UnloadBank(h);
        while (snd_FlushSoundCommands() != 0) {
            DelayThread(800);
        }
    }
    r = SND_FixupSoundSignaturesIOP__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADERb(out, (void *)id, func_125E80, 1);
    D_001F5F18[which][D_001F5F28[which]] = r;
    if (r != 0) {
        D_0033D850[which][D_001F5F28[which]] = id;
    }
}
