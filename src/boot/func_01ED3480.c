/* RAC5 role
 * Symbol: func_01ED3480
 * Name: SetRemoteCommandBuffer
 * Kind: descriptive
 * Subsystem: SIF / Commands
 * Confidence: high
 * Behavior: Command handler: stores the address of the command buffer of the
 *   other processor in the command state.
 * Evidence: sceSifInitCmd installs this body as handler 0 with the command
 *   state as argument; the body at 0x01ED39D8 sends its packets to the word at
 *   offset 8 that is set here.
 * Scope: SCUS_976.15, BOOT 0x01ED3480, one placement
 */

/* USA boot 0x01ED3480, 12 bytes. */
typedef struct {
    unsigned int header[4];
    unsigned int value;         /* 0x10 */
} SifBufferPacket;

typedef struct {
    void *packet;
    void *unk4;
    unsigned int remote_buffer; /* 0x08 */
} SifCommandState;

void func_01ED3480(SifBufferPacket *packet, SifCommandState *state)
{
    state->remote_buffer = packet->value;
}
