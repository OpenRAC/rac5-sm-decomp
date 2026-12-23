/* RAC5 role
 * Symbol: func_01ED1D80
 * Name: HandleTerminalEvent
 * Kind: descriptive
 * Subsystem: Kernel library / Debug output
 * Confidence: high
 * Behavior: Handles the events of the debug terminal connection. Data that
 *   arrives is received into a buffer, and once a packet is complete its bytes
 *   after the 12-byte head go into the receive ring. When the host can take
 *   data, the next part of the outgoing packet is sent. The end of the
 *   transfer clears the busy flag. Errors are reported with kprintf.
 * Evidence: sceTtyInit registers this body with sceDeci2Open. It calls
 *   sceDeci2ExRecv, sceDeci2ExSend and func_01ED1D00, and its messages begin
 *   with TTY.
 * Scope: SCUS_976.15, BOOT 0x01ED1D80, one placement
 */

/* USA boot 0x01ED1D80, 404 bytes. The connection calls this handler outside
 * the threads that write and wait, so the lengths and the busy flag that both
 * sides use are volatile.
 */
struct TtyRing {
    int capacity;
    unsigned int count;
    unsigned char *read_position;
    unsigned char *write_position;
    unsigned char bytes[0x100];
};

struct TtyState {
    int socket;
    volatile int send_length;       /* 0x04 */
    volatile int receive_length;    /* 0x08 */
    volatile int busy;              /* 0x0C */
    unsigned char *send_position;   /* 0x10 */
    unsigned char *receive_buffer;  /* 0x14 */
    struct TtyRing *ring;           /* 0x18 */
};

extern int sceDeci2ExRecv(int socket, void *buffer, int length);
extern int sceDeci2ExSend(int socket, void *buffer, unsigned short length);
extern void func_01ED1D00(struct TtyRing *ring);
extern void kprintf(const char *format, ...);

void func_01ED1D80(int event, int count, struct TtyState *state)
{
    unsigned char *packet;
    int sent;

    switch (event) {
    case 1:
    case 2:
        if (count != 0) {
            int offset;

            if ((unsigned int)(state->receive_length + count) > 0x140)
                kprintf("TTY: packet size larger than expect\n");
            offset = state->receive_length;
            count = sceDeci2ExRecv(state->socket, state->receive_buffer + offset, (unsigned short)count);
            if (count < 0)
                kprintf("TTY: receive error");
            state->receive_length += count;
        } else {
            packet = state->receive_buffer;
            for (count = 12; count < *(unsigned short *)packet; count++) {
                *state->ring->write_position = state->receive_buffer[count];
                func_01ED1D00(state->ring);
            }
            state->receive_length = 0;
        }
        break;
    case 3:
        sent = sceDeci2ExSend(state->socket, state->send_position, state->send_length);
        if (sent < 0) {
            kprintf("TTY: send err %d\n", sent);
            state->busy = 0;
        } else {
            state->send_position += sent;
            state->send_length -= sent;
        }
        break;
    case 4:
        if (state->send_length != 0)
            kprintf("TTY: err ti->wlen=%08x\n", state->send_length);
        state->busy = 0;
        break;
    }
}
