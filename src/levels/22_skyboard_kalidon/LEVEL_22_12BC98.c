/* LEVEL_22:0x12BC98 -- placement copy of LEVEL_03_18DB10.c: stores the result of a hashed lookup in a global. */
extern int D_0016683C;
extern struct GDE_Sound *func_100C58(unsigned int);

void func_12BC98(void)
{
    {
        struct GDE_Sound *resolved_sound = func_100C58(0x2B073BA2u);
        D_0016683C = (int)resolved_sound;
    }
}
