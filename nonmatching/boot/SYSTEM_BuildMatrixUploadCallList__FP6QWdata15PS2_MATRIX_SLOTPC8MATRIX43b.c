/* USA SCUS_976.15 boot: SYSTEM_BuildMatrixUploadCallList__FP6QWdata15PS2_MATRIX_SLOTPC8MATRIX43b,
 * 0x01E84DB8. Observed body: 528 bytes (the whole next-label interval; it ends
 * with jr ra and its delay slot, no alignment word).
 * Measured 28 November 2026 with the pinned cc1 (-O2 -G0) and the SN Ps2EeAs
 * assembler (as=ps2eeas): 528 bytes, 465 equal, first difference +201 (the
 * matrix copy loop). Not exact. With the pinned GNU as it is 532 bytes: the
 * 64-bit mask 0xFFFFFFFF7FFFFFFF is expanded in five instructions instead of
 * the retail four. Remaining difference: the loop optimizer turns the repeated
 * float-cursor increments into induction variables, which retail did not do.
 * Diagnostic only: reading the matrix through a const volatile pointer stops
 * that conversion and makes all 528 bytes exact, but nothing else supports the
 * qualifier, so it is not adopted (rule 6). Reopen with evidence for the
 * original matrix access or with a route whose loop pass leaves the cursor as
 * retail does.
 * Reconstructed from the retail boot. When the matrix slot has a hardware
 * address in MatrixAddresses, it writes into the call list a cnt DMA tag of
 * five quadwords, a quadword of three zero VIF codes followed by an unpack
 * command (0x6C04 with the slot address), and the 4x3 matrix expanded to four
 * rows of four floats (w = 0, 0, 0, 1). When the last argument is set it
 * appends a ret DMA tag. It returns the advanced list pointer.
 * Provisional points needing review: the DMA tag and VIF code layouts are
 * inferred from the stores only; the zero VIF code is copied from a zeroed
 * word through a VIFCODE cast (a typed {0} initializer calls memset instead); and the bool
 * argument is declared int because retail does not mask it.
 */
typedef struct {
    unsigned short imm;
    unsigned char num;
    unsigned char cmd;
} VIFCODE;

typedef struct {
    unsigned long long qwc : 16;
    unsigned long long pad : 10;
    unsigned long long pce : 2;
    unsigned long long id : 3;
    unsigned long long irq : 1;
    unsigned long long addr : 31;
    unsigned long long spr : 1;
    VIFCODE vif0;
    VIFCODE vif1;
} DMATAG;

typedef struct {
    VIFCODE vif[3];
    unsigned int unpack;
} VIFQW;

typedef union {
    DMATAG tag;
    VIFQW vif;
    float f[4];
    unsigned long long qw[2];
} QWdata;

typedef struct { float m[4][3]; } MATRIX43;

extern int MatrixAddresses[];

QWdata *SYSTEM_BuildMatrixUploadCallList__FP6QWdata15PS2_MATRIX_SLOTPC8MATRIX43b(QWdata *q, int slot, const MATRIX43 *m, int ret)
{
    int addr = MatrixAddresses[slot];
    unsigned int nop = 0;
    float *f;
    unsigned int i;

    if (addr >= 0) {
        q->tag.qwc = 5;
        q->tag.pad = 0;
        q->tag.pce = 0;
        q->tag.id = 1;
        q->tag.irq = 0;
        q->tag.addr = 0;
        q->tag.spr = 0;
        q->tag.vif0.imm = 0;
        q->tag.vif0.num = 0;
        q->tag.vif0.cmd = 0;
        q->tag.vif1.imm = 0;
        q->tag.vif1.num = 0;
        q->tag.vif1.cmd = 0;
        q++;
        q->vif.vif[0] = *(VIFCODE *)&nop;
        q->vif.vif[1] = *(VIFCODE *)&nop;
        q->vif.vif[2] = *(VIFCODE *)&nop;
        q->vif.unpack = addr | 0x6C040000;
        q++;
        f = q->f;
        for (i = 0; i < 4; i++) {
            *f++ = m->m[i][0];
            *f++ = m->m[i][1];
            *f++ = m->m[i][2];
            if (i == 3) *f++ = 1.0f; else *f++ = 0.0f;
            q++;
        }
        if (ret) {
            q->tag.qwc = 0;
            q->tag.pad = 0;
            q->tag.pce = 0;
            q->tag.id = 6;
            q->tag.irq = 0;
            q->tag.addr = 0;
            q->tag.spr = 0;
            q->tag.vif0.imm = 0;
            q->tag.vif0.num = 0;
            q->tag.vif0.cmd = 0;
            q->tag.vif1.imm = 0;
            q->tag.vif1.num = 0;
            q->tag.vif1.cmd = 0;
            q++;
        }
    }
    return q;
}
