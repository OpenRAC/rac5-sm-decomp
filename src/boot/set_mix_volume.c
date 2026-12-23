/* RAC5 role
 * Symbol: set_mix_volume
 * Name: set_mix_volume
 * Kind: recovered
 * Subsystem: RAD sound / Mixing
 * Confidence: high
 * Behavior: Sets the two channel gains of a mix record from a volume and a
 *   pan position between 0 and 0x10000. When the current gain, the volume and
 *   the position are all near full scale and centre, it clears flag 8 and
 *   keeps the gains; otherwise it stores the two products scaled for 8-bit or
 *   16-bit samples and sets flag 8.
 * Evidence: The boot symbol table names this address, and init_mix_info
 *   fills the same record, including flag 1 for samples above 8 bits. That
 *   flag 8 means scaling is needed is inferred from the two paths.
 * Scope: SCUS_976.15, BOOT 0x01EBADE8, one placement
 */

/* USA boot 0x01EBADE8, 160 bytes. */
typedef struct {
    unsigned int initial_step;
    unsigned int whole_step;
    unsigned int fraction_even;
    unsigned int fraction;
    unsigned int volume[2];
    unsigned int flags;
} MixInfo;

void set_mix_volume(MixInfo *mix, unsigned int gain, unsigned int position)
{
    unsigned int shift;

    if (mix->volume[0] >= 0x7FFF && gain <= 0x8001 &&
        position >= 0x7FFF && position <= 0x8001) {
        mix->flags &= ~8u;
    } else {
        shift = (mix->flags & 1) ? 11 : 19;
        shift = 31 - shift;
        mix->volume[0] = (gain * (0x10000u - position)) >> shift;
        mix->volume[1] = (gain * position) >> shift;
        mix->flags |= 8;
    }
}
