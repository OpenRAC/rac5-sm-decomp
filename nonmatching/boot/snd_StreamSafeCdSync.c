/* USA boot snd_StreamSafeCdSync, 192 body bytes.
 * Wait for or poll the CD streaming command depending on the sync mode, and
 * fall back to sceCdSync when streaming is off. Measured 10 December 2026:
 * all 192 body bytes are exact after an isolated SN link under pinned
 * -O2 -G0 with the GNU assembler. The busy flag is read through the reply
 * record that ends at the cached end address. Rebuilt tools; unaccepted
 * witness.
 */
typedef struct {
    volatile unsigned int busy;
    unsigned char rest[60];
} CdStreamReply;

extern CdStreamReply snd_stream_reply;
extern unsigned char snd_stream_reply_last[];
extern int snd_streaming_state;
extern int snd_stop_state;
extern int sceCdSync(int mode);
extern int snd_FlushSoundCommands(void);
extern void InvalidDCache(void *begin, void *end);

int snd_StreamSafeCdSync(int mode) {
    unsigned char *end;
    if (snd_streaming_state == 0) {
        return sceCdSync(mode);
    }
    end = snd_stream_reply_last;
    InvalidDCache((void *)((unsigned int)end - 63), end);
    snd_stop_state = ((CdStreamReply *)(end - 63))->busy == 0;
    if (snd_stop_state == 1) {
        return 0;
    }
    if (mode == 1) {
        return 1;
    }
    while (snd_stop_state == 0) {
        snd_FlushSoundCommands();
        InvalidDCache((void *)((unsigned int)snd_stream_reply_last - 63), end);
        snd_stop_state = ((CdStreamReply *)(snd_stream_reply_last - 63))->busy == 0;
    }
    return 0;
}
