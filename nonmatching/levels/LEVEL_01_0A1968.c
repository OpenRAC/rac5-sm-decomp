/* RAC5 role
 * Symbol: func_0A1968
 * Name: SYSTEM_BuildUploadVecs
 * Kind: recovered
 * Subsystem: System / DMA lists
 * Confidence: high
 * Behavior: Appends an upload packet to a DMA list. It writes a chain tag
 *   for the unpack code and the data, three empty codes and an unpack code
 *   with the count and the address, and copies the given number of four-
 *   float vectors behind them. Returns the next free quadword.
 * Evidence: The body is identical to the named boot function
 *   SYSTEM_BuildUploadVecs(QWdata *, unsigned int, VEC4 *, unsigned int).
 *   LEVEL_01_0A1A20 builds the same kind of packet for a matrix with the
 *   unpack command 0x6C.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0A1968; 20 USA placements
 */

/* USA LEVEL_01.REL:0x0A1968, 184 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 160 bytes; 44 differing words by position, 32 after alignment; first difference
 * +0x0. No matching credit.
 * Remaining difference: the 128-bit chain tag (blocker 16), written here as two
 * doublewords. The unpack code is set in the address parameter before the three empty
 * codes, as in the accepted LEVEL_01:0x0A1A20. Every other statement gives the retail code;
 * the boot function SYSTEM_BuildUploadVecs has the same body.
 * Reopen when a primitive for the 128-bit packing of matching-blockers.md, blocker 16, is
 * accepted.
 */
/* LEVEL_01:0x0A1968 -- appends an upload packet for a run of vectors: a chain tag, a vector unpack code and the vectors themselves; returns the next free quadword. */
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    unsigned short imm;
    unsigned char num;
    unsigned char cmd;
} VIFCODE;

typedef union QWdata {
    struct {
        VIFCODE vif[3];
        unsigned int unpack;
    } vif;
    unsigned long d[2];
    float f[4];
    u128 q;
} QWdata;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

static __inline__ void PutTag(QWdata *q, unsigned int tag)
{
    q->d[0] = tag;
    q->d[1] = 0;
}

QWdata *func_0A1968(QWdata *q, unsigned int address, const VEC4 *vectors, unsigned int count)
{
    union {
        unsigned int word;
        VIFCODE code;
    } nop;
    const VIFCODE *zero = &nop.code;
    unsigned int i;

    nop.word = 0;
    PutTag(q, (count + 1) | 0x10000000);
    q++;
    address |= 0x6C000000;
    q->vif.vif[0] = *zero;
    q->vif.vif[1] = *zero;
    q->vif.vif[2] = *zero;
    q->vif.unpack = count << 16 | address;
    q++;
    for (i = 0; i < count; i++) {
        q->q = *(const u128 *)&vectors[i];
        q++;
    }
    return q;
}
