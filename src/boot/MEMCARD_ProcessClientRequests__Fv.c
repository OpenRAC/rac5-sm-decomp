/* RAC5 role
 * Symbol: MEMCARD_ProcessClientRequests__Fv
 * Name: MEMCARD_ProcessClientRequests
 * Kind: recovered
 * Subsystem: Memory card / State
 * Confidence: high
 * Behavior: Starts the request of the client when the memory card layer is
 *   idle. Requests 1 and 2 save and requests 3 and 4 load, either the
 *   multiplayer data or the slot of the client. Requests 8 and 9 always use
 *   the slot, 12 has a function of its own, and 13 and 14 set the operation.
 *   Then it marks the layer as busy, keeps the request as the last one and
 *   clears it.
 * Evidence: The boot symbol table names this address. func_01E644E8 and
 *   func_01E645A8 prepare the two kinds of saves. The slot must be below 4.
 *   memcard_client_ref is the boot global memcard_unk1EDC7B8, the pointer to
 *   the client record.
 * Scope: SCUS_976.15, BOOT 0x01E64848, one placement
 */

/* USA boot 0x01E64848, 372 bytes. */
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
extern void func_01E645A8(void);
extern void func_1E647F8(void);
extern void func_01E644E8(unsigned int);
extern void func_1E647C0(unsigned int);
extern void func_1E644B0(void);

void MEMCARD_ProcessClientRequests__Fv(void) {
    if (MEMCARD_Idle__Fv()) {
        switch (CL[1]) {
        case 0:
            break;
        case 1:
            if (memcard_multiplayer_save) func_01E645A8();
            else if ((unsigned int)CL[55] < 4) func_01E644E8(CL[55]);
            break;
        case 3:
            if (memcard_multiplayer_save) func_1E647F8();
            else if ((unsigned int)CL[55] < 4) func_1E647C0(CL[55]);
            break;
        case 2:
            if (memcard_multiplayer_save) func_01E645A8();
            else if ((unsigned int)CL[55] < 4) func_01E644E8(CL[55]);
            break;
        case 4:
            if (memcard_multiplayer_save) func_1E647F8();
            else if ((unsigned int)CL[55] < 4) func_1E647C0(CL[55]);
            break;
        case 8:
            if ((unsigned int)CL[55] < 4) func_01E644E8(CL[55]);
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
