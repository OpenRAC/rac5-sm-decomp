/* RAC5 role
 * Symbol: func_01EB2B38
 * Name: SetSoundPaused
 * Kind: descriptive
 * Subsystem: RAD sound / Track callbacks
 * Confidence: high
 * Behavior: Stores the pause state of a sound track and returns it.
 * Evidence: The opener at 0x01EB2920 stores it in the slot at offset 0x14,
 *   which BinkPause calls for each track. The mixer skips tracks whose word at
 *   offset 0x88 is set.
 * Scope: SCUS_976.15, BOOT 0x01EB2B38, one placement
 */

/* USA boot 0x01EB2B38, 12 bytes. */
typedef struct {
    unsigned char fields00[0x88];
    int paused;
} BinkSound;

int func_01EB2B38(BinkSound *sound, int pause)
{
    sound->paused = pause;
    return sound->paused;
}
