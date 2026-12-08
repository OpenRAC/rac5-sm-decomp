typedef struct {
    unsigned char pad_00[0x58];
    const int *state;
} Actor;

extern float func_083888(int actor, int handle, int effect);

void func_1D3B00(Actor *actor)
{
    func_083888((int)actor, *actor->state, 0x3E);
}
