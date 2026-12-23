/* RAC5 role
 * Symbol: VID_InitBink__Fv
 * Name: VID_InitBink
 * Kind: recovered
 * Subsystem: Movies / Setup
 * Confidence: high
 * Behavior: Reserves I/O processor memory for the RAD sound driver, starts
 *   the driver, sets its hardware volumes and registers BinkOpenRAD_IOP as the
 *   sound system of Bink. Returns 0 when all steps succeed and 1 otherwise.
 *   The memory is requested twice and only the second block is used.
 * Evidence: The boot symbol table names this address. RAD_IOPMemoryAmount
 *   gives the size, RAD_IOPStartUp receives the block and BinkSetSoundSystem
 *   the opener.
 * Scope: SCUS_976.15, BOOT 0x01E943B0, one placement
 */

/* USA boot 0x01E943B0, 152 bytes. */
extern int bink_iop_addr;
extern unsigned int RAD_IOPMemoryAmount(unsigned int);
extern void *sceSifAllocIopHeap(int);
extern int RAD_IOPStartUp(int, int, int, int);
extern int RAD_IOPHardwareVolumes(int, int, int, int, int);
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
