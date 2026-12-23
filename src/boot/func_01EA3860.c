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
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */
#include "ee_boot_helpers.h" /* sha256: 72629ebad8d04a1297e7c2af7cbab6970a7ea6dc8f9ade063fcb9d63e73dc4d1 */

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
