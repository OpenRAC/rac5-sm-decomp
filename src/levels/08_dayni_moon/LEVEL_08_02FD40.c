/* RAC5 role
 * Symbol: func_02FD40
 * Name: SelectStreamBank
 * Kind: descriptive
 * Subsystem: Audio / Streaming
 * Confidence: medium
 * Behavior: Selects the stream bank entry for an index. It clears the stored
 *   current index, pauses and synchronises the ATRAC streams, and clears a
 *   reload flag when the index was already active. Otherwise it sets the flag,
 *   fills in the missing sizes of the entry's one or two resources and loads
 *   them into the bank buffer at offsets 0 and 0x84000. It returns 0 when a
 *   rounded size exceeds 0x84000 or 0x5000 bytes, and 1 after storing the
 *   index and the caller's flag.
 * Evidence: SND_PauseAndSyncATRAC is a named import; func_142F78 returns an
 *   item size from the container D_00281A90 and func_1431D0 loads an item to a
 *   destination with a size limit. The names of the bank and entry structures
 *   and the use of D_0028229D are unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x02FD40; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x02FD40 */
struct Entry {
    int w_00;
    int w_04;
    char pad_08[0x10 - 0x08];
    unsigned int w_10;
    unsigned int w_14;
};

struct Bank {
    char pad_00[0x2D4];
    struct Entry *p_2D4;
    char pad_2D8[4];
    int w_2DC;
    signed char b_2E0;
};

extern struct Bank *D_00280628;
extern int D_0023D0FC[1];
extern unsigned char D_0028229C;
extern unsigned char D_0028229D;
extern char D_00281A90[];

extern void SND_PauseAndSyncATRAC(int a) __asm__("SND_PauseAndSyncATRAC__Fi");
extern void *func_142F78(char *pool, int id);
extern void *func_1431D0(char *pool, int id, void *dst, unsigned int limit);

int func_02FD40(int idx, int flag)
{
    signed char old;
    struct Entry *e;
    int base;
    int base2;

    old = D_00280628->b_2E0;
    D_00280628->b_2E0 = -1;
    D_0023D0FC[0] = -1;
    base = D_00280628->w_2DC;
    base2 = base + 0x84000;
    e = &D_00280628->p_2D4[idx];
    SND_PauseAndSyncATRAC(-1);
    if (old == idx) {
        D_0028229C = 0;
    } else {
        D_0028229C = 1;
        if (e->w_10 == 0) {
            e->w_10 = (unsigned int)func_142F78(D_00281A90, e->w_00);
            if (((e->w_10 + 0x7FF) & ~0x7FFu) > 0x84000) {
                goto fail;
            }
        }
        func_1431D0(D_00281A90, e->w_00, (void *)base, 0x84000);
        if (e->w_04 != 0) {
            if (e->w_14 == 0) {
                e->w_14 = (unsigned int)func_142F78(D_00281A90, e->w_04);
                if (((e->w_14 + 0x7FF) & ~0x7FFu) > 0x5000) {
                fail:
                    return 0;
                }
            }
            func_1431D0(D_00281A90, e->w_04, (void *)base2, 0x5000);
        }
    }
    D_0023D0FC[0] = idx;
    D_0028229D = flag;
    return 1;
}
