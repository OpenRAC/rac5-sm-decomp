/* USA Metalis and Dayni Moon callback for the state record at offset 0xAC. */
extern void func_1E7520(char *state, int mode);

void func_166ED8(char *object, int mode)
{
    char *state = *(char **)(object + 0x58);

    func_1E7520(state + 0xAC, mode);
}

/* The pinned compiler links all 32 bytes at Metalis. Dayni Moon differs at +0xC with the default resolver.
 * A site-checked link is exact there using func_20F0F0. Retry when the level-local setter binding is reviewed.
 */
