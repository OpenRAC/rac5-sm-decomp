/* RAC5 role
 * Symbol: func_0A06D0
 * Name: RefreshOptionLabels
 * Kind: descriptive
 * Subsystem: Frontend / Options
 * Confidence: medium
 * Behavior: Updates four binary option labels and the audio mode label in
 *   slot 6.
 * Evidence: func_099F88 receives keys 0x1608 or 0x1609 and a value indexed by
 *   the field at 0x50. The wording is unknown.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A12E8
 */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int **base;
    u32 count;
} Set;

extern u8 *D_00148C2C;
extern Set D_00152F58;
extern u32 D_00153008[];

extern int func_099F88(Set *set, u32 index, int stride, int value, int flag);

void func_0A06D0(void)
{
    Set *set = &D_00152F58;
    func_099F88(set, 0, 1,
                *(int *)(D_00148C2C + 0x0C) ? 0x1608 : 0x1609, 0);
    func_099F88(set, 3, 1,
                *(int *)(D_00148C2C + 0x10) ? 0x1608 : 0x1609, 0);
    func_099F88(set, 4, 1,
                *(int *)(D_00148C2C + 0x14) ? 0x1608 : 0x1609, 0);
    func_099F88(set, 5, 1,
                *(int *)(D_00148C2C + 0x20) ? 0x1608 : 0x1609, 0);

    func_099F88(set, 6, 1, D_00153008[*(u32 *)(D_00148C2C + 0x50)], 0);
}
