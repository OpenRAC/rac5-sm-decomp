/*
 * USA LEVEL_01:0x0A1A20, SYSTEM_BuildMatrixUploadCallList.
 * Adapted from the retained boot implementation with a matrix row cursor.
 * Pinned GCC and SN assembler emit 512 of 528 bytes. The LEVEL_01 link
 * differs in 80 words, first at +0x18. Revisit this row-oriented form
 * if a caller or related body establishes the original row-cursor type.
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

typedef union QWdata {
    DMATAG tag;
    VIFQW vif;
    float f[4];
    unsigned long long qw[2];
} QWdata;

typedef struct Matrix43 { float m[4][3]; } MATRIX43;

typedef struct { float element[16]; } ExpandedMatrix;

extern int D_001F6848[];

QWdata *func_0A1A20(QWdata *q, int slot, const MATRIX43 *m, int ret)
{
    int addr = D_001F6848[slot];
    union {
        unsigned int word;
        VIFCODE code;
    } nop;
    const VIFCODE *zero = &nop.code;
    float *f;
    const float (*row)[3];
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
        f = ((ExpandedMatrix *)q)->element;
        row = m->m;
        for (i = 0; i < 4; i++) {
            *f++ = (*row)[0];
            *f++ = (*row)[1];
            *f++ = (*row)[2];
            if (i == 3)
                *f++ = 1.0f;
            else
                *f++ = 0.0f;
            row++;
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
