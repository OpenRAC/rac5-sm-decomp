/* RAC5 role
 * Symbol: func_01E8E4B0
 * Name: RelocateGdeFile
 * Kind: descriptive
 * Subsystem: Resources / Relocation
 * Confidence: high
 * Behavior: Checks the header of a character mesh file: the tag 0x10001,
 *   three nonzero offsets and one of two supported types whose section kind
 *   must agree. Then it adds the header address to the stored offsets of the
 *   section, its entries, its six offsets and the six optional nodes. Returns
 *   1 on success and 0 when a check fails, before any field is changed.
 * Evidence: The loader
 *   LOAD_CHARACTER_SkinGdeFile__FP15WAD_FILE_HEADERPP14GDE_Header_PS2 runs it
 *   once per file and passes the asset name as second argument, which is not
 *   read. The level modules have copies of the same body. The purpose of the
 *   types 0x10000001 and 0x10000007 is unknown.
 * Scope: SCUS_976.15, BOOT 0x01E8E4B0, one placement
 */

/* USA boot 0x01E8E4B0, 404 bytes. */
typedef struct {
    int pad00[2];
    int p8;
    int pC;
    int p10;
    int p14;
} Node;

typedef struct {
    int pad00[3];
    int pC;
} Ent;

typedef struct {
    int kind;
    unsigned int count;
    char pad08[0x14 - 0x08];
    int ents;
    int off[6];
    char pad30[0x38 - 0x30];
    int p38;
} Sec;

typedef struct {
    int magic;
    int type;
    int pad08;
    int pC;
    int pad10;
    int p14;
    int pad18;
    int sec;
    int tbl[6];
} Hdr;

int func_01E8E4B0(Hdr *h, void *name)
{
    int type;
    int i;
    int k;
    int next;
    int *tbl;
    int *off;
    int *slot;
    int *p;
    Sec *sec;
    Node *n;

    if (h->magic != 0x10001)
        return 0;
    if (h->sec == 0)
        return 0;
    if (h->pC == 0)
        return 0;
    if (h->p14 == 0)
        return 0;
    tbl = h->tbl;
    if (tbl == 0)
        return 0;
    type = h->type;
    sec = (Sec *)((int)h + h->sec);
    switch (type) {
    case 0x10000001:
        if (sec->kind != 2)
            return 0;
        break;
    case 0x10000007:
        if (sec->kind != 1)
            return 0;
        break;
    default:
        return 0;
    }
    h->sec = (int)sec;
    sec->p38 = (int)h + sec->p38;
    sec->ents = (int)h + sec->ents;
    for (i = 0; i < sec->count; i++)
        ((Ent *)sec->ents)[i].pC += (int)h;
    off = sec->off;
    slot = tbl;
    p = off;
    for (k = 0; k < 6; k = next) {
        *p = *p ? (int)h + *p : 0;
        if (*slot != 0) {
            *slot = (int)h + *slot;
            n = (Node *)*slot;
            n->pC = (int)h + n->pC;
            n = (Node *)*slot;
            if (n->p10)
                n->p10 = (int)h + n->p10;
            n = (Node *)*slot;
            if (n->p14)
                n->p14 = (int)h + n->p14;
            n = (Node *)*slot;
            n->p8 = (int)h + n->p8;
        }
        next = k + 1;
        slot++;
        p++;
    }
    h->pC = (int)h + h->pC;
    h->p14 = (int)h + h->p14;
    return 1;
}
