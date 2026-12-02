/* USA boot, measured December 2026 with pinned and pinned.
 * Linked text is 1204 of 1276 bytes. 318 words differ, first byte +0x0.
 * Retry with the scheduler's queue transitions and the SIF completion path
 * traced together. The size and saved-register frame still differ.
 */

typedef struct OpenRequest OpenRequest;
typedef struct ReadRequest ReadRequest;

struct OpenRequest {
    int state;
    int result;
    int field_08;
    const char *path;
    unsigned int field_10;
    void (*complete)(OpenRequest *);
    OpenRequest *prev;
    OpenRequest *next;
};

struct ReadRequest {
    int state;
    unsigned int transferred;
    unsigned int offset;
    unsigned int length;
    unsigned char *destination;
    unsigned int field_14;
    int file;
    void (*complete)(ReadRequest *);
    ReadRequest *prev;
    ReadRequest *next;
};

typedef struct {
    unsigned int header[3];
    unsigned int operation;
    int file;
    unsigned char *destination;
    unsigned int iop_buffer;
    int page;
} ReadPacket;

typedef int (*SendCommand)(int command, int packet, int packet_size,
                           int source, int destination, int size);

extern OpenRequest D_01FD3D38, D_01FD3D58;
extern ReadRequest D_01FD3D78, D_01FD3DA0;
extern OpenRequest *D_01FD3E48;
extern ReadRequest *D_01FD3E4C;
extern int D_01EFC164;
extern int D_01EFC168;
extern int D_01FD3D20;
extern int D_01FD3D24;
extern volatile unsigned int D_01FD3D2C;
extern unsigned int D_01FD4100;
extern ReadPacket D_01FD3F80;
extern int D_01FD3E80;
extern unsigned int D_01FD3E84;
extern unsigned char *D_01FD3E88[16];
extern int D_01FD3EC8[16];
extern unsigned int D_01FD3F08[16];
extern int D_01EFC170[16];
extern unsigned int D_01EFC1B0;
extern int D_01EFC1C8;

extern int DIntr(void);
extern int EIntr(void);
extern int sceSifSendCmd(int, int, int, int, int, int);
extern int isceSifSendCmd(int, int, int, int, int, int);
extern int func_01EAE080(const char *path);
extern void radmemcpy(void *destination, const void *source, unsigned int size);

void func_01EAE198(void)
{
    while (D_01EFC164 == 0) {
        int restore_interrupts = DIntr();
        unsigned int sector_offset, left, slot, i;
        unsigned char *destination;
        unsigned long long position;
        unsigned int file_sector;
        int page;
        int file;
        ReadRequest *read;
        SendCommand send;

        if (D_01FD3D24)
            goto restore_and_return;

        if (D_01FD3D38.next != &D_01FD3D58) {
            D_01FD3D24 = 1;
            D_01FD3E48 = D_01FD3D38.next;
            D_01FD3E48->state = 2;
            D_01FD3D38.next = D_01FD3D38.next->next;
            D_01FD3D38.next->prev = &D_01FD3D38;
            if (restore_interrupts)
                EIntr();
            if (func_01EAE080(D_01FD3E48->path))
                return;
            continue;
        }

        if (D_01FD3E4C == 0) {
            if (D_01FD3D78.next == &D_01FD3DA0)
                goto restore_and_return;
            D_01FD3E4C = D_01FD3D78.next;
            D_01FD3E4C->state = 2;
            D_01FD3D78.next = D_01FD3D78.next->next;
            D_01FD3D78.next->prev = &D_01FD3D78;
        } else if (D_01FD3E4C->state == 3) {
            read = D_01FD3E4C;
            D_01FD3E4C = 0;
            if (restore_interrupts)
                EIntr();
            if (read->complete) {
                if (D_01EFC164)
                    return;
                read->complete(read);
            }
            continue;
        }

        destination = D_01FD3E4C->destination + D_01FD3E4C->transferred;
        left = D_01FD3E4C->length - D_01FD3E4C->transferred;
        file = D_01FD3E4C->file;
        file_sector = file < (int)0x81000000U ? (unsigned int)file - 0x80000000U : 0;
        position = ((unsigned long long)file_sector << 11)
                 + (D_01FD3E4C->offset + D_01FD3E4C->transferred);
        sector_offset = (unsigned int)position & 0xfff;
        page = (int)(position >> 12);
        slot = 0;

        for (i = 0; i < D_01FD3E84; ++i) {
            if (D_01EFC170[i] == D_01FD3E4C->file) {
                slot = i;
                if (D_01FD3EC8[i] == page) {
                    unsigned int available = 0x1000 - sector_offset;
                    unsigned char *source = D_01FD3E88[i] + sector_offset;

                    if (left <= available) {
                        radmemcpy(destination, source, left);
                        D_01FD3E4C->transferred += left;
                        read = D_01FD3E4C;
                        D_01FD3E4C = 0;
                        if (restore_interrupts)
                            EIntr();
                        if (read->state != 3)
                            read->state = 5;
                        if (read->complete) {
                            if (D_01EFC164)
                                return;
                            ++D_01EFC1C8;
                            read->complete(read);
                            --D_01EFC1C8;
                        }
                        goto next_request;
                    }

                    radmemcpy(destination, source, available);
                    left -= available;
                    destination += available;
                    ++page;
                    sector_offset = 0;
                    D_01FD3E4C->transferred += available;
                }
                break;
            }
            if (D_01FD3F08[i] < D_01FD3F08[slot])
                slot = i;
        }

        D_01FD3D24 = 1;
        if (left < 0x1000 || ((unsigned int)destination & 63) || sector_offset) {
            unsigned int age = D_01EFC1B0 + 1;
            D_01FD3F08[slot] = age;
            D_01FD3EC8[slot] = page;
            D_01EFC1B0 = age;
            D_01EFC170[slot] = D_01FD3E4C->file;
            D_01FD3E80 = slot;
            destination = D_01FD3E88[slot];
        } else {
            D_01FD3E80 = -1;
        }
        if (restore_interrupts)
            EIntr();

        file = D_01FD3E4C->file;
        /* The SIF completion handler updates this word asynchronously. */
        while (D_01FD3D2C == 0) {
        }

        D_01FD3F80.page = page;
        D_01FD3F80.file = file;
        D_01FD3F80.destination = destination;
        D_01FD3F80.iop_buffer = D_01FD4100;
        D_01FD3F80.operation = 0;
        send = D_01EFC168 ? isceSifSendCmd : sceSifSendCmd;
        if (send(D_01FD3D20, (int)&D_01FD3F80, sizeof D_01FD3F80, 0, 0, 0))
            return;

next_request:
        continue;
restore_and_return:
        if (restore_interrupts)
            EIntr();
        return;
    }
}
