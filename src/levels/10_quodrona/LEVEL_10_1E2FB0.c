struct TrackedOffset;

typedef struct {
    unsigned char pad_00[0x44];
    unsigned char offset_storage[0x1C];
} PointerView;

typedef struct {
    unsigned char pad_00[0x58];
    PointerView *state;
} Actor;

extern void func_08C9E8(struct TrackedOffset *offset, Actor *actor);

void func_1E2FB0(Actor *actor)
{
    func_08C9E8((struct TrackedOffset *)actor->state->offset_storage, actor);
}
