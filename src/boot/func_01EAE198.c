/* RAC5 role
 * Symbol: func_01EAE198
 * Name: StartNextFileRequest
 * Kind: descriptive
 * Subsystem: RAD I/O processor link / File requests
 * Confidence: high
 * Behavior: Starts the next waiting request for the I/O processor when none
 *   is active. Open requests go first. A read request is first served from the
 *   cache pages that already hold its data; a finished one calls its
 *   completion function and the search starts again. The missing page is then
 *   requested, straight into the destination when the read covers a whole
 *   aligned page, otherwise into the least recently used cache page.
 * Evidence: The queues start at D_01FD3D38 and D_01FD3D78, and the pages are
 *   D_01FD3E88 with their numbers in D_01FD3EC8 and last uses in D_01FD3F08.
 *   sceSifSendCmd sends the packet, or isceSifSendCmd while the reply handler
 *   runs. The original name is unknown.
 * Scope: SCUS_976.15, BOOT 0x01EAE198, one placement
 */

/* USA boot 0x01EAE198, 1276 bytes. The reply handler func_01EAE848 runs at
 * interrupt time. It ends the active requests and starts the next ones, which
 * changes the states, the links and the queue words; these are volatile.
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

struct ReadPacket {
    unsigned int header[3];
    int command;
    int file;
    void *destination;
    void *buffer;
    int page;
};

extern int D_01EFC164;
extern volatile int D_01EFC168;             /* nonzero while the reply handler runs */
extern int D_01EFC170[16];                  /* file of each cache page */
extern unsigned int D_01EFC1B0;             /* counts the uses of the cache */
extern int D_01EFC1C8;
extern unsigned int D_01FD3D20;
extern volatile int D_01FD3D24;             /* a request is active */
extern volatile int D_01FD3D2C;
extern OpenRequest D_01FD3D38;
extern OpenRequest D_01FD3D58;
extern ReadRequest D_01FD3D78;
extern ReadRequest D_01FD3DA0;
extern OpenRequest *volatile D_01FD3E48;
extern ReadRequest *volatile D_01FD3E4C;
extern int D_01FD3E80;                      /* cache page of the active read, or -1 */
extern unsigned int D_01FD3E84;             /* number of cache pages */
extern unsigned char *D_01FD3E88[16];
extern int D_01FD3EC8[16];                  /* page number held by each cache page */
extern unsigned int D_01FD3F08[16];         /* last use of each cache page */
extern struct ReadPacket D_01FD3F80;
extern void *D_01FD4100;
extern int DIntr(void);
extern int EIntr(void);
extern int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);
extern int isceSifSendCmd(unsigned int, void *, int, void *, void *, int);
extern void radmemcpy(void *target, const void *source, unsigned int bytes);
extern int func_01EAE080(const char *name);

static __inline__ int SendRead(int file, void *destination, int page)
{
    while (D_01FD3D2C == 0)
        ;
    D_01FD3F80.command = 0;
    D_01FD3F80.file = file;
    D_01FD3F80.destination = destination;
    D_01FD3F80.buffer = D_01FD4100;
    D_01FD3F80.page = page;
    return (D_01EFC168 ? isceSifSendCmd : sceSifSendCmd)(D_01FD3D20, &D_01FD3F80, sizeof(D_01FD3F80), 0, 0, 0);
}

void func_01EAE198(void)
{
    ReadRequest *done;
    unsigned char *destination;
    unsigned char *target;
    unsigned int left;
    unsigned int sector;
    unsigned int offset;
    unsigned int oldest;
    unsigned int count;
    unsigned int i;
    int page;
    int enabled;

restart:
    if (D_01EFC164)
        return;
    enabled = DIntr();
    if (D_01FD3D24)
        goto leave;
    if (D_01FD3D38.next != &D_01FD3D58) {
        D_01FD3D24 = 1;
        D_01FD3E48 = D_01FD3D38.next;
        D_01FD3E48->state = 2;
        D_01FD3D38.next = D_01FD3D38.next->next;
        D_01FD3D38.next->previous = &D_01FD3D38;
        if (enabled)
            EIntr();
        if (!func_01EAE080(D_01FD3E48->name))
            goto restart;
        return;
    }
    if (D_01FD3E4C) {
        if (D_01FD3E4C->state == 3) {
            done = D_01FD3E4C;
            D_01FD3E4C = 0;
            if (enabled)
                EIntr();
            if (done->complete && !D_01EFC164)
                done->complete(done);
            goto restart;
        }
    } else {
        if (D_01FD3D78.next == &D_01FD3DA0)
            goto leave;
        D_01FD3E4C = D_01FD3D78.next;
        D_01FD3E4C->state = 2;
        D_01FD3D78.next = D_01FD3D78.next->next;
        D_01FD3D78.next->previous = &D_01FD3D78;
    }

    destination = D_01FD3E4C->destination + D_01FD3E4C->result;
    left = D_01FD3E4C->size - D_01FD3E4C->result;
    sector = D_01FD3E4C->file < (int)0x81000000 ? D_01FD3E4C->file - (int)0x80000000 : 0;
    offset = D_01FD3E4C->offset + D_01FD3E4C->result;
    page = (((unsigned long)sector << 11) + offset) >> 12;
    offset = ((sector << 11) + offset) & 0xFFF;

    oldest = 0;
    for (i = 0; i < D_01FD3E84; i++) {
        if (D_01EFC170[i] == D_01FD3E4C->file) {
            if (D_01FD3EC8[i] == page) {
                count = 4096 - offset;
                if (count >= left) {
                    radmemcpy(destination, D_01FD3E88[i] + offset, left);
                    D_01FD3E4C->result += left;
                    done = D_01FD3E4C;
                    D_01FD3E4C = 0;
                    if (enabled)
                        EIntr();
                    if (done->state != 3)
                        done->state = 5;
                    if (done->complete && !D_01EFC164) {
                        D_01EFC1C8++;
                        done->complete(done);
                        D_01EFC1C8--;
                    }
                    goto restart;
                }
                radmemcpy(destination, D_01FD3E88[i] + offset, count);
                destination += count;
                left -= count;
                page++;
                D_01FD3E4C->result += count;
                offset = 0;
            }
            oldest = i;
            break;
        }
        if (D_01FD3F08[i] < D_01FD3F08[oldest])
            oldest = i;
    }

    D_01FD3D24 = 1;
    if (left < 4096 || ((unsigned int)destination & 63) || offset) {
        D_01EFC1B0++;
        D_01FD3F08[oldest] = D_01EFC1B0;
        D_01FD3EC8[oldest] = page;
        D_01EFC170[oldest] = D_01FD3E4C->file;
        D_01FD3E80 = oldest;
        target = D_01FD3E88[oldest];
    } else {
        D_01FD3E80 = -1;
        target = destination;
    }
    if (enabled)
        EIntr();
    if (!SendRead(D_01FD3E4C->file, target, page))
        goto restart;
    return;

leave:
    if (enabled)
        EIntr();
}
