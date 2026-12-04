/* LEVEL_04:0x1B7808 -- placement copy of LEVEL_01_1AB830.c: stores the result of func_1364E8 for a fixed key (0xDA845AEE) in a global, then calls func_172630. */
extern int D_002223EC;
extern struct GDE_Sound *func_1364E8(unsigned int value);
extern void func_172630(void);

void func_1B7808(void)
{
    {
        struct GDE_Sound *resolved_sound = func_1364E8(0xDA845AEEu);
        D_002223EC = (int)resolved_sound;
    }
    func_172630();
}
