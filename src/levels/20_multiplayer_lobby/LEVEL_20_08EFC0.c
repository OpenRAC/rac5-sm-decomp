/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_0010CE10[];
extern int D_0010CE18[];
extern void (*D_00199D20[])(int, struct Slot_0B56C0 *);

void func_08EFC0(int player_index)
{
    D_0010CE10[player_index] = 0;
    D_0010CE18[player_index] = 0;
    D_00199D20[player_index] = 0;
}
