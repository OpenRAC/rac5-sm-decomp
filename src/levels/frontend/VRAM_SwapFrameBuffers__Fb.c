/* RAC5 role
 * Symbol: VRAM_SwapFrameBuffers__Fb
 * Name: VRAM_SwapFrameBuffers
 * Kind: recovered
 * Subsystem: Graphics / Video memory
 * Confidence: high
 * Behavior: Waits for the vertical blank at the end of a frame. It does so
 *   only when D_0002B17C is set, waits once more when the blank counter is
 *   exactly one above the value of the last call, and stores the counter in
 *   D_0002B180. The argument is not read.
 * Evidence: The boot symbol table names the same routine at 0x01E93500 and
 *   gives it one parameter of type bool. func_006608 and func_0065F8 are
 *   sceDisplayWaitVblankStart and sceDisplayGetVcount there. The callers in
 *   FRONTEND pass 0.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x00A5F0; one complete USA placement
 */

/* FRONTEND:0x00A5F0 */
extern unsigned char D_0002B17C[];
extern int D_0002B180[];

extern int func_006608(void);
extern int func_0065F8(void);

void VRAM_SwapFrameBuffers__Fb(int swap)
{
    if (D_0002B17C[0] != 0) {
        func_006608();
        if (func_0065F8() == D_0002B180[0] + 1)
            func_006608();
        D_0002B180[0] = func_0065F8();
    }
}
