/* RAC5 role
 * Symbol: func_0AE500
 * Name: RefreshOptionLabels
 * Kind: descriptive
 * Subsystem: Frontend / Options
 * Confidence: medium
 * Behavior: Updates four binary option labels and the audio mode label in
 *   slot 6.
 * Evidence: func_0A7968 receives keys 0x1608 or 0x1609 and a value indexed by
 *   the field at 0x50. The wording is unknown.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0AF160
 */

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int **base;
    u32 count;
} Set;

extern u8 *D_001A2F34;
extern Set D_001AD7D0;
extern u32 D_001AD880[];

extern int func_0A7968(Set *set, u32 index, int stride, int value, int flag);

void func_0AE500(void)
{
    Set *set = &D_001AD7D0;
    func_0A7968(set, 0, 1,
                *(int *)(D_001A2F34 + 0x0C) ? 0x1608 : 0x1609, 0);
    func_0A7968(set, 3, 1,
                *(int *)(D_001A2F34 + 0x10) ? 0x1608 : 0x1609, 0);
    func_0A7968(set, 4, 1,
                *(int *)(D_001A2F34 + 0x14) ? 0x1608 : 0x1609, 0);
    func_0A7968(set, 5, 1,
                *(int *)(D_001A2F34 + 0x20) ? 0x1608 : 0x1609, 0);

    func_0A7968(set, 6, 1, D_001AD880[*(u32 *)(D_001A2F34 + 0x50)], 0);
}
