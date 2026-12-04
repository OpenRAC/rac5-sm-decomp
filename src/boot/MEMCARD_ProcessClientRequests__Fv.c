/* USA SCUS_976.15 boot: MEMCARD_ProcessClientRequests__Fv, 0x01E64848.
 * Observed body: 372 bytes, followed by 4 bytes of alignment (the interval is 376).
 * Measured 28 November 2026: all 372 body bytes are exact after an independent link
 * at the retail address under the rebuilt default GNU route and gnu-ee-trial, -O2 -G0,
 * and the 15 absolute jump-table addresses at 0x01F1C050 all target the body.
 * The rebuilt-tool result was an isolated trial.
 * Reconstructed from the retail boot. When the card layer is idle it dispatches on
 * the pending client request (a 15-entry jump table): states 1 and 2 call the
 * first handler pair and states 3 and 4 the second pair, choosing by the
 * multiplayer-save flag; without the flag the handler is called only when the request
 * detail (client word 55) is below 4, and it receives that detail. States 8 and 9 do the
 * same without the flag test, state 12 calls a fixed handler, states 13 and 14 set the
 * region substate to 15 or 16. Afterwards, if a request is pending, it clears one field,
 * marks the layer busy, moves the request into a second field, clears it and sets
 * the operation-flow-started flag. The updates reload the pointer where retail does.
 * The typed client-pointer holder preserves the loads after stores. The jump
 * table includes case 0. The four flag tests lead to the same two pairs of
 * handlers, with the same arguments in each pair. The flag is the accepted global
 * memcard_multiplayer_save (0x01F4A65F); it is ordinary memory here, not volatile.
 * The four flag-test blocks stay separate when all four use the same positive form
 * (flag set: multiplayer handler; otherwise the detail handler when detail < 4) in the
 * source order 1, 3, 2, 4. Mixing polarities between the pairs lets the compiler
 * cross-jump them into two blocks (324 bytes, 81 instructions); the uniform form in
 * natural order 1, 2, 3, 4 keeps four blocks in the wrong order (333 of 372).
 * The slot helpers read the unsigned detail. The other helpers take no input.
 * The pinned replay reproduces the complete body and its 60-byte jump table.
 */
typedef struct {
    unsigned char pad[0x14];
    int busy;
    unsigned char pad18[3];
    unsigned char substate;
    unsigned char pad1C[3];
    unsigned char multiplayer;
} tMemcardRegion;


extern tMemcardRegion memcard_region;
extern unsigned char memcard_multiplayer_save;
typedef struct { int *client; } tMemcardClientRef;
/* Keep the holder view local while preserving the boot symbol. */
extern tMemcardClientRef memcard_client_ref __asm__("memcard_unk1EDC7B8");
extern unsigned char memcard_opFlowStarted;
#define CL memcard_client_ref.client
extern int MEMCARD_Idle__Fv(void);
extern void func_1E645A8(void);
extern void func_1E647F8(void);
extern void func_1E644E8(unsigned int);
extern void func_1E647C0(unsigned int);
extern void func_1E644B0(void);

void MEMCARD_ProcessClientRequests__Fv(void) {
    if (MEMCARD_Idle__Fv()) {
        switch (CL[1]) {
        case 0:
            break;
        case 1:
            if (memcard_multiplayer_save) func_1E645A8();
            else if ((unsigned int)CL[55] < 4) func_1E644E8(CL[55]);
            break;
        case 3:
            if (memcard_multiplayer_save) func_1E647F8();
            else if ((unsigned int)CL[55] < 4) func_1E647C0(CL[55]);
            break;
        case 2:
            if (memcard_multiplayer_save) func_1E645A8();
            else if ((unsigned int)CL[55] < 4) func_1E644E8(CL[55]);
            break;
        case 4:
            if (memcard_multiplayer_save) func_1E647F8();
            else if ((unsigned int)CL[55] < 4) func_1E647C0(CL[55]);
            break;
        case 8:
            if ((unsigned int)CL[55] < 4) func_1E644E8(CL[55]);
            break;
        case 9:
            if ((unsigned int)CL[55] < 4) func_1E647C0(CL[55]);
            break;
        case 12:
            func_1E644B0();
            break;
        case 13:
            memcard_region.substate = 15;
            break;
        case 14:
            memcard_region.substate = 16;
            break;
        }
        if (CL[1] != 0) {
            CL[43] = 0;
            memcard_region.busy = 1;
            CL[44] = CL[1];
            CL[1] = 0;
            memcard_opFlowStarted = 1;
        }
    }
}
