/* RAC5 role
 * Symbol: func_01EAE848
 * Name: HandleReply
 * Kind: descriptive
 * Subsystem: RAD I/O processor link / Requests
 * Confidence: high
 * Behavior: Handles a reply from the I/O processor at interrupt time.
 *   Command 0 finishes or fails the active read, command 1 finishes the active
 *   open request, command 2 confirms a closed file, command 3 marks the link
 *   as ready, command 4 runs the timers that are due and command 5 fills a
 *   sound buffer. After a file reply it starts the next queued request.
 * Evidence: RAD_IOPStartUp registers it with sceSifAddCmdHandler.
 *   func_01EAE198 starts the next request and func_01EAE698 fills the sound
 *   buffer. RAD_IOPCloseFile waits for D_01FD3D30 and the senders wait for
 *   D_01FD3D2C. That command 4 drives timers is read from its period and time
 *   fields.
 * Scope: SCUS_976.15, BOOT 0x01EAE848, one placement
 */

/* USA boot 0x01EAE848, 868 bytes. RAD_IOPStartUp registers this reply
 * handler, which runs at interrupt time. The words that the main program waits
 * for or changes are volatile.
 */
typedef struct OpenRequest {
    volatile int state;
    int result;
    int size;
    const char *name;
    int field10;
    void (*complete)(struct OpenRequest *request);
    struct OpenRequest *volatile previous;
    struct OpenRequest *volatile next;
} OpenRequest;

typedef struct ReadRequest {
    volatile int state;
    volatile int result;
    int offset;
    unsigned int size;
    unsigned char *destination;
    void *reader;
    int file;
    void (*complete)(struct ReadRequest *request);
    struct ReadRequest *volatile previous;
    struct ReadRequest *volatile next;
} ReadRequest;

typedef struct Timer {
    volatile int state;
    void (*callback)(struct Timer *timer);
    unsigned int period;
    volatile unsigned int last;
    struct Timer *volatile previous;
    struct Timer *volatile next;
} Timer;

struct ReplyPacket {
    unsigned int header[3];
    unsigned int command;
    int result;
    int status;
    unsigned int address;
    int size;
};

extern int D_01EFC164;
extern volatile int D_01EFC168;             /* nonzero while this handler runs */
extern volatile int D_01FD3D24;             /* a request is active */
extern volatile int D_01FD3D28;
extern volatile int D_01FD3D2C;
extern volatile int D_01FD3D30;
extern OpenRequest *volatile D_01FD3E48;
extern ReadRequest *volatile D_01FD3E4C;
extern Timer D_01FD3E50;
extern Timer D_01FD3E68;
extern int D_01FD3E80;                      /* cache page of the active read, or -1 */
extern unsigned int RADTimerRead(void);
extern void SyncDCache(void *begin, void *end);
extern void func_01EAE198(void);
extern void func_01EAE698(unsigned int channel, unsigned int target);

void func_01EAE848(struct ReplyPacket *packet, void *data)
{
    ReadRequest *done;

    D_01EFC168++;
    if (packet->command < 3) {
        switch (packet->command) {
        case 2:
            D_01FD3D30 = 1;
            break;
        case 0:
            D_01FD3D28 = packet->status;
            SyncDCache((void *)packet->address, (void *)(packet->address + 4095));
            D_01FD3D24 = 0;
            if (packet->result) {
                if (D_01FD3E80 == -1 && D_01FD3E4C) {
                    D_01FD3E4C->result += packet->result;
                    if (D_01FD3E4C->result == D_01FD3E4C->size) {
                        done = D_01FD3E4C;
                        D_01FD3E4C = 0;
                        if (done) {
                            if (done->state != 3)
                                done->state = 5;
                            if (done->complete && !D_01EFC164)
                                done->complete(done);
                        }
                    }
                }
            } else {
                done = D_01FD3E4C;
                D_01FD3E4C = 0;
                if (done) {
                    done->state = 4;
                    if (done->complete && !D_01EFC164)
                        done->complete(done);
                }
            }
            func_01EAE198();
            break;
        case 1:
            D_01FD3D28 = packet->address;
            D_01FD3D24 = 0;
            if (D_01FD3E48) {
                if (D_01FD3E48->state != 3)
                    D_01FD3E48->state = packet->result ? 5 : 4;
                D_01FD3E48->result = packet->status;
                D_01FD3E48->size = packet->size;
                if (D_01FD3E48->complete && !D_01EFC164)
                    D_01FD3E48->complete(D_01FD3E48);
                D_01FD3E48 = 0;
            }
            func_01EAE198();
            break;
        }
    } else {
        switch (packet->command) {
        case 3:
            D_01FD3D2C = 1;
            break;
        case 4: {
            unsigned int now = RADTimerRead();
            Timer *next = D_01FD3E50.next;

            while (next != &D_01FD3E68) {
                Timer *timer = next;

                next = next->next;
                while (timer->state == 2 && now - timer->last > timer->period) {
                    timer->last += timer->period;
                    if (timer->callback && !D_01EFC164)
                        timer->callback(timer);
                }
            }
            break;
        }
        case 5:
            func_01EAE698(packet->result, packet->status);
            break;
        }
    }
    D_01EFC168--;
}
