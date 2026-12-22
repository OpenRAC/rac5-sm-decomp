/* RAC5 role
 * Symbol: func_1E7A3E0
 * Name: SortParticleGroups
 * Kind: descriptive
 * Subsystem: Particles / Draw order
 * Confidence: high
 * Behavior: Sorts the registered particle groups by key and stores their
 *   original indices in sorted order. Clears the flag that asks for a new
 *   sort.
 * Evidence: PAR_PostInit__Fv and PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib
 *   call this body. qsort orders pairs of key and index with
 *   par_compare_group_keys_01E7A3A0.
 * Scope: SCUS_976.15, BOOT 0x01E7A3E0, one placement
 */

/* USA boot 0x01E7A3E0, 180 bytes. The table holds up to 32 groups of 0x28
 * bytes.
 */
struct g7_entry {
    int key;
    char rest[0x24];
};

struct g7_state {
    char pad0[0x3C];
    struct g7_entry entries[32];
    unsigned int count;
    unsigned short idx[64];
    char pad1[9];
    unsigned char flag;
};

extern struct g7_state D_01F695A8;
extern void qsort(void *base, unsigned int n, unsigned int size,
                  int (*cmp)(const void *, const void *));
extern int par_compare_group_keys_01E7A3A0(const void *a, const void *b);

void func_1E7A3E0(void)
{
    int buf[64];
    unsigned int i;
    unsigned int j;
    unsigned int n1;
    unsigned int n2;

    n1 = D_01F695A8.count;
    for (i = 0; i != n1; i++) {
        buf[i * 2] = D_01F695A8.entries[i].key;
        buf[i * 2 + 1] = (int)i;
    }
    qsort(buf, D_01F695A8.count, 8, par_compare_group_keys_01E7A3A0);
    n2 = D_01F695A8.count;
    for (j = 0; j != n2; j++)
        D_01F695A8.idx[j] = (unsigned short)buf[j * 2 + 1];
    D_01F695A8.flag = 0;
}
