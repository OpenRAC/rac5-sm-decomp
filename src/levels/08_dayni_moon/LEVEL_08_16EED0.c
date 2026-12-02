/* USA LEVEL_08:0x16EED0. Arrival callback.
 * The pinned isolated link reproduces all 32 bytes. Verify the
 * address-taken boundary and local callee in a complete module gate.
 */
struct Ent;

typedef struct {
    unsigned char unknown[0x58];
    unsigned char *data;
} CallbackActor;

extern void func_20F0F0(struct Ent *state, int next_state);

void func_16EED0(CallbackActor *actor, int next_state)
{
    func_20F0F0((struct Ent *)(actor->data + 0x48), next_state);
}
