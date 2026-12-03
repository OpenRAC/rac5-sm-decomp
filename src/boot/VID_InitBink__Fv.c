/* Initialize the IOP sound driver and register its Bink sound opener.
 * The retail sequence requests memory twice and keeps the second result. */
extern int bink_iop_addr;
extern unsigned int RAD_IOPMemoryAmount(unsigned int);
extern void *sceSifAllocIopHeap(int);
extern int RAD_IOPStartUp(int, int, int, int);
extern void RAD_IOPHardwareVolumes(int, int, int, int, int);
typedef struct Bink Bink;
typedef struct BinkSound BinkSound;
typedef int (*BinkOpenSound)(BinkSound *, unsigned int, unsigned int, unsigned int,
                             unsigned int, Bink *);
typedef BinkOpenSound (*BinkSoundSystem)(int);
extern int BinkSetSoundSystem(BinkSoundSystem, int);
extern BinkOpenSound BinkOpenRAD_IOP(int);

int VID_InitBink__Fv(void) {
    bink_iop_addr = (int)sceSifAllocIopHeap(RAD_IOPMemoryAmount(2));
    bink_iop_addr = (int)sceSifAllocIopHeap(RAD_IOPMemoryAmount(2));
    if (RAD_IOPStartUp(1, -1, bink_iop_addr, 2)) {
        RAD_IOPHardwareVolumes(1, 0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF);
        if (!BinkSetSoundSystem(BinkOpenRAD_IOP, 1)) {
            return 0;
        }
    }
    return 1;
}
