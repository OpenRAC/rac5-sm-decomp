/* LEVEL_01:0x172098 -- stores the result of a hash lookup in a global. */
extern int D_0020789C;
extern struct GDE_Sound *func_12A068(unsigned int value);

void func_172098(void)
{
    {
        struct GDE_Sound *resolved_sound = func_12A068(0xE5894BADu);
        D_0020789C = (int)resolved_sound;
    }
}
