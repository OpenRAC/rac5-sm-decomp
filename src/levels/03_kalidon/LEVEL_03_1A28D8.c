/*
 * USA LEVEL_03.REL 0x1A28D8 links exactly for 44 bytes with the pinned GNU EE
 * compiler at -O2 -G0. The following alignment word belongs to the baseline.
 * The class loader passes an unused record pointer to this Mungo callback.
 * Reconcile the existing integer declarations of the sound lookup with its
 * pointer result before integrating this source.
 */

typedef struct WadSoundBlock WadSoundBlock;

extern struct GDE_Sound *func_1282D0(unsigned int signature);
extern WadSoundBlock *D_002216F4;
extern void func_073DB0(void);

void func_1A28D8(void *record)
{
    {
        struct GDE_Sound *resolved_sound = func_1282D0(0x6379F7C4u);
        D_002216F4 = (WadSoundBlock *)resolved_sound;
    }
    func_073DB0();
}
