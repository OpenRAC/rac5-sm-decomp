/* Initialize IOP VAG streaming once and remember the returned state. */
extern int snd_streaming_state;
extern int snd_cd_pending;
extern int snd_FlushSoundCommands(void);
extern int snd_StreamSafeCdSync(int mode);
extern int snd_SendIOPCommandAndWait(unsigned int command, int size, const void *data);

int snd_InitVAGStreamingEx(int streams, int buffer_size, int flags, int buffer_index) {
    int request[4];
    if (snd_streaming_state == 1) {
        return 0;
    }
    if (snd_cd_pending) {
        while (snd_FlushSoundCommands()) {
        }
    }
    snd_StreamSafeCdSync(0);
    request[0] = streams;
    request[1] = buffer_size;
    request[2] = flags;
    request[3] = buffer_index;
    return snd_streaming_state = snd_SendIOPCommandAndWait(0x2A, sizeof(request), request);
}
