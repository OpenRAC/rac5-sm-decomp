/* RAC5 role
 * Symbol: MC_SetError__Fi
 * Name: MC_SetError
 * Kind: recovered
 * Subsystem: Memory card / State
 * Confidence: high
 * Behavior: Enters the error state 22 of the memory card. When that
 *   succeeds, stores the error number and clears the request of the client.
 *   Returns the result of the state change.
 * Evidence: The boot symbol table names this address. func_01E62F28 enters a
 *   state and returns 1 on success. The operation of the moment is kept in the
 *   field at offset 0x0C first.
 * Scope: SCUS_976.15, BOOT 0x01E63668, one placement
 */

/* USA boot 0x01E63668, 92 bytes. */
typedef struct {
    int pad0;
    int field04;
    int field08;
    int field0C;
    int pad10;
    int pad14;
    unsigned char field18;
    unsigned char field19;
} tMemcardState;

extern tMemcardState memcard_region;
extern int *memcard_unk1EDC7B8;
extern int func_01E62F28(int);

int MC_SetError__Fi(int error) {
    int r;

    memcard_region.field0C = memcard_region.field19;
    r = func_01E62F28(0x16);
    if (r != 0) {
        memcard_region.field08 = error;
        memcard_unk1EDC7B8[1] = 0;
    }
    return r;
}
