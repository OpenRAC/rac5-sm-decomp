/* LEVEL_24:0x1709C8 -- placement copy of LEVEL_04_19A5A8.c: stores the id looked up for a fixed hash into a global. */
extern int D_001D96CC;
extern struct GDE_Sound *func_11FB68(unsigned int value);

void func_1709C8(void)
{
    {
        struct GDE_Sound *resolved_sound = func_11FB68(0x8BE62A0Bu);
        D_001D96CC = (int)resolved_sound;
    }
}
