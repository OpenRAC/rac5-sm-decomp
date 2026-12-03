/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_001AB8B0[];
extern int D_001AB8B8[];
extern void (*D_00276660[])(int, struct Slot_0B56C0 *);

void func_0A41C0(int player_index)
{
    D_001AB8B0[player_index] = 0;
    D_001AB8B8[player_index] = 0;
    D_00276660[player_index] = 0;
}
