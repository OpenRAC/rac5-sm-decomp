/* RAC5 role
 * Symbol: func_01EB2AA8
 * Name: SoundUnlockStub
 * Kind: descriptive
 * Subsystem: RAD sound / Track callbacks
 * Confidence: high
 * Behavior: Accepts the end of a buffer fill without doing anything. Always
 *   returns 0.
 * Evidence: The opener at 0x01EB2920 stores it in the third callback slot of
 *   a track, which the Bink player calls with the number of bytes that it
 *   wrote.
 * Scope: SCUS_976.15, BOOT 0x01EB2AA8, one placement
 */

/* USA boot 0x01EB2AA8, 8 bytes. */
typedef struct BinkSound BinkSound;

int func_01EB2AA8(BinkSound *sound, unsigned int filled)
{
    return 0;
}
