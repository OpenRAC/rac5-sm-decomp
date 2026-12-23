/* RAC5 role
 * Symbol: func_01EA3860
 * Name: RunPadCallback
 * Kind: descriptive
 * Subsystem: Input / Pad library
 * Confidence: high
 * Behavior: Command handler of the pad library: calls the registered
 *   function with the fourth word of the packet and with the global pointer
 *   that was stored for it, then enables interrupts again. Without a
 *   registered function it only does the latter.
 * Evidence: The function at 0x01EA38A8 installs it for command 0x80000019.
 *   D_01EFAF40 is the function that scePadSetDmaCallback registers and
 *   D_01FD38C0 the global pointer it stores.
 * Scope: SCUS_976.15, BOOT 0x01EA3860, one placement
 */

/* USA boot 0x01EA3860, 72 bytes. The registered function runs with the
 * global pointer that scePadSetDmaCallback stored for it.
 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

struct SifPacket {
    unsigned int header[3];
    unsigned int argument;
};

extern void (*D_01EFAF40)(unsigned int argument);
extern void *D_01FD38C0;                /* the global pointer of that function */

void func_01EA3860(struct SifPacket *packet, void *data)
{
    void (*callback)(unsigned int argument) = D_01EFAF40;
    void *saved;

    if (callback != 0) {
        saved = CpuLoadGp(&D_01FD38C0);
        callback(packet->argument);
        CpuSetGp(saved);
    }
    CpuSync();
    CpuEnableInt();
}
