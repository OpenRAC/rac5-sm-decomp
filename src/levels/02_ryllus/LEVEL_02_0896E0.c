/* LEVEL_02:0x0896E0 -- placement copy of LEVEL_01_082CD8.c: latches a one-time result word into a global, then stores it through the second argument when a status check passes. */


typedef struct GDE_Sound GDE_Sound;
struct Obj;

extern unsigned char D_0020B1C0;
extern GDE_Sound *D_0020B1BC;

extern GDE_Sound *func_130418(unsigned int signature);
int func_0A9310(void);

void func_0896E0(struct Obj *owner, GDE_Sound **sound)
{
    if (D_0020B1C0 == 0) {
        D_0020B1C0 = 1;
        D_0020B1BC = func_130418(0x26215A62);
    }
    if ((func_0A9310() & 7) == 1) {
        *sound = D_0020B1BC;
    }
}
