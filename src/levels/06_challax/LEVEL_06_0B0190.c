/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_001EB5B0[];
extern int D_001EB5B8[];
extern void (*D_00315320[])(int, struct Slot_0B56C0 *);

void func_0B0190(int player_index)
{
    D_001EB5B0[player_index] = 0;
    D_001EB5B8[player_index] = 0;
    D_00315320[player_index] = 0;
}
