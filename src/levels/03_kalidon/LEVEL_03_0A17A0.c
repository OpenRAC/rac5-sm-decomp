/* RAC5 role
 * Symbol: func_0A17A0
 * Name: BuildMatrixUploadCallList
 * Kind: descriptive
 * Subsystem: Graphics / DMA
 * Confidence: high
 * Behavior: When the slot has an address in the table, writes a DMA
 *   call-list tag, an unpack command for that address and the matrix as four
 *   rows of four floats, adding 0 to the first three rows and 1 to the last.
 *   If requested it appends an end tag. It returns the position after the
 *   written data, or the unchanged position when the slot address is negative.
 * Evidence: D_0020EEC8 supplies the slot address and the bit fields follow
 *   the DMA tag layout. The BOOT symbol table names the same 528-byte routine
 *   SYSTEM_BuildMatrixUploadCallList.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0A17A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0A17A0 */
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

typedef union QWdata {
    DMATAG tag;
    VIFQW vif;
    float f[4];
    unsigned long long qw[2];
} QWdata;

typedef struct Matrix43 { float m[4][3]; } MATRIX43;

extern int D_0020EEC8[];

static __inline__ void Put(float **p, float v)
{
    **p = v;
    (*p)++;
}

QWdata *func_0A17A0(QWdata *q, int slot, const MATRIX43 *m, int ret)
{
    int addr = D_0020EEC8[slot];
    union {
        unsigned int word;
        VIFCODE code;
    } nop;
    const VIFCODE *zero = &nop.code;
    float *f;
    unsigned int i;

    nop.word = 0;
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
        q->vif.vif[0] = *zero;
        q->vif.vif[1] = *zero;
        q->vif.vif[2] = *zero;
        q->vif.unpack = addr | 0x6C040000;
        q++;
        f = q->f;
        for (i = 0; i < 4; i++) {
            Put(&f, m->m[i][0]);
            Put(&f, m->m[i][1]);
            Put(&f, m->m[i][2]);
            if (i == 3)
                Put(&f, 1.0f);
            else
                Put(&f, 0.0f);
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
