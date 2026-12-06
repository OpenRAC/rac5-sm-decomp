/* LEVEL_02:0x1A70B0 -- placement copy of LEVEL_01_191A00.c: resolves the four hashed keys of the table into their value slots. */
typedef struct GDE_Sound GDE_Sound;

typedef struct {
    unsigned int key;
    GDE_Sound *value;
} Entry;

extern Entry D_0021D758[4];
extern GDE_Sound *func_130418(unsigned int signature);

void func_1A70B0(void)
{
    unsigned int i;

    for (i = 0; i < 4; i++) {
        D_0021D758[i].value = func_130418(D_0021D758[i].key);
    }
}
