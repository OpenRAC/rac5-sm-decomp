/* RAC5 role
 * Symbol: func_01C360
 * Name: RefreshOptionLabels
 * Kind: descriptive
 * Subsystem: Frontend / Options
 * Confidence: medium
 * Behavior: Updates four binary option labels and the audio mode label in
 *   slot 6.
 * Evidence: func_0122E8 receives keys 0x1608 or 0x1609 and a value indexed by
 *   the field at 0x50. The wording is unknown.
 * Scope: SCES_550.19, FRONTEND.REL + 0x01D4B8
 */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int **base;
    u32 count;
} Set;

extern u8 *D_00027E9C;
extern Set D_00032528;
extern u32 D_000325E0[];

extern int func_0122E8(Set *set, u32 index, int stride, int value, int flag);

void func_01C360(void)
{
    Set *set = &D_00032528;
    func_0122E8(set, 0, 1,
                *(int *)(D_00027E9C + 0x0C) ? 0x1608 : 0x1609, 0);
    func_0122E8(set, 3, 1,
                *(int *)(D_00027E9C + 0x10) ? 0x1608 : 0x1609, 0);
    func_0122E8(set, 4, 1,
                *(int *)(D_00027E9C + 0x14) ? 0x1608 : 0x1609, 0);
    func_0122E8(set, 5, 1,
                *(int *)(D_00027E9C + 0x20) ? 0x1608 : 0x1609, 0);

    func_0122E8(set, 6, 1, D_000325E0[*(u32 *)(D_00027E9C + 0x50)], 0);
}
