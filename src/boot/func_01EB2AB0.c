/* RAC5 role
 * Symbol: func_01EB2AB0
 * Name: SetSoundVolume
 * Kind: descriptive
 * Subsystem: RAD sound / Track callbacks
 * Confidence: high
 * Behavior: Limits a volume to 0xFFFF, stores it in the track and recomputes
 *   the two mixing gains with the current pan position.
 * Evidence: The opener at 0x01EB2920 stores it in the slot at offset 0x0C,
 *   which BinkSetVolume calls. set_mix_volume receives the mix record of the
 *   track, the volume and the pan.
 * Scope: SCUS_976.15, BOOT 0x01EB2AB0, one placement
 */

/* USA boot 0x01EB2AB0, 56 bytes. */
typedef struct {
    unsigned int initial_step;
    unsigned int whole_step;
    unsigned int fraction_even;
    unsigned int fraction;
    unsigned int volume[2];
    unsigned int flags;
} MixInfo;

typedef struct {
    unsigned char fields00[0x7C];
    int volume;
    int pan;
    unsigned char fields84[8];
    MixInfo mix;
} BinkSound;

extern void set_mix_volume(MixInfo *mix, unsigned int gain, unsigned int position);

void func_01EB2AB0(BinkSound *sound, int volume)
{
    if (volume > 0xFFFF)
        volume = 0xFFFF;
    sound->volume = volume;
    set_mix_volume(&sound->mix, volume, sound->pan);
}
