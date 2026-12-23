/* RAC5 role
 * Symbol: func_01EAE698
 * Name: MixSoundBuffer
 * Kind: descriptive
 * Subsystem: RAD I/O processor link / Sound
 * Confidence: high
 * Behavior: Fills the sound buffer of one channel and sends it to the I/O
 *   processor. Calls the callback of every playing record of the channel with
 *   the shared buffer; the first one that writes replaces the contents and the
 *   others add to them. When nothing was written it clears the buffer once.
 *   Then it writes the cache back and starts a transfer of 2048 bytes to the
 *   given address.
 * Evidence: The reply handler at 0x01EAE848 calls it with a channel and a
 *   target address. D_01FD3DC8 and D_01FD3E08 are the ends of the callback
 *   lists used by RAD_IOPUnregisterSoundCallback, and isceSifSetDma starts the
 *   transfer. D_01EFC1B8 remembers that a silent buffer was already cleared.
 * Scope: SCUS_976.15, BOOT 0x01EAE698, one placement
 */

/* USA boot 0x01EAE698, 428 bytes. The reply handler func_01EAE848 calls this
 * body at interrupt time; the state and the links of a record are volatile, as
 * in RAD_IOPUnregisterSoundCallback.
 */
struct SoundCallback {
    int copy;
    short *output;
    unsigned int size;
    volatile int state;
    unsigned int channel;
    int (*callback)(struct SoundCallback *);
    struct SoundCallback *volatile previous;
    struct SoundCallback *volatile next;
};

typedef struct {
    void *source;
    unsigned int target;
    unsigned int size;
    unsigned int mode;
} SifDmaData;

extern int D_01EFC164;
extern int D_01EFC1B8[2];
extern short *D_01EFC1C0[2];
extern struct SoundCallback D_01FD3DC8[2];
extern struct SoundCallback D_01FD3E08[2];
extern void SyncDCache(void *begin, void *end);
extern unsigned int isceSifSetDma(SifDmaData *transfer, int count);
extern void radmemset(void *target, int value, unsigned int bytes);

void func_01EAE698(unsigned int channel, unsigned int target)
{
    SifDmaData transfer;
    struct SoundCallback *callback;
    struct SoundCallback *next;
    int silent = 1;

    next = D_01FD3DC8[channel].next;
    while (next != &D_01FD3E08[channel]) {
        callback = next;
        next = next->next;
        if (callback->state == 2) {
            callback->output = D_01EFC1C0[channel];
            callback->copy = silent;
            callback->size = 2048;
            if (callback->callback && !D_01EFC164) {
                if (callback->callback(callback))
                    silent = 0;
            }
        }
    }
    if (silent) {
        if (D_01EFC1B8[channel] == 0) {
            D_01EFC1B8[channel] = 1;
            radmemset(D_01EFC1C0[channel], 0, 2048);
            SyncDCache(D_01EFC1C0[channel], (char *)D_01EFC1C0[channel] + 2047);
        }
    } else {
        D_01EFC1B8[channel] = 0;
        SyncDCache(D_01EFC1C0[channel], (char *)D_01EFC1C0[channel] + 2047);
    }
    transfer.source = D_01EFC1C0[channel];
    transfer.target = target;
    transfer.size = 2048;
    transfer.mode = 0;
    isceSifSetDma(&transfer, 1);
}
