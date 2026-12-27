/* RAC5 role
 * Symbol: func_018B38
 * Name: HandleSaveResult
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the saving warning while busy. On success refresh the front end and play
 *   cue 1. On failure post an error and select state 32 or 30.
 * Evidence: Text 0x1AA2 signals saving. A nonzero result from func_020668 queues 0x1AC7
 *   with OK (0x164B) through func_015308.
 * Scope: SCES_550.19, FRONTEND.REL + 0x019CB0
 */
extern unsigned char D_00030454;
extern unsigned char D_00027E50;
extern unsigned char D_00030438;
extern int func_0205B8(int a);
extern int func_01F778(int id);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int a);
extern int func_020668(void);
extern int func_021188(void);
extern int func_020750(void);
extern int func_0158B0(void);
extern int func_001B40(int a0, int a1);
extern int func_0145C8(int index);
extern void func_0229A0(int *p, int a1);
extern int func_015308(int key, int state, int arg);
extern void func_020988(void);
extern int func_0206D8(void);
extern int func_0208C8(void);
extern void func_0209E0(int value);
extern void func_0229D0(int *p);

void func_018B38(int *p)
{
    if (func_0205B8(1) != 0) {
        func_0140E0(0, (const char *)(func_01F778(0x1AA2)), 0, 0);
        func_014118(4);
        return;
    }
    if (func_020668() == 0) {
        if (func_021188() != 0) {
            D_00030454 = 0;
            func_020750();
            func_0158B0();
        }
        D_00027E50 = 0;
        func_020750();
        func_001B40(1, 1);
        func_0145C8(1);
        if (D_00030438 != 0) {
            func_0229A0(p, 0x1F);
        }
    } else {
        func_015308(2, 0x1AC7, 0x164B);
        func_020988();
        func_0206D8();
        if (func_0208C8() != 0) {
            func_0229A0(p, 0x20);
        } else {
            func_0229A0(p, 0x1E);
        }
        func_0209E0(1);
        return;
    }
    func_0209E0(1);
    if (D_00030438 == 0) {
        func_0229D0(p);
    }
}
