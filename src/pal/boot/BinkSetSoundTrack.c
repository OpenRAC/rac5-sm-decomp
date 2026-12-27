/* RAC5 role
 * Symbol: BinkSetSoundTrack
 * Name: BinkSetSoundTrack
 * Kind: recovered
 * Subsystem: Video / Audio
 * Confidence: high
 * Behavior: Clamps the track count to eight and copies that many track IDs.
 * Evidence: The PAL boot symbol table names this function. BinkOpen
 *   reads the count and IDs to select sound tracks.
 * Scope: SCES_550.19, BOOT 0x01EA7088, one placement
 */

extern unsigned int D_01EFAF98;
extern int D_01EFAFA0[];

void BinkSetSoundTrack(unsigned int count, const int *tracks)
{
    unsigned int i;

    if (count > 8)
        count = 8;
    D_01EFAF98 = count;
    for (i = 0; i < count; ++i)
        D_01EFAFA0[i] = tracks[i];
}
