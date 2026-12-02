/* USA Metalis and Dayni Moon homing-arrival callback for the state at +0xAC.
 * The pinned GNU EE object links all 32 bytes in Metalis. With the stock
 * resolver, the Dayni Moon link differs at +0xC. The Dayni Moon link needs an accepted control for the logging setter.
 */
struct Ent;

struct Target {
    char pad0[0x30];
    float pos[4];
    char pad40[0x18];
    unsigned char *data;
};

extern void func_1E7520(struct Ent *state, int mode);

void func_166ED8(struct Target *target, int mode)
{
    func_1E7520((struct Ent *)(target->data + 0xAC), mode);
}
