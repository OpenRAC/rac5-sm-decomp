/* USA boot. With the pinned GNU route, linked 192 of 192 bytes.
   First difference +0x8, 24 differing words.
   Recover the register lifetimes for the cache range and sync mode. */
/* Poll or wait for the CD streaming command, according to the sync mode. */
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
    if (snd_streaming_state != 0) {
        return sceCdSync(mode);
    }
    end = snd_stream_reply_last;
    InvalidDCache((void *)((unsigned int)end - 63), end);
    snd_stop_state = snd_stream_reply.busy == 0;
    if (snd_stop_state == 1) {
        return 0;
    }
    if (mode == 1) {
        return 1;
    }
    while (snd_stop_state == 0) {
        snd_FlushSoundCommands();
        InvalidDCache((void *)((unsigned int)end - 63), end);
        snd_stop_state = snd_stream_reply.busy == 0;
    }
    return 0;
}
