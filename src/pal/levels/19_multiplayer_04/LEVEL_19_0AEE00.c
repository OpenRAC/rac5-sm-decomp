/* RAC5 role
 * Symbol: func_0AEE00
 * Name: RefreshOptionLabels
 * Kind: descriptive
 * Subsystem: Frontend / Options
 * Confidence: medium
 * Behavior: Updates four binary option labels and the audio mode label in
 *   slot 6.
 * Evidence: func_0A8268 receives keys 0x1608 or 0x1609 and a value indexed by
 *   the field at 0x50. The wording is unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0AFA60
 */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int **base;
    u32 count;
} Set;

extern u8 *D_001A2C34;
extern Set D_001AD4D0;
extern u32 D_001AD580[];

extern int func_0A8268(Set *set, u32 index, int stride, int value, int flag);

void func_0AEE00(void)
{
    Set *set = &D_001AD4D0;
    func_0A8268(set, 0, 1,
                *(int *)(D_001A2C34 + 0x0C) ? 0x1608 : 0x1609, 0);
    func_0A8268(set, 3, 1,
                *(int *)(D_001A2C34 + 0x10) ? 0x1608 : 0x1609, 0);
    func_0A8268(set, 4, 1,
                *(int *)(D_001A2C34 + 0x14) ? 0x1608 : 0x1609, 0);
    func_0A8268(set, 5, 1,
                *(int *)(D_001A2C34 + 0x20) ? 0x1608 : 0x1609, 0);

    func_0A8268(set, 6, 1, D_001AD580[*(u32 *)(D_001A2C34 + 0x50)], 0);
}
