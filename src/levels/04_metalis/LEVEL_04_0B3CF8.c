/* RAC5 role
 * Symbol: func_0B3CF8
 * Name: DrawSpriteList
 * Kind: descriptive
 * Subsystem: User interface / Sprites
 * Confidence: medium
 * Behavior: Draws every sprite of one list from the loaded sprite bank at
 *   the origin with unit scale, using the given color and rotation. A
 *   nonnegative global override replaces the requested list number. Nothing is
 *   drawn when no bank is loaded, the bank's list flag is clear or the list
 *   number is out of range.
 * Evidence: The bank pointer D_002152CC and its format flag D_002152B6 are
 *   the ones used by the other bank lookups, D_00210688 replaces the index
 *   unless it is -1, and each sprite number of the list goes to func_0B4650.
 *   The meaning of the extra words skipped in the flagged format is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0B3CF8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0B3CF8 */
extern char *D_002152CC;
extern unsigned char D_002152B6;
extern int D_00210688;
extern void func_0B4650(int id, int flags, int x, int y, float scale_x, float scale_y, float depth, unsigned int color, float angle);

static __inline__ void DrawAtOrigin(int id, unsigned int color, float angle)
{
    func_0B4650(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, color, angle);
}

void func_0B3CF8(int list, unsigned int color, float angle)
{
    char *bank;
    int *p;
    unsigned int i;
    unsigned int n;
    unsigned int flag;
    unsigned int count;
    unsigned int skip;

    bank = D_002152CC;
    if (bank == 0) {
        return;
    }
    flag = *(unsigned int *)(bank + 4) & 1;
    D_002152B6 = flag;
    if (D_00210688 != -1) {
        list = D_00210688;
    }
    if (*(unsigned int *)(bank + 4) & 2) {
        p = (int *)(bank + 0x10);
        if (D_002152B6) {
            p = (int *)(bank + 0x14);
        }
        count = *p++;
        if (list < count) {
            p = (int *)p[list];
            if (D_002152B6) {
                p++;
            }
            if (D_002152B6) {
                skip = *p++;
                p += skip;
            }
            if (D_002152B6) {
                p++;
            }
            n = *p++;
            for (i = 0; i < n; i++) {
                DrawAtOrigin(p[i], color, angle);
            }
        }
    }
}
