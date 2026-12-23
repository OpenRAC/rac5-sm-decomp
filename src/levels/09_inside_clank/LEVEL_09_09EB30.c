/* RAC5 role
 * Symbol: func_09EB30
 * Name: BuildMatrix4UploadCallList
 * Kind: descriptive
 * Subsystem: Graphics / DMA
 * Confidence: high
 * Behavior: When the slot has an address in the table, writes a DMA tag for
 *   five quadwords, three empty codes with an unpack command for that address,
 *   and the four quadwords of a matrix. If requested it appends an end tag. It
 *   returns the position after the written data, or the unchanged position
 *   when the slot address is negative.
 * Evidence: D_001E0648 supplies the slot address. LEVEL_01:0x0A1A20 does the
 *   same for a matrix with three columns, and the boot symbol table names that
 *   routine SYSTEM_BuildMatrixUploadCallList; the name here follows it.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x09EB30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x09EB30 */
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */

/* One vector unit command; it has no alignment of its own inside a packet. */
typedef struct {
    unsigned int word;
} __attribute__((packed)) VIFCODE;

typedef union QWdata {
    struct {
        VIFCODE vif[3];
        unsigned int unpack;
    } vif;
    u128 quad;
} QWdata;

extern int D_001E0648[];

QWdata *func_09EB30(QWdata *q, int slot, const QWdata *rows, int ret)
{
    VIFCODE nop;
    const VIFCODE *zero = &nop;
    int address = D_001E0648[slot];
    unsigned int i;

    nop.word = 0;
    if (address >= 0) {
        q->quad = qpack(0, 0, 0, 0x10000005);
        q++;
        q->vif.vif[0] = *zero;
        q->vif.vif[1] = *zero;
        q->vif.vif[2] = *zero;
        q->vif.unpack = address | 0x6C040000;
        q++;
        for (i = 0; i < 4; i++) {
            q->quad = rows[i].quad;
            q++;
        }
        if (ret) {
            q->quad = qpack(0, 0, 0, 0x60000000);
            q++;
        }
    }
    return q;
}
