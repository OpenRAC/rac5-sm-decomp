/* RAC5 role
 * Symbol: func_0A1968
 * Name: SYSTEM_BuildUploadVecs
 * Kind: recovered
 * Subsystem: System / DMA lists
 * Confidence: high
 * Behavior: Appends an upload packet to a DMA list. It writes a chain tag
 *   for the unpack code and the data, three empty codes and an unpack code
 *   with the count and the address, and copies the given number of four-float
 *   vectors behind them. Returns the next free quadword.
 * Evidence: It takes the same steps as the named boot function
 *   SYSTEM_BuildUploadVecs(QWdata *, unsigned int, VEC4 *, unsigned int).
 *   LEVEL_01:0x0A1A20 builds the same kind of packet for a matrix with the
 *   unpack command 0x6C.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0A1968, LEVEL_02.REL + 0x0A8278,
 *   LEVEL_03.REL + 0x0A16E8 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0A1968 */
#include "ee_helpers.h" /* sha256: 248f12702af0003a3cdcc75dcd71737914c578790bf07e8054580e4ffa62bb53 */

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

QWdata *func_0A1968(QWdata *q, unsigned int address, const VEC4 *vectors, unsigned int count)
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
