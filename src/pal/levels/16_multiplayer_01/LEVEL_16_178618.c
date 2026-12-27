/* RAC5 role
 * Symbol: func_178618
 * Name: StartSiloEscapeSequence
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Sets up the escape view for both players, enters state 2 and starts a
 *   75-frame result announcement for the selected side.
 * Evidence: SiloDoors_Update calls this before the camera follows its path. Both views
 *   receive the same callback and func_115560 records the side.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x179980
 */

typedef struct Sub {
    char pad0[0x1C];
    int p1C;
    char pad1[0x2C - 0x20];
    int w2C;
} Sub;

typedef struct Obj {
    char pad0[0x45];
    unsigned char b45;
    char pad1[0x54 - 0x46];
    Sub *p54;
} Obj;

extern int func_PAL_L16_000F68(int, int, int, int);
extern void func_116930(int);
extern void func_177928(Obj *);
extern int func_079388(void);
extern void func_079398(int);
extern void func_079328(int);
extern void func_000BF0(int);
extern void func_000CF0(int index, int first, int second);
extern void func_115560(int value);
extern void func_115438(int, int, int, int);

void func_178618(Obj *obj)
{
    unsigned int i;
    Sub *s = obj->p54;
    for (i = 0; i < 2; i++)
        func_116930(i);
    func_177928(obj);
    s->w2C = func_079388();
    for (i = 0; i < 2; i++) {
        func_079398(i);
        func_079328(0);
    }
    func_079398(0);
    for (i = 0; i < 2; i++) {
        func_000BF0(i);
        func_000CF0(0, (int)func_PAL_L16_000F68, (int)obj);
    }
    obj->b45 = 2;
    func_115560(s->p1C);
    func_115438(1, 0, 0x4B, 0);
}
