/* RAC5 role
 * Symbol: func_1E92E60
 * Name: OnStreamPlayingChecked
 * Kind: descriptive
 * Subsystem: Sound / Streamed music
 * Confidence: high
 * Behavior: Receives the answer to a still-playing query for a streamed-music
 *   instance. When the stream has ended, clears the playing word and three
 *   flag bytes. Clears the pending-query word in every case.
 * Evidence: The address is registered with snd_SoundIsStillPlaying_CB. The
 *   dispatcher passes a 32-bit result and a 64-bit payload that carries the
 *   instance pointer.
 * Scope: SCUS_976.15, BOOT 0x01E92E60, one placement
 */

/* USA boot 0x01E92E60, 52 bytes. The payload is a long because the dispatcher
 * supplies 64 bits; it is narrowed to a pointer here.
 */
typedef struct {
    char _pad00[0x70];
    int playing;
    int field74;
    unsigned char field78;
    unsigned char field79;
    unsigned char field7A;
    unsigned char field7B;
} ATRACInstance;

void func_1E92E60(int result, long data)
{
    ATRACInstance *instance = (ATRACInstance *)(unsigned int)data;

    if (instance != 0) {
        if (result == 0) {
            instance->playing = 0;
            instance->field7A = 0;
            instance->field79 = 0;
            instance->field78 = 0;
        }
        instance->field74 = 0;
    }
}
