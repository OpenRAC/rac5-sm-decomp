/* RAC5 role
 * Symbol: func_107B70
 * Name: DisableLauncherRanges
 * Kind: descriptive
 * Subsystem: Moby / Launcher state
 * Confidence: medium
 * Behavior: Sets the launcher flag, starts a 75 frame timer and puts both range records
 *   out of reach.
 * Evidence: UpdatePresetLauncher uses this path. Each call to func_0FE8B8 sets two values
 *   to 1e30. The units of the ranges are unclear.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x108DB0
 */
typedef struct {
    char pad0[0x0D];
    char flag;
    char pad1[0xA];
    float value;
    char pad2[0x398 - 0x1C];
    char sub1[0x30];
    char sub2[0x100];
} Obj;

void func_0FE8B8(void *p);

void func_107B70(Obj *a0)
{
    a0->flag = 1;
    a0->value = 75.0f;
    func_0FE8B8(a0->sub1);
    func_0FE8B8(a0->sub2);
}
