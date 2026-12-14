/* USA SCUS_976.15 boot:
 * SND_FixupSoundSignaturesIOP__FPUiPvPFP13WadLocationIDUi14WAD_ASSET_TYPE13WadLocationID_P15WAD_FILE_HEADERb,
 * 0x01E91EB8. Observed body: 348 bytes, followed by one zero alignment word.
 * On 14 December 2026 the rebuilt default GNU EE compiler (-O2 -G0)
 * and GNU assembler reproduced all 348 bytes at the retail address
 * after an isolated SN link. Pending maintainer review and qualification.
 * The bank loader takes two 32-bit arguments and a 64-bit callback
 * payload. Prepare the payload from the signed EE address of the result
 * before testing load_banks. Passing the same conversion directly in the
 * call leaves four words different around the branch.
 * Checks the 0xAABBCCDD mark of a sound-signature block, optionally loads
 * the sound banks through the IOP and resolves their cross references,
 * then rewrites each entry through the caller's lookup callback (or only
 * stamps the load result on entries an earlier pass rewrote) and marks the
 * block done. Returns the load result.
 */
extern void snd_BankLoadFromIOP_CB(int cmd, int callback, long long data);
extern int snd_FlushSoundCommands(void);
extern void DelayThread(int usec);
extern void snd_GetLastLoadError(void);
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
