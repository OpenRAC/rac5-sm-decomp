/* USA LEVEL_16.REL at 0x122EB0. Rotates the five preview slots backward and updates the selected tint.
 * Measured with pinned / gnu-ee-trial and the default compiler flags.
 * Isolated link produces 440 of 408 bytes with 105 differing words. First difference at +0x4.
 * Resolve the original unsigned index expressions and the slot layout at the preview initializer call.
 */

typedef struct {
    unsigned char pad[0x8C];
    float position;
    unsigned char pad90[0x10];
    unsigned int tint;
    unsigned char pad_a4[0x5C];
} Preview;

extern unsigned int D_001BC900[2];
extern unsigned int D_001BC908[2];
extern float D_001BC910[2];
extern unsigned int D_001B4C84;
extern float D_001BC9A0;
extern Preview D_002E2040[2][5];
extern int func_122AE8(Preview *preview, unsigned int index);

void func_122EB0(unsigned int player)
{
    unsigned int next;
    unsigned int slot;
    int i;
    Preview *preview;

    next = (D_001BC908[player] + D_001B4C84 - 1) % D_001B4C84;
    D_001BC908[player] = next;
    slot = (D_001BC900[player] + 4) % 5;
    D_001BC900[player] = slot;
    func_122AE8(&D_002E2040[player][slot], (next + D_001B4C84 - 2) % D_001B4C84);
    slot = D_001BC900[player];
    for (i = 0; i < 5; ++i) {
        preview = &D_002E2040[player][(slot + i) % 5];
        preview->position = 0.0f + (i - 2) * 0.8f;
        preview->tint = 0x80808080u;
    }
    slot = (D_001BC900[player] + 2) % 5;
    D_001BC910[player] = -D_001BC9A0;
    D_002E2040[player][slot].tint = 0xFFFFFFFFu;
}
