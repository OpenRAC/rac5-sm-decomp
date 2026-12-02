/* USA LEVEL_08:0x16EED0. Arrival callback.
 * The pinned isolated link reproduces all 32 bytes. Verify the
 * address-taken boundary and local callee in a complete module gate.
 */
struct Ent;

struct Target {
    char pad0[0x30];
    float pos[4];
    char pad40[0x18];
    unsigned char *data;
};

extern void func_20F0F0(struct Ent *state, int next_state);

void func_16EED0(struct Target *target, int next_state)
{
    func_20F0F0((struct Ent *)(target->data + 0x48), next_state);
}
