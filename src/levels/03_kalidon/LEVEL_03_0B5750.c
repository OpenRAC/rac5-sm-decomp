/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_00214D30[];
extern int D_00214D38[];
extern void (*D_00343420[])(int, struct Slot_0B56C0 *);

void func_0B5750(int player_index)
{
    D_00214D30[player_index] = 0;
    D_00214D38[player_index] = 0;
    D_00343420[player_index] = 0;
}
