/* RAC5 role
 * Symbol: func_12B9A0
 * Name: RelocateResourceHeader
 * Kind: descriptive
 * Subsystem: Resources / Relocation
 * Confidence: high
 * Behavior: Checks the header tag 0x10001, four nonzero offsets and one of
 *   two supported resource types. It then adds the header address to the
 *   stored offsets of the section, its entry array, its six offsets, and the
 *   six optional nodes with their inner pointers. It returns 1 on success and
 *   0 when a check fails, before any field is changed.
 * Evidence: Every changed field receives the header address plus its old
 *   value, and the entry loop runs over the section's own count. The purpose
 *   of the two resource types 0x10000001 and 0x10000007 is still unknown. The
 *   callers pass an owner address as second argument that this function does
 *   not read.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x12B9A0, LEVEL_02.REL + 0x131D50,
 *   LEVEL_03.REL + 0x129C08 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x12B9A0 */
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

int func_12B9A0(Hdr *h, void *unusedOwner)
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
