/* Clear the indexed player's state and draw callback. */
struct Slot_0B56C0;

extern int D_0015BA30[];
extern int D_0015BA38[];
extern void (*D_0027E160[])(int, struct Slot_0B56C0 *);

void func_0A3F48(int player_index)
{
    D_0015BA30[player_index] = 0;
    D_0015BA38[player_index] = 0;
    D_0027E160[player_index] = 0;
}
