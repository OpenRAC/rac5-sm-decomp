/* RAC5 role
 * Symbol: func_0AEA68
 * Name: RefreshOptionLabels
 * Kind: descriptive
 * Subsystem: Frontend / Options
 * Confidence: medium
 * Behavior: Updates four binary option labels and the audio mode label in
 *   slot 6.
 * Evidence: func_0A7ED0 receives keys 0x1608 or 0x1609 and a value indexed by
 *   the field at 0x50. The wording is unknown.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0AF6C8
 */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int **base;
    u32 count;
} Set;

extern u8 *D_001950B4;
extern Set D_0019F950;
extern u32 D_0019FA00[];

extern int func_0A7ED0(Set *set, u32 index, int stride, int value, int flag);

void func_0AEA68(void)
{
    Set *set = &D_0019F950;
    func_0A7ED0(set, 0, 1,
                *(int *)(D_001950B4 + 0x0C) ? 0x1608 : 0x1609, 0);
    func_0A7ED0(set, 3, 1,
                *(int *)(D_001950B4 + 0x10) ? 0x1608 : 0x1609, 0);
    func_0A7ED0(set, 4, 1,
                *(int *)(D_001950B4 + 0x14) ? 0x1608 : 0x1609, 0);
    func_0A7ED0(set, 5, 1,
                *(int *)(D_001950B4 + 0x20) ? 0x1608 : 0x1609, 0);

    func_0A7ED0(set, 6, 1, D_0019FA00[*(u32 *)(D_001950B4 + 0x50)], 0);
}
