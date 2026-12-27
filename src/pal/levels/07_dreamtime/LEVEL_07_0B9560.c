/* RAC5 role
 * Symbol: func_0B9560
 * Name: UpdateCounterPanel
 * Kind: descriptive
 * Subsystem: HUD / Counter
 * Confidence: high
 * Behavior: Steps the panel fade and reduces its scale boost by 0.2 down to zero.
 *   Requests another 75 units when the count reaches two outside states 15 and 21 to
 *   23.
 * Evidence: func_0B93B0 advances the fade. func_0B9648 uses D_00210C98 to scale the
 *   counter.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0BA218
 */
typedef struct {
    int w0;
    char pad04[0x0C - 0x04];
    int wC;
    char pad10[0x38 - 0x10];
} Slot;

typedef struct {
    char pad00[0x1C6C];
    int state;
} Game;

extern Slot D_00210BB8[];
extern float D_00210C98[];
extern Game *D_002082AC;

extern void func_0B93B0(Slot *slot);
extern int func_0289B0(void);
extern void func_0B9048(int index, int value);

void func_0B9560(int index)
{
    Slot *s;

    s = &D_00210BB8[index];
    func_0B93B0(s);
    s->w0 = s->wC;
    D_00210C98[index] -= 0.2f;
    if (D_00210C98[index] < 0.0f) {
        D_00210C98[index] = 0.0f;
    }
    if ((unsigned int)func_0289B0() < 2) {
        return;
    }
    switch (D_002082AC->state) {
    case 15:
    case 21:
    case 22:
    case 23:
        break;
    default:
        func_0B9048(index, 0x4B);
        break;
    }
}
