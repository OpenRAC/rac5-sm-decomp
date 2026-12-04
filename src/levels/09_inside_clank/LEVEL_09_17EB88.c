/* LEVEL_09:0x17EB88 -- stores the hash lookup, fills the first record's two floats when it exists and stores the second lookup. */
extern int D_001F2484;
extern int D_001F2488;
extern struct GDE_Sound *func_123000(unsigned int value);

void func_17EB88(void)
{
    {
        struct GDE_Sound *resolved_sound = func_123000(0x75470382u);
        D_001F2484 = (int)resolved_sound;
    }
    if (D_001F2484 != 0) {
        *(float *)(D_001F2484 + 0x18) = 34.0f;
        *(float *)(D_001F2484 + 0x1C) = 39.0f;
    }
    {
        struct GDE_Sound *resolved_sound = func_123000(0x3219641Eu);
        D_001F2488 = (int)resolved_sound;
    }
}
