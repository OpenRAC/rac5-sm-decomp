/* RAC5 role
 * Symbol: SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui
 * Name: SYSTEM_BuildUploadVecs
 * Kind: recovered
 * Subsystem: System / DMA lists
 * Confidence: high
 * Behavior: Appends an upload packet to a DMA list. It writes a chain tag
 *   for the unpack code and the data, three empty codes and an unpack code
 *   with the count and the address, and copies the given number of four-float
 *   vectors behind them. Returns the next free quadword.
 * Evidence: The boot symbol table names this address and its parameter
 *   types. func_01E782A8 and DRAW_AllocNextMesh use it for the clamp and color
 *   vectors of a material.
 * Scope: SCUS_976.15, BOOT 0x01E84D00, one placement
 */

/* USA boot 0x01E84D00, 184 bytes. */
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

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

QWdata *SYSTEM_BuildUploadVecs__FP6QWdataUiP4VEC4Ui(QWdata *q, unsigned int address, const VEC4 *vectors, unsigned int count)
{
    VIFCODE nop;
    const VIFCODE *zero = &nop;
    unsigned int i;

    nop.word = 0;
    q->quad = qpack(0, 0, 0, (count + 1) | 0x10000000);
    q++;
    address |= 0x6C000000;
    q->vif.vif[0] = *zero;
    q->vif.vif[1] = *zero;
    q->vif.vif[2] = *zero;
    q->vif.unpack = count << 16 | address;
    q++;
    for (i = 0; i < count; i++) {
        q->quad = *(const u128 *)&vectors[i];
        q++;
    }
    return q;
}
