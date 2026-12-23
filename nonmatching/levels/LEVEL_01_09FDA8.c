/* RAC5 role
 * Symbol: func_09FDA8
 * Name: InitPadActuators
 * Kind: descriptive
 * Subsystem: Input / Controller vibration
 * Confidence: high
 * Behavior: Clears the two pad state records, then for each port writes the
 *   actuator alignment bytes 0, 1 and four times 0xFF into the record and
 *   passes them to scePadSetActAlign for slot 0. It returns nothing.
 * Evidence: scePadSetActAlign is the pad library call that assigns
 *   actuators to packet bytes, and the bytes 0 and 1 name the small and the
 *   large motor. The rest of the record is only cleared here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x09FDA8; 20 USA placements
 */

/* USA LEVEL_01.REL:0x09FDA8, 228 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 228 bytes, all equal. No matching credit.
 * Remaining difference: none in the bytes, the source is not accepted: the record pointer
 * is set to the array once more inside the loop, and retail holds no instruction of it
 * (blocker 19).
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* LEVEL_01:0x09FDA8 -- clears the two pad state records, writes the actuator alignment bytes 0, 1 and four times 0xFF into each, and registers them with the pad library. */
extern void *memset(void *, int, unsigned int);
extern int scePadSetActAlign(int port, int slot, unsigned char *data);

typedef struct {
    char pad00[6];
    unsigned char x[6];
    char pad0C[0x11C - 0xC];
} Pad;

extern Pad D_0029C688[2];

void func_09FDA8(void)
{
    unsigned int i;
    unsigned int j;
    unsigned char *align;
    Pad *all;
    Pad *pad;

    memset(D_0029C688, 0, sizeof(Pad) * 2);
    pad = D_0029C688;
    align = pad->x;
    all = D_0029C688;
    for (i = 0; i < 2; i++) {
        pad = D_0029C688;
        pad[i].x[0] = 0;
        pad[i].x[1] = 1;
        for (j = 2; j < 6; j++) {
            all->x[i * sizeof(Pad) + j] = 0xFF;
        }
        scePadSetActAlign(i, 0, align + i * sizeof(Pad));
    }
}
