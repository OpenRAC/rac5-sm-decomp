/* LEVEL_02:0x184540 -- stores the handle looked up for one fixed key. */
typedef struct GDE_Sound GDE_Sound;

extern GDE_Sound *D_0021C93C;
extern GDE_Sound *func_130418(unsigned int signature);

void func_184540(void)
{
    D_0021C93C = func_130418(0x0840ba74u);
}
