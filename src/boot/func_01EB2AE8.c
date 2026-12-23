/* RAC5 role
 * Symbol: func_01EB2AE8
 * Name: SetSoundPan
 * Kind: descriptive
 * Subsystem: RAD sound / Track callbacks
 * Confidence: high
 * Behavior: Limits a pan position to 0x10000, stores it in the track and
 *   recomputes the two mixing gains with the current volume.
 * Evidence: The opener at 0x01EB2920 stores it in the slot at offset 0x10.
 *   set_mix_volume receives the mix record of the track, the volume and the
 *   pan.
 * Scope: SCUS_976.15, BOOT 0x01EB2AE8, one placement
 */

/* USA boot 0x01EB2AE8, 60 bytes. */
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

void func_01EB2AE8(BinkSound *sound, int pan)
{
    if (pan > 0x10000)
        pan = 0x10000;
    sound->pan = pan;
    set_mix_volume(&sound->mix, sound->volume, pan);
}
