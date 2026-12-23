/* RAC5 role
 * Symbol: SND_FixupSoundSignatures__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER
 * Name: SND_FixupSoundSignatures
 * Kind: recovered
 * Subsystem: Sound / Banks
 * Confidence: high
 * Behavior: Checks the mark of a sound signature block, loads its sound bank
 *   from main memory and resolves the cross references of the bank. Then it
 *   rewrites each entry through the lookup callback, stores the bank in each
 *   sound found and marks the block as done. Returns the bank, or 0 without
 *   the mark or for a block that is already done.
 * Evidence: The boot symbol table names this address. snd_BankLoadFromEE_CB
 *   starts the load and func_01E91EA8 stores the loaded bank in the result
 *   variable. The high bit of the entry count is the done mark.
 * Scope: SCUS_976.15, BOOT 0x01E92018, one placement
 */

/* USA boot 0x01E92018, 276 bytes. */
extern void snd_BankLoadFromEE_CB(void *wad, void *callback, int *result);
extern int snd_FlushSoundCommands(void);
extern void DelayThread(int usec);
extern int snd_GetLastLoadError(void);
extern void snd_ResolveBankXREFS(void);
typedef void *(*WadLookup)(int *, unsigned int, int, int);
extern void *SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(unsigned int id, WadLookup find);
extern void func_01E91EA8(int bank, long data);

unsigned int
SND_FixupSoundSignatures__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
    unsigned int *data, void *wad, void *callback) {
    int result;
    unsigned int count;
    unsigned int i;
    unsigned int fixed;

    if (data[0] != 0xAABBCCDDu)
        return 0;
    data++;
    if ((int)data[0] < 0)
        return 0;
    result = 0;
    snd_BankLoadFromEE_CB(wad, (void *)func_01E91EA8, &result);
    while (snd_FlushSoundCommands())
        DelayThread(5000);
    if (!result)
        snd_GetLastLoadError();
    else
        snd_ResolveBankXREFS();
    count = data[0];
    for (i = 0; i < count; i++) {
            fixed = (unsigned int)SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
                data[i + 1], (WadLookup)callback);
            if (fixed)
                *(unsigned int *)(fixed + 0xC) = result;
        data[i + 1] = fixed;
    }
    data[0] |= 0x80000000u;
    return result;
}
