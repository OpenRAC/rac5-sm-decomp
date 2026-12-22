/* RAC5 role
 * Symbol: func_08F370
 * Name: DrawSpriteList
 * Kind: descriptive
 * Subsystem: User interface / Sprites
 * Confidence: medium
 * Behavior: Draws every sprite of one list from the loaded sprite bank at
 *   the origin with unit scale, using the given color and rotation. A
 *   nonnegative global override replaces the requested list number. Nothing is
 *   drawn when no bank is loaded, the bank's list flag is clear or the list
 *   number is out of range.
 * Evidence: The bank pointer D_00150A8C and its format flag D_00150A76 are
 *   the ones used by the other bank lookups, D_0014BE48 replaces the index
 *   unless it is -1, and each sprite number of the list goes to func_08FCC8.
 *   The meaning of the extra words skipped in the flagged format is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x08F370; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x08F370 */
extern char *D_00150A8C;
extern unsigned char D_00150A76;
extern int D_0014BE48;
extern void func_08FCC8(int id, int flags, int x, int y, float scale_x, float scale_y, float depth, unsigned int color, float angle);

static __inline__ void DrawAtOrigin(int id, unsigned int color, float angle)
{
    func_08FCC8(id, 0, 0, 0, 1.0f, 1.0f, 0.0f, color, angle);
}

void func_08F370(int list, unsigned int color, float angle)
{
    char *bank;
    int *p;
    unsigned int i;
    unsigned int n;
    unsigned int flag;
    unsigned int count;
    unsigned int skip;

    bank = D_00150A8C;
    if (bank == 0) {
        return;
    }
    flag = *(unsigned int *)(bank + 4) & 1;
    D_00150A76 = flag;
    if (D_0014BE48 != -1) {
        list = D_0014BE48;
    }
    if (*(unsigned int *)(bank + 4) & 2) {
        p = (int *)(bank + 0x10);
        if (D_00150A76) {
            p = (int *)(bank + 0x14);
        }
        count = *p++;
        if (list < count) {
            p = (int *)p[list];
            if (D_00150A76) {
                p++;
            }
            if (D_00150A76) {
                skip = *p++;
                p += skip;
            }
            if (D_00150A76) {
                p++;
            }
            n = *p++;
            for (i = 0; i < n; i++) {
                DrawAtOrigin(p[i], color, angle);
            }
        }
    }
}
