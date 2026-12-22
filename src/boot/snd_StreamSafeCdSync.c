/* RAC5 role
 * Symbol: snd_StreamSafeCdSync
 * Name: snd_StreamSafeCdSync
 * Kind: recovered
 * Subsystem: Sound / Streaming
 * Confidence: high
 * Behavior: Checks whether the disc drive is idle while sound streaming may use
 *   it. Without streaming, passes the mode to sceCdSync. Otherwise reads the
 *   reply record of the sound driver: mode 1 returns 1 while the drive is
 *   busy, any other mode waits. Returns 0 when it is idle.
 * Evidence: The boot symbol table names this address. InvalidDCache drops the
 *   cached reply before each read and snd_FlushSoundCommands keeps the driver
 *   running while waiting.
 * Scope: SCUS_976.15, BOOT 0x01E95AA8, one placement
 */

/* USA boot 0x01E95AA8, 192 bytes. The reply record is 64 bytes long and is
 * reached from its last byte, the end address of the cache call.
 */
typedef struct {
    unsigned int busy;
    unsigned char rest[60];
} CdStreamReply;

extern unsigned char D_01FEF73F[];
extern int snd_streaming_state;
extern int snd_stop_state;
extern int sceCdSync(int mode);
extern int snd_FlushSoundCommands(void);
extern void InvalidDCache(void *begin, void *end);

int snd_StreamSafeCdSync(int mode)
{
    unsigned char *end;

    if (snd_streaming_state == 0)
        return sceCdSync(mode);
    end = D_01FEF73F;
    InvalidDCache((void *)((unsigned int)end - 63), end);
    snd_stop_state = ((CdStreamReply *)(end - 63))->busy == 0;
    if (snd_stop_state == 1)
        return 0;
    if (mode == 1)
        return 1;
    while (snd_stop_state == 0) {
        snd_FlushSoundCommands();
        InvalidDCache((void *)((unsigned int)D_01FEF73F - 63), end);
        snd_stop_state = ((CdStreamReply *)(D_01FEF73F - 63))->busy == 0;
    }
    return 0;
}
