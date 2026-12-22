/* RAC5 role
 * Symbol: func_1E92D78
 * Name: OnPositionalSoundStarted
 * Kind: descriptive
 * Subsystem: Sound / Positional sounds
 * Confidence: high
 * Behavior: Receives the result of a sound start request for a positional
 *   record. Stores the handle and sets state 3. Without a handle the record is
 *   reset. Otherwise a record that was in state 6, or that has field1C set,
 *   gets a flag for a later step.
 * Evidence: SND_PlayPositionalSound__FP14SND_PositionalUi registers this
 *   address with snd_PlaySoundVolPanPMPB_CB. The dispatcher passes a 32-bit
 *   result and a 64-bit payload that carries the record pointer.
 * Scope: SCUS_976.15, BOOT 0x01E92D78, one placement
 */

/* USA boot 0x01E92D78, 108 bytes. The payload is a long because the dispatcher
 * supplies 64 bits; it is narrowed to a pointer here.
 */
typedef struct SND_Positional {
    int state;
    char _pad04[0x04];
    int result;
    char _pad0C[0x10];
    unsigned char field1C;
    unsigned char field1D;
    unsigned char field1E;
    unsigned char field1F;
    char _pad20[0x38];
} SND_Positional;

extern void func_1E92AB0(SND_Positional *sound);

void func_1E92D78(int result, long data)
{
    SND_Positional *sound = (SND_Positional *)(unsigned int)data;
    int previous;

    if (sound != 0) {
        previous = sound->state;
        sound->state = 3;
        sound->result = result;
        if (result == 0) {
            func_1E92AB0(sound);
        } else if (previous == 6) {
            sound->field1E = 1;
        } else if (sound->field1C != 0) {
            sound->field1D = 1;
        }
    }
}
