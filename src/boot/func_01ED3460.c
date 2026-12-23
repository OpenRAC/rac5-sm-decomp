/* RAC5 role
 * Symbol: func_01ED3460
 * Name: SetSoftwareRegister
 * Kind: descriptive
 * Subsystem: SIF / Commands
 * Confidence: high
 * Behavior: Command handler: stores a value from the packet in the software
 *   register that the packet names.
 * Evidence: sceSifInitCmd installs this body as handler 1 with the command
 *   state as argument; the word at 0x1C of that state is the address of the 32
 *   registers that sceSifGetSreg reads.
 * Scope: SCUS_976.15, BOOT 0x01ED3460, one placement
 */

/* USA boot 0x01ED3460, 28 bytes. */
typedef struct {
    unsigned int header[4];
    int index;                  /* 0x10 */
    unsigned int value;         /* 0x14 */
} SifRegisterPacket;

typedef struct {
    unsigned char reserved_00[0x1C];
    unsigned int *registers;    /* 0x1C */
} SifCommandState;

void func_01ED3460(SifRegisterPacket *packet, SifCommandState *state)
{
    state->registers[packet->index] = packet->value;
}
