/* RAC5 role
 * Symbol: func_0B0AA8
 * Name: DrawSpriteList
 * Kind: descriptive
 * Subsystem: User interface / Sprites
 * Confidence: medium
 * Behavior: Draws every sprite of one list from the loaded sprite bank at
 *   the origin with unit scale, using the given color and rotation. A
 *   nonnegative global override replaces the requested list number. Nothing is
 *   drawn when no bank is loaded, the bank's list flag is clear or the list
 *   number is out of range.
 * Evidence: The bank pointer D_0021010C and its format flag D_002100F6 are
 *   the ones used by the other bank lookups, D_0020B4C8 replaces the index
 *   unless it is -1, and each sprite number of the list goes to func_0B1400.
 *   The meaning of the extra words skipped in the flagged format is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B0AA8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B0AA8 */
extern char *D_0021010C;
extern unsigned char D_002100F6;
extern int D_0020B4C8;
extern void func_0B1400(int id, int flags, int x, int y, float scale_x, float scale_y, float depth, unsigned int color, float angle);

static __inline__ void DrawAtOrigin(int id, unsigned int color, float angle)
{
    func_0B1400(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, color, angle);
}

void func_0B0AA8(int list, unsigned int color, float angle)
{
    char *bank;
    int *p;
    unsigned int i;
    unsigned int n;
    unsigned int flag;
    unsigned int count;
    unsigned int skip;

    bank = D_0021010C;
    if (bank == 0) {
        return;
    }
    flag = *(unsigned int *)(bank + 4) & 1;
    D_002100F6 = flag;
    if (D_0020B4C8 != -1) {
        list = D_0020B4C8;
    }
    if (*(unsigned int *)(bank + 4) & 2) {
        p = (int *)(bank + 0x10);
        if (D_002100F6) {
            p = (int *)(bank + 0x14);
        }
        count = *p++;
        if (list < count) {
            p = (int *)p[list];
            if (D_002100F6) {
                p++;
            }
            if (D_002100F6) {
                skip = *p++;
                p += skip;
            }
            if (D_002100F6) {
                p++;
            }
            n = *p++;
            for (i = 0; i < n; i++) {
                DrawAtOrigin(p[i], color, angle);
            }
        }
    }
}
