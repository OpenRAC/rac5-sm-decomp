/* USA boot RAD_IOPRegisterSoundCallback (444 body bytes).
 * Isolated gnu-ee-trial link gives 424 bytes and 91 differing words.
 * The first differing word starts at byte 8.
 * Recover the head-pointer reloads across list mutation and readiness retries.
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
extern int D_01FD4108[];
extern int DIntr(void);
extern int EIntr(void);
extern int sceSifSendCmd(int, int, int, int, int, int);
extern int isceSifSendCmd(int, int, int, int, int, int);

int RAD_IOPRegisterSoundCallback(struct RadSoundCallback *callback)
{
    unsigned int channel;
    int interrupt_state;
    int was_empty;
    struct RadSoundCallback *head;

    if (!D_01EFC160 || !callback->callback || !D_01FD4108[callback->channel])
        return 0;

    interrupt_state = DIntr();
    channel = callback->channel;
    head = &D_01FD3DC8[channel];
    was_empty = head->next == &D_01FD3E08[channel];
    callback->state = 1;
    callback->next = head->next;
    head->next = callback;
    callback->next->prev = callback;
    callback->prev = head;
    if (interrupt_state)
        EIntr();

    if (was_empty) {
        struct RadSoundPacket *packet = &D_01FD3B80;

        do {
            int (*send)(int, int, int, int, int, int);
            int handle;

            channel = callback->channel;
            handle = D_01FD4108[channel];
            while (!D_01FD3D2C)
                ;
            packet->channel = channel;
            packet->handle = handle;
            packet->command = 4;
            packet->enabled = 1;
            send = D_01EFC168 ? isceSifSendCmd : sceSifSendCmd;
            if (send(D_01FD3D20, (int)packet, sizeof(*packet), 0, 0, 0))
                break;
        } while (1);
    }
    return 1;
}
