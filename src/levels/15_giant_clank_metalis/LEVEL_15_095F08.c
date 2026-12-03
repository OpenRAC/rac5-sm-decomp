/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_00151330[];
extern int D_00151338[];
extern void (*D_0023FDE0[])(int, struct Slot_0B56C0 *);

void func_095F08(int player_index)
{
    D_00151330[player_index] = 0;
    D_00151338[player_index] = 0;
    D_0023FDE0[player_index] = 0;
}
