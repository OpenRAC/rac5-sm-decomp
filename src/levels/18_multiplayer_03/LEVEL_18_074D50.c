/* LEVEL_18:0x074D50 -- placement copy of LEVEL_01_082CD8.c: latches a one-time result word into a global, then stores it through the second argument when a status check passes. */

typedef struct GDE_Sound GDE_Sound;
typedef struct Obj Obj;

extern unsigned char D_001A56B0;
extern GDE_Sound *D_001A56AC;

GDE_Sound *func_105B48(unsigned int hash);
int func_090C70(void);

void func_074D50(Obj *unused, GDE_Sound **sound)
{
    if (D_001A56B0 == 0) {
        D_001A56B0 = 1;
        D_001A56AC = func_105B48(0x26215A62);
    }
    if ((func_090C70() & 7) == 1) {
        *sound = D_001A56AC;
    }
}
