/* RAC5 role
 * Symbol: func_09C1A8
 * Name: DrawSpriteList
 * Kind: descriptive
 * Subsystem: User interface / Sprites
 * Confidence: medium
 * Behavior: Draws every sprite of one list from the loaded sprite bank at
 *   the origin with unit scale, using the given color and rotation. A
 *   nonnegative global override replaces the requested list number. Nothing is
 *   drawn when no bank is loaded, the bank's list flag is clear or the list
 *   number is out of range.
 * Evidence: The bank pointer D_001AB24C and its format flag D_001AB236 are
 *   the ones used by the other bank lookups, D_001A6608 replaces the index
 *   unless it is -1, and each sprite number of the list goes to func_09CB00.
 *   The meaning of the extra words skipped in the flagged format is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x09C1A8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x09C1A8 */
extern char *D_001AB24C;
extern unsigned char D_001AB236;
extern int D_001A6608;
extern void func_09CB00(int id, int flags, int x, int y, float scale_x, float scale_y, float depth, unsigned int color, float angle);

static __inline__ void DrawAtOrigin(int id, unsigned int color, float angle)
{
    func_09CB00(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, color, angle);
}

void func_09C1A8(int list, unsigned int color, float angle)
{
    char *bank;
    int *p;
    unsigned int i;
    unsigned int n;
    unsigned int flag;
    unsigned int count;
    unsigned int skip;

    bank = D_001AB24C;
    if (bank == 0) {
        return;
    }
    flag = *(unsigned int *)(bank + 4) & 1;
    D_001AB236 = flag;
    if (D_001A6608 != -1) {
        list = D_001A6608;
    }
    if (*(unsigned int *)(bank + 4) & 2) {
        p = (int *)(bank + 0x10);
        if (D_001AB236) {
            p = (int *)(bank + 0x14);
        }
        count = *p++;
        if (list < count) {
            p = (int *)p[list];
            if (D_001AB236) {
                p++;
            }
            if (D_001AB236) {
                skip = *p++;
                p += skip;
            }
            if (D_001AB236) {
                p++;
            }
            n = *p++;
            for (i = 0; i < n; i++) {
                DrawAtOrigin(p[i], color, angle);
            }
        }
    }
}
