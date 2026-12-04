/*
 * USA boot SCUS_976.15, 0x01ED8E00..0x01ED8E68.
 * Reconstructed from the retail boot and its InitExecPS2 call site.
 * The named OSD calls each take the address of a 32-bit configuration word.
 * Ask for field value 1 in bits 13 through 15, read it back, then restore
 * the original word. A zero field after the probe requests the patch.
 *
 * SDK 991111, -O2 -G0, pinned GNU as and SN ld: 104/104 bytes, no
 * difference. Preserve the PatchIsNeeded binding for complete boot review.
 */
extern void GetOsdConfigParam(int *config);
extern void SetOsdConfigParam(int *config);

typedef char OsdConfigWordIs32Bits[sizeof(int) == 4 ? 1 : -1];

int func_01ED8E00(void)
{
    int original;
    int probe;

    GetOsdConfigParam(&original);
    probe = (original & ~0xE000) | 0x2000;
    SetOsdConfigParam(&probe);
    GetOsdConfigParam(&probe);
    SetOsdConfigParam(&original);
    return (((unsigned int)probe >> 13) & 7) == 0;
}
