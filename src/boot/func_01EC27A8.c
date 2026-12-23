/* RAC5 role
 * Symbol: func_01EC27A8
 * Name: RunCdPowerOffCallback
 * Kind: descriptive
 * Subsystem: CD / Commands
 * Confidence: medium
 * Behavior: Command handler of the disc library: calls a registered function
 *   with its argument and with the global pointer that was stored for it,
 *   unless the handler is just being installed.
 * Evidence: The function at 0x01EC2800 installs it for command 0x80000012
 *   and sets D_01EFC724 meanwhile. The function, the global pointer and the
 *   argument lie at D_01FDDC48, D_01FDDC4C and D_01FDDC50. That it serves the
 *   power button follows from the same shape in the file system library; no
 *   caller that registers a function was found.
 * Scope: SCUS_976.15, BOOT 0x01EC27A8, one placement
 */

/* USA boot 0x01EC27A8, 84 bytes. The registered function runs with the
 * global pointer that was stored for it.
 */
#include "ee_boot_helpers.h" /* sha256: 72629ebad8d04a1297e7c2af7cbab6970a7ea6dc8f9ade063fcb9d63e73dc4d1 */

extern void (*D_01FDDC48)(void *argument);
extern void *D_01FDDC4C;                /* the global pointer of that function */
extern void *D_01FDDC50;
extern int D_01EFC724;                  /* 1 while the command handler is being installed */

void func_01EC27A8(void *packet, void *data)
{
    void (*function)(void *argument) = D_01FDDC48;
    void *saved;

    if (function != 0 && D_01EFC724 == 0) {
        saved = CpuLoadGp(&D_01FDDC4C);
        function(D_01FDDC50);
        CpuSetGp(saved);
    }
}
