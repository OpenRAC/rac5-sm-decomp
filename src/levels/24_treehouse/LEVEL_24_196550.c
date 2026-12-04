/* LEVEL_24:0x196550 -- placement copy of LEVEL_04_1C7928.c: looks up the record for one fixed key, keeps it in a global and sets its two limits. */
extern int D_001D9D74;
extern struct GDE_Sound *func_11FB68(unsigned int value);

void func_196550(void)
{
    {
        struct GDE_Sound *resolved_sound = func_11FB68(0x27b9d697u);
        D_001D9D74 = (int)resolved_sound;
    }
    if (D_001D9D74 != 0) {
        *(float *)(D_001D9D74 + 0x18) = 1000.0f;
        *(float *)(D_001D9D74 + 0x1c) = 10000.0f;
    }
}
