/* RAC5 role
 * Symbol: RAD_IOPCloseFile
 * Name: RAD_IOPCloseFile
 * Kind: recovered
 * Subsystem: RAD I/O processor link / Files
 * Confidence: high
 * Behavior: Closes a file that the I/O processor holds. It cancels the
 *   queued reads of the file, frees its entries in the open-file table, waits
 *   until the link is ready, sends the close command and waits for the reply.
 *   A negative handle only does the cancelling. It returns the number of
 *   canceled reads.
 * Evidence: The boot symbol table names this address.
 *   RAD_IOPCancelFileAsyncs supplies the return value, D_01EFC170 is the table
 *   of open handles and D_01FD3E84 its length. Command 2 goes out through
 *   sceSifSendCmd, or isceSifSendCmd while a reply handler runs.
 * Scope: SCUS_976.15, BOOT 0x01EAF100, one placement
 */

/* USA boot 0x01EAF100, 296 bytes. The reply handler at 0x01EAE848, which
 * RAD_IOPStartUp registers, runs at interrupt time. It sets the ready word
 * D_01FD3D2C and the close answer D_01FD3D30 and raises D_01EFC168 while it
 * runs, so all three are volatile.
 */
struct FilePacket {
    unsigned int header[3];
    int command;
    union {
        int file;
        char name[64];
    } argument;
};

extern volatile int D_01EFC168;
extern unsigned int D_01EFC170[];
extern unsigned int D_01FD3E84;
extern int D_01FD3D20;
extern volatile int D_01FD3D2C;
extern volatile int D_01FD3D30;

extern int RAD_IOPCancelFileAsyncs(int file);
extern int sceSifSendCmd(int, void *, int, void *, void *, int);
extern int isceSifSendCmd(int, void *, int, void *, void *, int);

int RAD_IOPCloseFile(int file)
{
    struct FilePacket packet;
    int (*send)(int, void *, int, void *, void *, int);
    unsigned int i;
    int canceled = RAD_IOPCancelFileAsyncs(file);

    for (i = 0; i < D_01FD3E84; i++) {
        if (D_01EFC170[i] == (unsigned int)file)
            D_01EFC170[i] = 0xFFFFFFFFU;
    }
    if (file >= 0) {
        for (;;) {
            if (D_01FD3D2C)
                break;
        }
        packet.command = 2;
        packet.argument.file = file;
        D_01FD3D30 = 0;
        do {
            if (D_01EFC168)
                send = isceSifSendCmd;
            else
                send = sceSifSendCmd;
        } while (send(D_01FD3D20, &packet, 0x14, 0, 0, 0) == 0);
        while (D_01FD3D30 == 0)
            ;
    }
    return canceled;
}
