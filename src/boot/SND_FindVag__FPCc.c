/* USA boot SND_FindVag__FPCc at 0x01E92190.
 * Based on Linkinito's retained reconstruction. The search uses the unsigned
 * signature at +0 of each 12-byte entry. ATRAC playback splits the byte
 * offset at +8 into a sector increment and an in-sector offset.
 * The search returns -1 for a missing table or signature. With a present
 * table it tests the final probe even when the entry count is zero.
 * Pinned GNU -O2 -G0 and SN link reproduce the entire 228-byte body. One
 * alignment word follows it.
 */
typedef struct {
    unsigned int signature;
    unsigned int unknown04;
    unsigned int byteOffset;
} VAG_WAD_ENTRY;

extern VAG_WAD_ENTRY *g_VagWadEntries;
extern int g_VagWadEntryCount;
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);

int SND_FindVag__FPCc(const char *name) {
    unsigned int signature;
    int low;
    int high;
    int middle;

    if (g_VagWadEntries != 0) {
        signature = SIG_CalcCaseInsensitiveSignature__FPCc(name);
        low = 0;
        high = g_VagWadEntryCount;
        middle = high >> 1;
        while (low != high && g_VagWadEntries[middle].signature != signature) {
            if (g_VagWadEntries[middle].signature < signature) {
                low = (low == middle) ? high : middle;
            } else {
                high = (high == middle) ? low : middle;
            }
            middle = (low + high) >> 1;
        }
        return g_VagWadEntries[middle].signature == signature ? middle : -1;
    }
    return -1;
}
