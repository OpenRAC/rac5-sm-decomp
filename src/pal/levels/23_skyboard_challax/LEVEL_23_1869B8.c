/* RAC5 role
 * Symbol: func_1869B8
 * Name: HandleCatatoniaPrompt
 * Kind: descriptive
 * Subsystem: Level logic
 * Confidence: medium
 * Behavior: Offers text 0x1724 while the player is inside the trigger. A press of 0x1000
 *   requests a transition with arguments 5 and 1.
 * Evidence: SelfInflictedCatatonia.update calls this in state 1. func_07AF58 tests the
 *   position before input is read. The destination is uncertain.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x187DB8
 */
typedef struct {
    int f_00;
} Rec;

typedef struct {
    char pad_00[0x54];
    Rec *f_54;
} Obj;

extern int func_018F18();
struct TriggerVolume;
extern int func_07AF58(const struct TriggerVolume *volume, const float *point);
extern int func_123C28(int a0);
extern void func_0AC270(void *a0, void *a1, void *a2, void *a3);
extern int func_07DE48(int a0);
extern int func_0193B8(int a0, int a1);

void func_1869B8(Obj *a0)
{
    Rec *s0;
    int v;
    int w;

    s0 = a0->f_54;
    v = func_018F18();
    if (func_07AF58((const struct TriggerVolume *)s0->f_00, (const float *)v) == 0) {
        return;
    }
    w = func_123C28(0x1724);
    func_0AC270(0, (void *)w, 0, 0);
    if ((func_07DE48(2) & 0x1000) != 0) {
        func_0193B8(5, 1);
    }
}
