/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_001CD330[];
extern int D_001CD338[];
extern void (*D_002F4460[])(int, struct Slot_0B56C0 *);

void func_0AF1F8(int player_index)
{
    D_001CD330[player_index] = 0;
    D_001CD338[player_index] = 0;
    D_002F4460[player_index] = 0;
}
