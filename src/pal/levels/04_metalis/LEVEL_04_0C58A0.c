/* RAC5 role
 * Symbol: func_0C58A0
 * Name: RefreshOptionLabels
 * Kind: descriptive
 * Subsystem: Frontend / Options
 * Confidence: medium
 * Behavior: Updates four binary option labels and the audio mode label in
 *   slot 6.
 * Evidence: func_0BF120 receives keys 0x1608 or 0x1609 and a value indexed by
 *   the field at 0x50. The wording is unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0C6568
 */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int **base;
    u32 count;
} Set;

extern u8 *D_0020D12C;
extern Set D_00217798;
extern u32 D_00217848[];

extern int func_0BF120(Set *set, u32 index, int stride, int value, int flag);

void func_0C58A0(void)
{
    Set *set = &D_00217798;
    func_0BF120(set, 0, 1,
                *(int *)(D_0020D12C + 0x0C) ? 0x1608 : 0x1609, 0);
    func_0BF120(set, 3, 1,
                *(int *)(D_0020D12C + 0x10) ? 0x1608 : 0x1609, 0);
    func_0BF120(set, 4, 1,
                *(int *)(D_0020D12C + 0x14) ? 0x1608 : 0x1609, 0);
    func_0BF120(set, 5, 1,
                *(int *)(D_0020D12C + 0x20) ? 0x1608 : 0x1609, 0);

    func_0BF120(set, 6, 1, D_00217848[*(u32 *)(D_0020D12C + 0x50)], 0);
}
