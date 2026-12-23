/* RAC5 role
 * Symbol: SYSTEM_BuildMatrixUploadCallList__FP6QWdata15PS2_MATRIX_SLOTPC8MATRIX43b
 * Name: SYSTEM_BuildMatrixUploadCallList
 * Kind: recovered
 * Subsystem: Graphics / Render state
 * Confidence: high
 * Behavior: When the matrix slot has an address in MatrixAddresses, writes a
 *   DMA call-list tag of five quadwords, an unpack command for that address
 *   and the 4x3 matrix as four rows of four floats, with 0 after the first
 *   three rows and 1 after the last. When requested it appends an end tag.
 *   Returns the position after the written data, or the unchanged position
 *   when the slot address is negative.
 * Evidence: The boot symbol table names this address and its parameter
 *   types; MatrixAddresses supplies the slot address and the bit fields follow
 *   the DMA tag layout.
 * Scope: SCUS_976.15, BOOT 0x01E84DB8, one placement
 */

/* USA boot 0x01E84DB8, 528 bytes. */
typedef struct {
    unsigned short imm;
    unsigned char num;
    unsigned char cmd;
} VIFCODE;

typedef struct {
    unsigned long qwc : 16;
    unsigned long pad : 10;
    unsigned long pce : 2;
    unsigned long id : 3;
    unsigned long irq : 1;
    unsigned long addr : 31;
    unsigned long spr : 1;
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
    unsigned long qw[2];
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
