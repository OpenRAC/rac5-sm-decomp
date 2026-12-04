/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_001FC6B0[];
extern int D_001FC6B8[];
extern void (*D_003285A0[])(int, struct Slot_0B56C0 *);

void func_0B5968(int player_index)
{
    D_001FC6B0[player_index] = 0;
    D_001FC6B8[player_index] = 0;
    D_003285A0[player_index] = 0;
}
