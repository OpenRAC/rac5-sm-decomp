/* USA Metalis and Dayni Moon homing-pickup arrival callback.
 * The scene update reads the state byte in the record at actor data +0x5C.
 * Pinned GNU EE reproduces all 32 bytes in Metalis. The stock Dayni Moon
 * link differs only at the call word at +0xC. Reopen when the 116-byte
 * logging setter has accepted controls in both modules or a pair of
 * accepted callers establishes the same local call binding.
 */
struct Ent;

struct Target {
    char pad0[0x30];
    float pos[4];
    char pad40[0x18];
    unsigned char *data;
};

extern void func_1E7520(struct Ent *state, int mode);

void func_167780(struct Target *target, int mode)
{
    func_1E7520((struct Ent *)(target->data + 0x5C), mode);
}
