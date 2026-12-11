/* LEVEL_15:0x0F6D20 -- advances the clock and fires the timed event for the current mode once its threshold passes. */
typedef struct {
    char pad_00[0x44158];
    int clock_44158;
} Game;

typedef struct {
    char pad_00[0xD];
    unsigned char timer_0D;
    unsigned char timer_0E;
} Slots;

extern Game D_002A8B58;
extern int D_0016EF70;
extern Slots D_001790B0;
extern char D_0016F1C8[];
extern int func_022148(void);
extern void func_0995D8(char *file, int line);
extern void func_0214C0(int a, int b, int c);
extern void func_097980(int a);
extern void func_097898(int a);

#define FIRE_EVENT(id, kind, timer)          \
    do {                                     \
        func_0995D8(D_0016F1C8, 0x2B8);      \
        func_0214C0((id), 0xFF, (kind));     \
        (timer) = 0x40;                      \
    } while (0)

void func_0F6D20(int dt)
{
    Slots *s;
    int early;

    D_002A8B58.clock_44158 = D_002A8B58.clock_44158 + dt;
    switch (D_0016EF70) {
    case 15:
        s = &D_001790B0;
        if ((unsigned int)(s->timer_0D - 1) < 0x3F) {
            early = func_022148() != 0 ? D_002A8B58.clock_44158 < 0x3B7 : D_002A8B58.clock_44158 < 0x259;
            if (!early) {
                FIRE_EVENT(0x78, 5, s->timer_0D);
            }
        }
        break;
    case 0x15:
        s = &D_001790B0;
        if ((unsigned int)(s->timer_0E - 1) < 0x3F) {
            early = func_022148() != 0 ? D_002A8B58.clock_44158 < 0x79F : D_002A8B58.clock_44158 < 0x600;
            if (!early) {
                FIRE_EVENT(0x7A, 2, s->timer_0E);
            }
        }
        break;
    }
    func_097980(D_002A8B58.clock_44158);
    func_097898(0x5A);
}
