/* USA boot RAD_IOPUnregisterSoundCallback (408 body bytes).
 * Isolated gnu-ee-trial link gives 388 bytes and 85 differing words.
 * The first differing word starts at byte 8.
 * Recover the list-head field base and the packet address reload in the retry loop.
 */
struct RadSoundCallback {
    int fields00[3];
    volatile int state;
    unsigned int channel;
    int (*callback)(struct RadSoundCallback *);
    struct RadSoundCallback *prev;
    struct RadSoundCallback *next;
};

struct RadSoundPacket {
    unsigned int header[3];
    int command;
    unsigned int channel;
    int enabled;
    int handle;
};

extern int D_01EFC160;
extern volatile int D_01EFC168;
extern struct RadSoundPacket D_01FD3B80;
extern int D_01FD3D20;
extern volatile int D_01FD3D2C;
extern struct RadSoundCallback D_01FD3DC8[];
extern struct RadSoundCallback D_01FD3E08[];
extern int DIntr(void);
extern int EIntr(void);
extern int sceSifSendCmd(int, int, int, int, int, int);
extern int isceSifSendCmd(int, int, int, int, int, int);

int RAD_IOPUnregisterSoundCallback(struct RadSoundCallback *callback)
{
    int interrupt_state;
    int is_empty;
    unsigned int channel;

    if (!D_01EFC160 || !callback || (callback->state != 1 && callback->state != 2))
        return 0;

    interrupt_state = DIntr();
    callback->state = 0;
    channel = callback->channel;
    callback->prev->next = callback->next;
    callback->next->prev = callback->prev;
    is_empty = D_01FD3DC8[channel].next == &D_01FD3E08[channel];
    if (interrupt_state)
        EIntr();

    if (is_empty) {
        struct RadSoundPacket *packet = &D_01FD3B80;

        do {
            int (*send)(int, int, int, int, int, int);

            channel = callback->channel;
            while (!D_01FD3D2C)
                ;
            packet->channel = channel;
            packet->command = 4;
            packet->enabled = 0;
            packet->handle = 0;
            send = D_01EFC168 ? isceSifSendCmd : sceSifSendCmd;
            if (send(D_01FD3D20, (int)packet, sizeof(*packet), 0, 0, 0))
                break;
        } while (1);
    }
    return 1;
}
