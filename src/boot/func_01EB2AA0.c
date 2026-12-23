/* RAC5 role
 * Symbol: func_01EB2AA0
 * Name: SoundLockStub
 * Kind: descriptive
 * Subsystem: RAD sound / Track callbacks
 * Confidence: high
 * Behavior: Refuses to hand out a sound buffer. Always returns 0 and leaves
 *   both output values alone.
 * Evidence: The opener at 0x01EB2920 stores it in the second callback slot
 *   of a track, which the Bink player calls with the address of a buffer
 *   pointer and a size. The mixer of this driver reads the track ring itself.
 * Scope: SCUS_976.15, BOOT 0x01EB2AA0, one placement
 */

/* USA boot 0x01EB2AA0, 8 bytes. */
typedef struct BinkSound BinkSound;

int func_01EB2AA0(BinkSound *sound, unsigned char **buffer, unsigned int *size)
{
    return 0;
}
