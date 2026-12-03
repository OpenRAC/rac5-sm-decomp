/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_00215B70[];
extern int D_00215B78[];
extern void (*D_00342DA0[])(int, struct Slot_0B56C0 *);

void func_0BB170(int player_index)
{
    D_00215B70[player_index] = 0;
    D_00215B78[player_index] = 0;
    D_00342DA0[player_index] = 0;
}
