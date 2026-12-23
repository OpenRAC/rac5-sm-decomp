/* RAC5 role
 * Symbol: func_01ED3B90
 * Name: HandleSifCommand
 * Kind: descriptive
 * Subsystem: SDK / SIF commands
 * Confidence: high
 * Behavior: Interrupt function of the command channel to the I/O processor.
 *   It copies the received packet to the stack, frees the receive buffer,
 *   starts the channel again and calls the function that is registered for the
 *   command, with the global pointer of the registration. Always returns 0.
 * Evidence: sceSifInitCmd installs it and sceSifAddCmdHandler fills the
 *   tables that it reads from sif_cmd_buffer. A negative command selects the
 *   table of the system.
 * Scope: SCUS_976.15, BOOT 0x01ED3B90, one placement
 */

/* USA boot 0x01ED3B90, 328 bytes. The function follows isceSifSendCmd and
 * has no symbol.
 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

typedef struct {
    unsigned char size;
    unsigned char reserved[7];
    int command;
    int option;
    u128 data[6];
} SifPacket;

typedef struct {
    void (*function)(void *packet, void *argument);
    void *argument;
    void *gp;                           /* the global pointer of the registration */
} SifCmdHandler;

typedef struct {
    volatile unsigned char *received;   /* the other processor writes it */
    void *send;
    int remote;
    SifCmdHandler *system_handlers;     /* 0x0C */
    int system_count;
    SifCmdHandler *handlers;            /* 0x14 */
    int count;
} SifCmdBuffer;

extern SifCmdBuffer sif_cmd_buffer;
extern int isceSifSetDChain(void);

int func_01ED3B90(void)
{
    /* FAKEMATCH: volatile local without a second writer: retail reads the command from the stack at every use; without it 61 of 79 words differ */
    volatile SifPacket packet;
    SifCmdBuffer *state = &sif_cmd_buffer;
    volatile unsigned char *received = state->received;
    int value;                          /* the size of the packet, then the number of its command */
    int i;
    u128 *source;
    u128 *target;

    value = *received;
    if (value == 0)
        return 0;
    value = (value + 15) / 16;
    *received = 0;
    source = (u128 *)received;
    i = value;
    if (value > 0) {
        target = (u128 *)&packet;
        do {
            *target++ = *source++;
        } while (--i != 0);
    }
    isceSifSetDChain();

    if (packet.command < 0) {
        value = packet.command & 0x7FFFFFFF;
        if (value < state->system_count) {
            void (*function)(void *packet, void *argument) = state->system_handlers[value].function;

            if (function != 0) {
                void *saved = CpuSwapGp(state->system_handlers[value].gp);

                function((void *)&packet, state->system_handlers[value].argument);
                CpuSwapGp(saved);
            }
        }
    } else {
        value = packet.command;
        if (value < state->count) {
            void (*function)(void *packet, void *argument) = state->handlers[value].function;

            if (function != 0) {
                void *saved = CpuSwapGp(state->handlers[value].gp);

                function((void *)&packet, state->handlers[value].argument);
                CpuSwapGp(saved);
            }
        }
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
