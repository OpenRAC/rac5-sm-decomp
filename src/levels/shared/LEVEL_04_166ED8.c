/* USA Metalis and Dayni Moon callback for the state record at offset 0xAC. */
struct Ent;

extern void func_1E7520(struct Ent *state, int mode);

void func_166ED8(char *object, int mode)
{
    char *state = *(char **)(object + 0x58);

    func_1E7520((struct Ent *)(state + 0xAC), mode);
}
