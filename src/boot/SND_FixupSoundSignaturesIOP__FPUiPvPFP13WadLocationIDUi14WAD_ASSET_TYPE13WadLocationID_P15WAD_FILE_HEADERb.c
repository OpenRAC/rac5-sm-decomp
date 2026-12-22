/* RAC5 role
 * Symbol: SND_FixupSoundSignaturesIOP__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADERb
 * Name: SND_FixupSoundSignaturesIOP
 * Kind: recovered
 * Subsystem: Sound / Banks
 * Confidence: high
 * Behavior: Checks the mark of a sound-signature block, optionally loads the
 *   sound bank through the I/O processor and resolves its cross references,
 *   then rewrites each entry through the lookup callback and marks the block
 *   as done. A block that is already done only receives the new load result.
 *   Returns the load result, or 0 without the mark.
 * Evidence: The boot symbol table names this address. snd_BankLoadFromIOP_CB
 *   starts the load and snd_LoadBankCallback receives the address of the
 *   result. The high bit of the entry count is the done mark.
 * Scope: SCUS_976.15, BOOT 0x01E91EB8, one placement
 */

/* USA boot 0x01E91EB8, 348 bytes. The 64-bit callback argument is prepared
 * from the signed address of the result before the load test.
 */
extern void snd_BankLoadFromIOP_CB(int cmd, int callback, long long data);
extern int snd_FlushSoundCommands(void);
extern void DelayThread(int usec);
extern int snd_GetLastLoadError(void);
extern void snd_ResolveBankXREFS(void);
extern unsigned int
SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
    unsigned int id, void *callback);
extern void snd_LoadBankCallback(void); /* 0x01E91EA8 */

unsigned int
SND_FixupSoundSignaturesIOP__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADERb(
    unsigned int *data, void *wad, void *callback, int load_banks) {
    int result;
    long long callback_data;
    unsigned int count;
    unsigned int masked;
    unsigned int i;
    unsigned int k;
    unsigned int fixed;
    unsigned int *entry;

    if (data[0] != 0xAABBCCDDu)
        return 0;
    data++;
    result = 0;
    callback_data = (long long)(int)&result;
    if (load_banks) {
        snd_BankLoadFromIOP_CB((int)wad, (int)snd_LoadBankCallback, callback_data);
        while (snd_FlushSoundCommands())
            DelayThread(5000);
        if (!result)
            snd_GetLastLoadError();
        else
            snd_ResolveBankXREFS();
    }
    count = data[0];
    if ((int)count < 0) {
        masked = count & 0x7FFFFFFFu;
        for (k = 0; k < masked; k++) {
            entry = (unsigned int *)data[k + 1];
            if (entry)
                entry[3] = result;
        }
    } else {
        for (i = 0; i < count; i++) {
            fixed = SND_Fixup__FUiPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADER(
                data[i + 1], callback);
            if (fixed)
                *(unsigned int *)(fixed + 0xC) = result;
            data[i + 1] = fixed;
        }
        data[0] |= 0x80000000u;
    }
    return result;
}
