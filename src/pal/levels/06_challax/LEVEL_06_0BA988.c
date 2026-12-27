/* RAC5 role
 * Symbol: func_0BA988
 * Name: RefreshOptionLabels
 * Kind: descriptive
 * Subsystem: Frontend / Options
 * Confidence: medium
 * Behavior: Updates four binary option labels and the audio mode label in
 *   slot 6.
 * Evidence: func_0B4240 receives keys 0x1608 or 0x1609 and a value indexed by
 *   the field at 0x50. The wording is unknown.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0BB640
 */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int **base;
    u32 count;
} Set;

extern u8 *D_001E2EAC;
extern Set D_001ED1D8;
extern u32 D_001ED288[];

extern int func_0B4240(Set *set, u32 index, int stride, int value, int flag);

void func_0BA988(void)
{
    Set *set = &D_001ED1D8;
    func_0B4240(set, 0, 1,
                *(int *)(D_001E2EAC + 0x0C) ? 0x1608 : 0x1609, 0);
    func_0B4240(set, 3, 1,
                *(int *)(D_001E2EAC + 0x10) ? 0x1608 : 0x1609, 0);
    func_0B4240(set, 4, 1,
                *(int *)(D_001E2EAC + 0x14) ? 0x1608 : 0x1609, 0);
    func_0B4240(set, 5, 1,
                *(int *)(D_001E2EAC + 0x20) ? 0x1608 : 0x1609, 0);

    func_0B4240(set, 6, 1, D_001ED288[*(u32 *)(D_001E2EAC + 0x50)], 0);
}
