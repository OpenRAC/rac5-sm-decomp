/* RAC5 role
 * Symbol: SYSTEM_UploadMatrix__F15PS2_MATRIX_SLOTP7MATRIX4
 * Name: SYSTEM_UploadMatrix
 * Kind: recovered
 * Subsystem: Graphics / Render state
 * Confidence: high
 * Behavior: Looks up the vector unit address of the given matrix slot and
 *   does nothing when it is negative. Otherwise it closes a small flush packet
 *   on the current display list, then adds a packet that unpacks the four
 *   quadwords of the matrix to that address, and advances the list by 0x60
 *   bytes.
 * Evidence: The boot symbol table names this address. MatrixAddresses gives
 *   the address per slot, g_cntTag is the packet header that the other SYSTEM_
 *   functions copy, and SYSTEM_ActivateMicrocode__F13PS2_MICROCODE uploads the
 *   screen matrix to slot 4 with it.
 * Scope: SCUS_976.15, BOOT 0x01E84BC0, one placement
 */

/* USA boot 0x01E84BC0, 308 bytes. */
typedef unsigned int QW __attribute__((mode(TI)));

typedef struct {
    float m[16];
} MATRIX4;

typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG;

typedef struct {
    char pad0[4];
    unsigned int *cur;
    unsigned int *begin;
} DLIB_DISPLIST;

typedef struct {
    char pad[0x54];
    DLIB_DISPLIST *pDlist;
} tDbDlist;

extern tDbDlist db_dlist;
extern DLIB_GIFTAG g_cntTag;
extern int MatrixAddresses[];

void SYSTEM_UploadMatrix__F15PS2_MATRIX_SLOTP7MATRIX4(int slot, MATRIX4 *m)
{
    int addr = MatrixAddresses[slot];
    DLIB_DISPLIST *flush;
    DLIB_DISPLIST *upload;
    tDbDlist *db = &db_dlist;
    unsigned int *q;

    if (addr >= 0) {
        flush = db->pDlist;
        *(DLIB_GIFTAG *)flush->begin = g_cntTag;
        q = flush->cur;
        q[3] = 0x13000000;
        q[1] = 0;
        q[2] = 0;
        q[0] = 0;
        flush->cur += 4;
        *(unsigned short *)flush->begin = 1;
        flush->begin = flush->cur;
        flush->cur += 4;

        upload = db->pDlist;
        *(DLIB_GIFTAG *)upload->begin = g_cntTag;
        *(QW *)upload->cur = 0;
        upload->cur[3] = addr | 0x6C040000;
        ((QW *)upload->cur)[1] = ((QW *)m)[0];
        ((QW *)upload->cur)[2] = ((QW *)m)[1];
        ((QW *)upload->cur)[3] = ((QW *)m)[2];
        ((QW *)upload->cur)[4] = ((QW *)m)[3];
        *(unsigned short *)upload->begin = 5;
        upload->begin = upload->cur + 0x14;
        upload->cur += 0x18;
    }
}
