/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_001E64B0[];
extern int D_001E64B8[];
extern void (*D_0030FD20[])(int, struct Slot_0B56C0 *);

void func_0B2C18(int player_index)
{
    D_001E64B0[player_index] = 0;
    D_001E64B8[player_index] = 0;
    D_0030FD20[player_index] = 0;
}
