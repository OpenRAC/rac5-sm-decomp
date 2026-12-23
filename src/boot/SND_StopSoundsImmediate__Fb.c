/* RAC5 role
 * Symbol: SND_StopSoundsImmediate__Fb
 * Name: SND_StopSoundsImmediate
 * Kind: recovered
 * Subsystem: Sound / Positional sounds
 * Confidence: high
 * Behavior: Stops every sound and waits until the driver has let go of all
 *   of them. Sends the queued commands first, then scans the 64 positional
 *   records: a starting record (state 2) is released once 120 such records
 *   have been counted, and for a playing or stopping record (states 3 and 6)
 *   the driver is asked whether its sound still plays. Ends with 30 more
 *   rounds of sending and waiting. The argument is not read.
 * Evidence: The boot symbol table names this address. snd_StopAllSounds
 *   stops the sounds, func_1E92AB0 releases a record and func_1E92DE8 is the
 *   callback that receives the answer and the record. The meaning of the
 *   states follows from this use.
 * Scope: SCUS_976.15, BOOT 0x01E915A0, one placement
 */

/* USA boot 0x01E915A0, 356 bytes. */
typedef struct SND_Positional {
    int state;
    unsigned int unknown04;
    unsigned int soundID;
    unsigned int unknown0C;
    unsigned char unknown10[0x0F];
    unsigned char checkPending;
    unsigned char unknown20[0x38];
} SND_Positional;

extern SND_Positional gSounds[];
extern void DelayThread(unsigned int micros);
extern int snd_FlushSoundCommands(void);
extern void snd_StopAllSounds(void);
extern void func_1E92AB0(SND_Positional *sound);
extern void snd_SoundIsStillPlaying_CB(int sound, int callback_address, long callback_data);
extern void func_1E92DE8(int result, long callback_data);

void SND_StopSoundsImmediate__Fb(int unused) {
    SND_Positional *sound;
    unsigned int playingCount = 0;
    int found = 1;
    int i;

    (void)unused;
    while (snd_FlushSoundCommands()) {
        DelayThread(5000);
    }
    snd_StopAllSounds();

    while (snd_FlushSoundCommands() || found) {
        found = 0;
        for (i = 0; i < 64; i++) {
            sound = &gSounds[i];
            if (sound->state == 2) {
                playingCount++;
                if (playingCount < 120) {
                    found = 1;
                } else {
                    func_1E92AB0(sound);
                }
            } else if (sound->state == 6 || sound->state == 3) {
                found = 1;
                if (sound->soundID != 0xFFFFFFFFu) {
                    sound->checkPending = 1;
                    snd_SoundIsStillPlaying_CB((int)sound->soundID,
                                              (int)func_1E92DE8, (int)sound);
                }
            }
        }
        DelayThread(5000);
    }

    for (i = 29; i >= 0; i--) {
        snd_FlushSoundCommands();
        DelayThread(5000);
    }
}
