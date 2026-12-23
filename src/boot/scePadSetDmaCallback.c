/* RAC5 role
 * Symbol: scePadSetDmaCallback
 * Name: scePadSetDmaCallback
 * Kind: recovered
 * Subsystem: Input / Pad library
 * Confidence: high
 * Behavior: Registers the function that runs when pad data has arrived, with
 *   the global pointer of the caller, and switches the matching reports of the
 *   pad server on or off. Returns the function registered before.
 * Evidence: The boot symbol table names this address. The two requests of
 *   type 0x18 differ in one word, 1 or 0. scePadEnd calls it with 0, and the
 *   function at 0x01EA3860 runs the registered function.
 * Scope: SCUS_976.15, BOOT 0x01EA4408, one placement
 */

/* USA boot 0x01EA4408, 292 bytes. */
#include "ee_boot_helpers.h" /* sha256: 16646d3d8780706364254a98391a77efafa2fed44cd82058c9adeacf2358239f */

struct PadRequest {
    int type;
    int enable;
};

typedef void (*PadCallback)(unsigned int argument);

extern int pad_act_req;
extern int pad_act_client[];
extern PadCallback D_01EFAF40;
extern void *D_01FD38C0;                /* the global pointer of the caller */

extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int DIntr(void);
extern int EIntr(void);

PadCallback scePadSetDmaCallback(PadCallback callback)
{
    PadCallback previous = D_01EFAF40;
    struct PadRequest *request;
    int enabled;

    if (callback == 0) {
        D_01EFAF40 = 0;
        request = (struct PadRequest *)&pad_act_req;
        request->type = 0x18;
        request->enable = 0;
        while (sceSifCallRpc(pad_act_client, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0)
            ;
        return previous;
    }
    if (previous == 0) {
        request = (struct PadRequest *)&pad_act_req;
        request->type = 0x18;
        request->enable = 1;
        while (sceSifCallRpc(pad_act_client, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0)
            ;
    }
    enabled = DIntr();
    D_01FD38C0 = CpuGp();
    D_01EFAF40 = callback;
    if (enabled == 1)
        EIntr();
    return previous;
}
