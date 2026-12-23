/* RAC5 role
 * Symbol: func_01EB2B28
 * Name: SetSoundPlaying
 * Kind: descriptive
 * Subsystem: RAD sound / Track callbacks
 * Confidence: high
 * Behavior: Stores the on or off state of a sound track and returns it.
 * Evidence: The opener at 0x01EB2920 stores it in the slot at offset 0x18,
 *   which BinkSetSoundOnOff calls. The mixer only reads tracks whose word at
 *   offset 0x64 is set.
 * Scope: SCUS_976.15, BOOT 0x01EB2B28, one placement
 */

/* USA boot 0x01EB2B28, 12 bytes. */
typedef struct {
    unsigned char fields00[0x64];
    int playing;
} BinkSound;

int func_01EB2B28(BinkSound *sound, int on)
{
    sound->playing = on;
    return sound->playing;
}
