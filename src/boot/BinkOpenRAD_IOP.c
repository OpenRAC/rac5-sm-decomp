/* RAC5 role
 * Symbol: BinkOpenRAD_IOP
 * Name: BinkOpenRAD_IOP
 * Kind: recovered
 * Subsystem: RAD sound / Track callbacks
 * Confidence: high
 * Behavior: Opens the sound driver of the I/O processor for Bink: keeps the
 *   channel that the caller gives and returns the function that opens a sound
 *   track.
 * Evidence: The boot symbol table names this address. func_01EB2920 is the
 *   returned function and reads rac5_bink_open_handle as the channel of its
 *   mixer callback. VID_InitBink__Fv hands this address to BinkSetSoundSystem.
 * Scope: SCUS_976.15, BOOT 0x01EB27C8, one placement
 */

/* USA boot 0x01EB27C8, 20 bytes. */
extern int rac5_bink_open_handle;          /* 0x01FD4160 */
typedef struct Bink Bink;
typedef struct BinkSound BinkSound;
typedef int (*BinkOpenSound)(BinkSound *, unsigned int, unsigned int, unsigned int,
                             unsigned int, Bink *);
extern int func_01EB2920(BinkSound *, unsigned int, unsigned int,
                               unsigned int, unsigned int, Bink *);

BinkOpenSound BinkOpenRAD_IOP(int handle) {
    rac5_bink_open_handle = handle;
    return func_01EB2920;
}
