/* USA Metalis and Dayni Moon homing-arrival callback for the state at +0xA8.
 * The pinned GNU EE object links all 32 bytes in Metalis. With the stock
 * resolver, the Dayni Moon link differs at +0xC. The accepted timer-setting callee copies support the Dayni Moon local binding.
 */
struct Ent;

struct Target {
    char pad0[0x30];
    float pos[4];
    char pad40[0x18];
    unsigned char *data;
};

extern void func_1E77A8(struct Ent *state, int mode);

void func_17C210(struct Target *target, int mode)
{
    func_1E77A8((struct Ent *)(target->data + 0xA8), mode);
}
