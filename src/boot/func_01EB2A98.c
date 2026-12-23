/* RAC5 role
 * Symbol: func_01EB2A98
 * Name: SoundReadyStub
 * Kind: descriptive
 * Subsystem: RAD sound / Track callbacks
 * Confidence: high
 * Behavior: Reports that a sound track is not ready for more data. Always
 *   returns 0 and does not look at the track.
 * Evidence: The opener at 0x01EB2920 stores it in the first callback slot of
 *   a track, the one that the Bink player polls while it fills buffers. A
 *   track of this driver is marked as fed by the mixer, so the slot is not
 *   used for data.
 * Scope: SCUS_976.15, BOOT 0x01EB2A98, one placement
 */

/* USA boot 0x01EB2A98, 8 bytes. */
typedef struct BinkSound BinkSound;

int func_01EB2A98(BinkSound *sound)
{
    return 0;
}
