/* Send the pending RAD IOP filename after the SIF handler reports readiness. */
/* USA boot. The gnu-ee-trial route links 256 of 280 bytes and first differs
 * at +0x06. Recover the initial readiness test, byte-copy loop and global
 * lifetimes before another source trial.
 */
typedef struct RadOpenPacket {
    unsigned int header[3];
    unsigned int operation;
    void *iop_buffer;
} RadOpenPacket;

typedef int (*RadSendCommand)(unsigned int command, void *packet, int packet_size,
                              void *source, void *destination, int size);

extern volatile unsigned int D_01FD3D2C;
extern unsigned int D_01FD3D20;
extern RadOpenPacket D_01FD3F80;
extern char D_01FD4000[256];
extern void *D_01FD4100;
extern int D_01EFC168;
extern void SyncDCache(void *start, void *end);
extern int sceSifSendCmd(unsigned int command, void *packet, int packet_size,
                         void *source, void *destination, int size);
extern int isceSifSendCmd(unsigned int command, void *packet, int packet_size,
                          void *source, void *destination, int size);

int func_01EAE080(const char *filename)
{
    char *end = D_01FD4000;
    int size;
    RadSendCommand send;

    while (D_01FD3D2C == 0) {
    }

    D_01FD3F80.iop_buffer = D_01FD4100;
    D_01FD3F80.operation = 1;
    while ((*end = *filename) != '\0') {
        end++;
        filename++;
    }
    size = (end - D_01FD4000 + 16) & -16;
    SyncDCache(D_01FD4000, D_01FD4000 + (size - 1));
    if (D_01EFC168 != 0)
        send = isceSifSendCmd;
    else
        send = sceSifSendCmd;
    return send(D_01FD3D20, &D_01FD3F80, sizeof(D_01FD3F80), D_01FD4000, D_01FD4100, size);
}
