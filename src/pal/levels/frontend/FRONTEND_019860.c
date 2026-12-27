/* RAC5 role
 * Symbol: func_019860
 * Name: UpdateFrontendState
 * Kind: inferred
 * Subsystem: Frontend
 * Confidence: medium
 * Behavior: Dispatches startup, movie, menu and save states. State three
 *   queues state four and the shared tail manages the idle timer.
 * Evidence: The switch reads D_00030574 and state four calls
 *   func_PAL_FE_015898. The purpose of that handler remains provisional.
 * Scope: SCES_550.19, FRONTEND.REL + 0x01A9D8
 */

/* FRONTEND.REL:0x01A9D8, 6,352 bytes. Front-end boot and save-game state machine,
 * called once per frame. D_00030574 holds the state (1..54); each case may pick
 * the next one. D_00030578 and D_0003057C are the states to enter after a fade
 * (states 6 and 5), D_00030630 counts the idle frames left on the main menu,
 * and D_00030A98 is set whenever the state changes or a button is pressed, so
 * the shared tail restarts that countdown after updating the three text windows.
 *
 * State groups (roles read from the text keys each state shows):
 *   1-4    autosave notice and transition to the PAL startup handler
 *   5, 6   fade to black, then continue with the queued state
 *   7-10   intro and attract movies; START returns to the main menu (12)
 *   12     main menu: item dispatch, new-game confirmation, idle countdown
 *   17-22  load a saved game, asking for a card when none is inserted
 *   23-26  start a new game that will be saved, writing the first save
 *   27     memory card error
 *   28     choose the save path from the card status (33-43)
 *   29     start a new game without saving
 *   30-32  fade out, give the profile its default name, then start (23)
 *   33-43  missing card, full card, format and create-save dialogs
 *   47     hands the frame to func_0161A8
 *   48-54  controller and memory card check at boot
 * Values 4, 13-16, 20 and 44-46 do nothing here.
 *
 * The answer of a message window (func_013BF0) is 1 for the first option and
 * 2 for the second. func_002F80 clears the global game state for a new game;
 * cases 12, 23 and 29 keep its 76-byte block at offset 8 across that reset.
 */
#define S32(p, o) (*(int *)((char *)(p) + (o)))
#define U8(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define PTR(p, o) (*(char **)((char *)(p) + (o)))

extern int D_00030574;
extern int D_00030A9C;
extern unsigned char D_00030A98;
extern char D_000305B8[];
extern char D_000305E0[];
extern char D_00030608[];
extern char D_000309F0[];
extern int D_00030630;
extern char *D_00027E9C;
extern char *D_00027D10;
extern unsigned char D_00027E50;
extern int D_00027EA0;
extern int D_00030578;
extern int D_0003057C;
extern int D_00030580;
extern unsigned char D_00030584;
extern int D_00030634;
extern char D_00030720[];
extern char D_00108A88[];
extern char D_00108A98[];
extern char D_00108AB8[];
extern char D_00108AE0[];
extern char D_00108B10[];
extern char D_00108B20[];
extern char D_00108B38[];
extern char *D_0010BE50;
extern char D_001974E0[];
extern void func_PAL_FE_015898(void);
extern unsigned char MCP_BypassMemcardCheckOnComingBack;
extern unsigned char MCP_WideScreenMaster;

/* 76-byte block copied out of and back into the global state (cases 12, 23, 29). */
/* The part of the global game state kept across a reset (cases 12, 23, 29). */
typedef struct {
    int w[19];
} Block4C;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *strncpy(char *dst, const char *src, unsigned int n);
extern void DelayThread(unsigned int micros);
extern int MEMCARD_GetWideScreenFromMemcard__Fv(void);
extern int func_001240(int a, int b);
extern unsigned char func_001400(void);
extern void func_001AE0(int state, int arg);
extern int func_001B40(int a0, int a1);
extern void func_002EC0(void);
extern void func_002EC8(void);
extern void func_002F80(unsigned int g, int arg);
extern void func_003160(void *p, int a);
extern int func_003568(void);
extern unsigned char func_004D90(int a);
extern unsigned int func_0056E8(int pad);
extern void func_00AB70(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_00ABA8(int a0);
extern int func_00ABD8(int a);
extern void func_011F40(void *obj);
extern int func_011FD8(void *obj);
extern int func_012200(void *r, int flags);
extern void func_0138D0(int a0);
extern int func_013BF0(void);
extern int func_013C00(void);
extern void func_013EC0(int a);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(unsigned int level);
extern int func_0145C8(int index);
extern int func_0158B0(void);
extern void func_0161A8(void);
extern void func_019640(void);
extern int func_019668(int unused);
extern int func_019678(int unused);
extern int func_019688(unsigned int i);
extern int func_0196B8(unsigned int idx);
extern void func_0196E8(void);
extern void func_019740(void);
extern void func_019760(void);
extern void func_019830(void);
extern char *func_01F778(int key);
extern int func_0205B8(int a);
extern int func_020638(void);
extern int func_0206D8(void);
extern int func_020718(int a);
extern void func_020730(void);
extern int func_020750(void);
extern void func_020770(char value);
extern int func_0207B0(int unused);
extern int func_0207D0(int a);
extern int func_020810(void);
extern int func_0208A8(int unused);
extern int func_0208C8(void);
extern int func_020B40(int a, int unused);
extern int func_020D88(void *a0, void *a1);
extern int func_020E48(void *a0);
extern int func_020F78(void);
extern int func_021000(void);
extern unsigned int func_021088(void);
extern int func_0210B0(void);
extern int func_0210C0(void);
extern int func_021148(int a);
extern int func_0211B0(int v);

void func_019860(void)
{
    Block4C save;

    if (D_00030A9C != D_00030574) {
        D_00030A98 = 1;
    }
    D_00030A9C = D_00030574;
    if (func_0056E8(1) != 0) {
        D_00030A98 = 1;
    }
    switch (D_00030574) {
    case 1: /* first visit: show the autosave notice once */
        if (U8(D_0010BE50, 0x3AB) == 0) {
            U8(D_0010BE50, 0x3AB) = 1;
            D_00030574 = 2;
            break;
        }
        D_00030574 = 3;
        break;
    case 2: {
        int u = func_0056E8(1);
        char *a = func_01F778(0x1A99);
        char *b = func_01F778(0x164B);
        func_0140E0(1, a, b, 0);
        func_0138D0(u);
        if (func_013BF0() == 1) {
            func_013EC0(0);
            D_00030574 = 3;
        }
        break;
    }
    case 3:
        D_00030574 = 4;
        D_00030578 = 4;
        D_0003057C = 4;
        D_00030580 = 4;
        func_0211B0(-1);
        func_020770(0);
        break;
    case 4:
        func_PAL_FE_015898();
        break;
    case 47:
        func_0161A8();
        break;
    case 6: /* continue with the queued state */
        D_00030574 = D_00030578;
        break;
    case 5: /* fade to black, then enter the queued state */
        func_00AB70(4, 0xFF000000u, 0x26, 0x26, 2, 0);
        if (func_00ABA8(4) != 0) {
            D_00030574 = D_0003057C;
        }
        break;
    case 7: { /* title movie; START goes to the main menu */
        int r;
        D_00027D10 = func_01F778(0x1725);
        r = func_019668(S32(D_00027E9C, 0x3C));
        func_001240(r, 1);
        if (func_001400() != 0) {
            D_00030574 = 12;
            break;
        }
        D_00030574 = 5;
        D_0003057C = 9;
        D_00030580 = 0;
        break;
    }
    case 8: { /* attract movie, retried until it plays */
        int r;
        do {
            r = func_001240(func_019688(S32(D_00027E9C, 0x3C)), 0);
            if (r == 0) {
                DelayThread(0x7A120);
            }
        } while (r == 0);
        D_00030574 = 6;
        D_00030578 = 10;
        break;
    }
    case 10:
        func_001240(func_0196B8(S32(D_00027E9C, 0x3C)), 0);
        D_00030574 = 6;
        if (D_00030634 == 1) {
            D_00030578 = 9;
            D_00030634 = 0;
        } else {
            D_00030578 = 7;
        }
        break;
    case 53: /* boot: controller in port 1, then the card check */
        if (func_004D90(1) != 0) {
            if (MCP_BypassMemcardCheckOnComingBack == 0) {
                MCP_BypassMemcardCheckOnComingBack = 1;
                D_00030574 = 49;
            } else {
                S32(D_00027E9C, 0x20) = MCP_WideScreenMaster;
                func_019830();
            }
        } else {
            D_00030574 = 54;
        }
        break;
    case 54: { /* controller missing */
        char *a = func_01F778(0x175E);
        char *b = func_01F778(0x164B);
        func_0140E0(1, a, b, 0);
        func_014118(10);
        if (func_013BF0() == 1) {
            func_013EC0(0);
            D_00030574 = 49;
        }
        break;
    }
    case 52: { /* card error at boot: continue or retry */
        int r;
        char *a = func_01F778(0x1AD2);
        char *b = func_01F778(0x164B);
        char *c = func_01F778(0x175F);
        func_0140E0(6, a, b, c);
        func_014118(10);
        r = func_013BF0();
        if (r == 1) {
            func_0206D8();
            func_013EC0(0);
            func_019830();
            break;
        }
        if (r == 2) {
            func_0206D8();
            D_00030574 = 49;
        }
        break;
    }
    case 48:
        D_00030574 = 49;
        break;
    case 49: { /* boot card check; read the widescreen setting when a save exists */
        int r;
        if (func_0205B8(1) != 0) {
            func_0140E0(0, func_01F778(0x1AB1), 0, 0);
            func_014118(50);
            break;
        }
        if (func_020638() != 0) {
            D_00030574 = 52;
            break;
        }
        if (func_013C00() != 0) {
            break;
        }
        if (func_0207B0(0) == 0) {
            D_00030574 = 50;
            break;
        }
        if (func_0210C0() == 0) {
            D_00030574 = 51;
            break;
        }
        func_013EC0(0);
        if (func_0207D0(0) != 0 && func_0208C8() == 0) {
            r = MEMCARD_GetWideScreenFromMemcard__Fv();
            MCP_WideScreenMaster = r;
            S32(D_00027E9C, 0x20) = MCP_WideScreenMaster;
        }
        func_019830();
        break;
    }
    case 50: /* no card at boot: continue or retry */
        {
            char *s;
            int answer;

            if (func_0205B8(1) != 0) {
                D_00030574 = 49;
                break;
            }
            if (func_020638() != 0) {
                D_00030574 = 52;
                break;
            }
            sprintf(D_001974E0, func_01F778(0x1A9B), func_0210B0());
            s = func_01F778(0x164B);
            func_0140E0(6, D_001974E0, s, func_01F778(0x175F));
            func_014118(10);
            answer = func_013BF0();
            if (answer == 1) {
                func_013EC0(0);
                func_019830();
            } else if (answer == 2) {
                D_00030574 = 49;
            }
        }
        break;
    case 51: /* not enough free space at boot: continue or retry */
        {
            char *s;
            int answer;

            if (func_0205B8(1) != 0) {
                D_00030574 = 49;
                break;
            }
            if (func_020638() != 0) {
                D_00030574 = 52;
                break;
            }
            sprintf(D_001974E0, func_01F778(0x1A9A), func_0210B0());
            s = func_01F778(0x164B);
            func_0140E0(6, D_001974E0, s, func_01F778(0x175F));
            func_014118(10);
            answer = func_013BF0();
            if (answer == 1) {
                func_013EC0(0);
                func_019830();
            } else if (answer == 2) {
                D_00030574 = 49;
            }
        }
        break;
    case 11:
        {
            int ch = func_0056E8(1);
            char *s = func_01F778(0x1A15);

            func_0140E0(2, s, func_01F778(0x1649), 0);
            func_0138D0(ch);
            if (func_013BF0() == 2) {
                func_013EC0(0);
                D_00030574 = 12;
            }
        }
        break;
    case 9: /* second title movie */
        {
            int r;

            D_00027D10 = func_01F778(0x1725);
            r = func_019678(S32(D_00027E9C, 0x3C));
            func_001240(r, 1);
            D_00030630 = 750;
            if (func_001400() != 0) {
                D_00030574 = 12;
                break;
            }
            D_00030574 = 5;
            D_00030578 = 8;
            D_0003057C = 8;
            D_00030580 = 0;
        }
        break;
    case 12: /* main menu; when the idle countdown ends, play the attract movies */
        if (D_00030630 == 0 || --D_00030630 == 0) {
            D_00030574 = 6;
            D_0003057C = 6;
            D_00030580 = 12;
            D_00030578 = 8;
            break;
        }
        {
            int ne;
            unsigned int i;
            unsigned int pad;
            unsigned int r;
            ne = func_020810() != 0;
            {
                char *g = D_000309F0;
                for (i = 0; i < S32(g, 4); i++) {
                    char *p = (char *)((int *)S32(D_000309F0, 0))[i];
                    g = D_000309F0;
                    if (p == D_00030720)
                        U8(p, 0xCC) = ne;
                }
            }
            pad = func_0056E8(1);
            if (!ne) {
                if (func_013C00())
                    func_013EC0(0);
            }
            if (func_013C00()) {
                func_0138D0(pad);
                r = func_013BF0();
                switch (r) {
                case 2:
                    func_013EC0(0);
                    break;
                case 1:
                    D_00030574 = 32;
                    func_013EC0(0);
                    break;
                case 0:
                    func_0196E8();
                    break;
                default:
                    func_0196E8();
                    break;
                }
            } else if (pad & 0x4000) {
                int *o = ((int **)S32(D_000309F0, 0))[S32(D_000309F0, 8)];
                if (U8(o, 0xCC)) {
                    int sel = S32(o, 0xD0);
                    if (sel == 0x62) {
                        func_0145C8(1);
                        func_020B40(0, 1);
                        func_019740();
                    } else if (sel == 0x63) {
                        func_0145C8(1);
                        func_019760();
                    } else if (sel == 0x50) {
                        D_00030574 = 5;
                        D_0003057C = 4;
                        D_00030580 = 12;
                    } else if (sel == 0x4F) {
                        func_001AE0(14, 0);
                        func_0145C8(1);
                    } else if (sel == 0x5E) {
                        func_020B40(1, 1);
                        if (D_00027E9C)
                            save = *(Block4C *)((char *)D_00027E9C + 8);
                        func_002F80(D_00027E9C, 1);
                        if (D_00027E9C)
                            *(Block4C *)((char *)D_00027E9C + 8) = save;
                        func_003160((void *)D_00027EA0, 1);
                        D_00027E50 = 0;
                        func_001B40(20, 1);
                        func_0145C8(1);
                    } else {
                        D_00027E50 = 0;
                        func_020750();
                        func_001B40(S32(((int **)S32(D_000309F0, 0))[S32(D_000309F0, 8)], 0xD0), 1);
                        func_0145C8(1);
                    }
                }
            } else {
                func_012200(D_000309F0, pad);
            }
            if (D_00030584) {
                func_002EC8();
                D_00030584 = 0;
            }
        }
        break;
    case 17: /* load: wait for the card */
        if (func_0205B8(1) == 0) {
            func_020B40(0, 1);
            D_00030574 = 18;
        }
        break;
    case 18: /* load: start reading the save, or ask for a card */
        if (func_0207B0(0) == 0) {
            D_00030574 = 22;
            break;
        }
        if (func_0205B8(1) != 0) {
            break;
        }
        func_0211B0(0);
        func_020E48((void *)S32(D_00027E9C, 0x3C));
        D_00030574 = 19;
        break;
    case 22: /* load: insert a card with a saved game */
        {
            int ch = func_0056E8(1);
            int answer;
            int p = func_0210B0();

            sprintf(D_001974E0, func_01F778(0x1A60), p);
            func_0140E0(2, D_001974E0, func_01F778(0x1649), 0);
            func_0138D0(ch);
            answer = func_013BF0();
            if (answer == 2) {
                func_013EC0(0);
                D_00030574 = 12;
            } else if (func_0207B0(0) != 0) {
                func_013EC0(0);
                D_00030574 = 17;
            }
        }
        break;
    case 19: /* load finished: enter the saved level, or back to the menu */
        if (func_0205B8(1) == 0) {
            if (func_020638() != 0) {
                D_00030574 = 12;
            } else {
                D_00027E50 = 0;
                func_001B40(func_003568(), 1);
                D_00030574 = 20;
            }
        }
        break;
    case 21:
        D_00030574 = 12;
        break;
    case 30: /* fade out and give the profile its default name */
        func_00AB70(4, 0xE0000000u, 0x26, 0x26, 2, 0);
        D_00030574 = 31;
        if (D_00027E9C != 0) {
            strncpy(D_00027E9C + 0x60, D_00108A88, 0x20);
        }
        break;
    case 28: /* pick the save path from the card status */
        if (D_00030584 == 0) {
            func_002EC0();
            D_00030584 = 1;
        }
        if (func_0205B8(1) == 0) {
            if (func_0207B0(0) == 0) {
                D_00030574 = 0x23;
            } else if (func_0208A8(0) == 0) {
                D_00030574 = 0x26;
            } else if (func_0207D0(0) != 0) {
                D_00030574 = 0x2A;
            } else if (func_0210C0() != 0) {
                D_00030574 = 0x27;
            } else {
                D_00030574 = 0x2B;
            }
        } else if (func_020718(0) != 0) {
            func_020730();
        } else if (func_020638() != 0) {
            D_00030574 = 0x1B;
        }
        break;
    case 36: { /* start without a save file? */
        unsigned int pad;
        int arg;
        int r;
        char *t;
        pad = func_0056E8(1);
        arg = func_021088();
        sprintf(D_001974E0, func_01F778(0x1A61), arg);
        t = func_01F778(0x173B);
        func_0140E0(3, D_001974E0, t, func_01F778(0x1649));
        func_0138D0(pad);
        r = func_013BF0();
        if (r == 1) {
            func_013EC0(0);
            D_00030574 = 0x1D;
        } else if (r == 2) {
            func_013EC0(0);
            D_00030574 = 0xC;
        }
    }
        break;
    case 37: /* a new card was inserted: retry creating the save? */
        if (func_0207B0(0) == 0) {
            func_013EC0(0);
            D_00030574 = 0x23;
        } else {
            unsigned int pad;
            int arg;
            int r;
            char *t;
            pad = func_0056E8(1);
            arg = func_021088();
            sprintf(D_001974E0, func_01F778(0x1A62), arg);
            t = func_01F778(0x173B);
            func_0140E0(3, D_001974E0, t, func_01F778(0x164A));
            func_0138D0(pad);
            r = func_013BF0();
            if (r == 1) {
                func_013EC0(0);
                func_019640();
            } else if (r == 2) {
                func_013EC0(0);
                D_00030574 = 0x24;
            }
        }
        break;
    case 35: /* no card: continue without saving? */
        if (func_0207B0(0) != 0) {
            func_013EC0(0);
            D_00030574 = 0x25;
        } else {
            unsigned int pad;
            int arg;
            int r;
            char *t;
            pad = func_0056E8(1);
            arg = func_0210B0();
            sprintf(D_001974E0, func_01F778(0x1A5F), arg);
            t = func_01F778(0x173B);
            func_0140E0(3, D_001974E0, t, func_01F778(0x1649));
            func_0138D0(pad);
            r = func_013BF0();
            if (r == 1) {
                func_013EC0(0);
                D_00030574 = 0x1D;
            } else if (r == 2) {
                func_013EC0(0);
                D_00030574 = 0xC;
            }
        }
        break;
    case 31: case 32: /* wait for the fade */
        if (func_00ABD8(0) != 0)
            D_00030574 = 0x17;
        break;
    case 29: /* new game without saving */
        if (D_00027E9C)
            save = *(Block4C *)((char *)D_00027E9C + 8);
        func_002F80(D_00027E9C, 1);
        if (D_00027E9C)
            *(Block4C *)((char *)D_00027E9C + 8) = save;
        D_00030574 = 0x2C;
        func_020B40(0, 1);
        D_00027E50 = 0;
        func_020750();
        func_001B40(S32(D_00027E9C, 0x1C6C), 1);
        break;
    case 23: /* new game with saving: reset the game state */
        if (func_0207B0(0) == 0) {
            D_00030574 = 0x23;
            break;
        }
        if (func_0205B8(1) != 0) {
            break;
        }
        if (D_00027E9C != 0) {
            save = *(Block4C *)((char *)D_00027E9C + 8);
        }
        func_002F80((unsigned int)D_00027E9C, 1);
        if (D_00027E9C != 0) {
            *(Block4C *)((char *)D_00027E9C + 8) = save;
        }
        func_020B40(0, 1);
        D_00030574 = 0x18;
        break;
    case 24: /* write the first save */
        if (func_020D88(0, PTR(D_00027E9C, 0x3C)) != 0) {
            D_00030574 = 0x19;
            break;
        }
        break;
    case 25: /* save written: enter the first level */
        if (func_0205B8(1) != 0) {
            break;
        }
        if (func_020638() != 0) {
            D_00030574 = 0x1B;
            break;
        }
        D_00030574 = 0x1A;
        D_00027E50 = 0;
        func_020750();
        if (D_00030584 != 0) {
            func_002EC8();
            D_00030584 = 0;
        }
        func_001B40(S32(D_00027E9C, 0x1C6C), 1);
        break;
    case 34: { /* card full: delete a saved game? */
        unsigned int n;
        unsigned int m;
        const char *t;
        int r;
        if (func_0207B0(0) == 0) {
            D_00030574 = 0x23;
            break;
        }
        m = func_0056E8(1);
        n = func_021088();
        sprintf(D_001974E0, func_01F778(0x1922), n);
        t = func_01F778(0x173B);
        func_0140E0(3, D_001974E0, t, func_01F778(0x1649));
        func_0138D0(m);
        r = func_013BF0();
        if (r == 1) {
            func_013EC0(0);
            func_021148(S32(D_00027E9C, 0x3C));
            D_00030574 = 0x21;
            break;
        }
        if (r == 2) {
            D_00030574 = 0x24;
        }
        break;
    }
    case 33: /* wait for the card, then choose the save path again */
        if (func_0205B8(1) != 0) {
            func_00AB70(4, 0xE0000000u, 0x26, 0x26, 2, 0);
        } else {
            func_019640();
        }
        break;
    case 26:
        D_00030574 = 0x2C;
        break;
    case 27: { /* memory card error */
        unsigned int m;
        m = func_0056E8(1);
        func_0140E0(1, D_00108A98, func_01F778(0x1647), 0);
        func_0138D0(m);
        if (func_013BF0() == 1) {
            func_013EC0(0);
            func_0206D8();
            func_0158B0();
            D_00030574 = 0xC;
        }
        break;
    }
    case 38: /* unformatted card: format it? */
        if (func_020638() != 0 || func_020718(0) != 0 || func_0207B0(0) == 0) {
            func_013EC0(0);
            D_00030574 = 28;
            break;
        }
        {
            unsigned int s2;
            char *s0;
            char *s1;
            int v1;
            s2 = func_0056E8(1);
            s0 = D_00108AB8;
            s1 = func_01F778(0x173B);
            func_0140E0(3, s0, s1, func_01F778(0x1649));
            func_0138D0(s2);
            v1 = func_013BF0();
            if (v1 == 1) {
                func_013EC0(0);
                func_020F78();
                D_00030574 = 40;
                break;
            }
            if (v1 == 2) {
                func_013EC0(0);
                func_0206D8();
                func_0158B0();
                D_00030574 = 12;
            }
        }
        break;
    case 39: /* create a save game on this card? */
        if (func_020638() != 0 || func_020718(0) != 0 || func_0207B0(0) == 0) {
            func_013EC0(0);
            D_00030574 = 28;
            break;
        }
        {
            unsigned int s2;
            char *s0;
            char *s1;
            int v1;
            s2 = func_0056E8(1);
            s0 = D_00108AE0;
            s1 = func_01F778(0x173B);
            func_0140E0(3, s0, s1, func_01F778(0x1649));
            func_0138D0(s2);
            v1 = func_013BF0();
            if (v1 == 1) {
                func_013EC0(0);
                func_021000();
                D_00030574 = 41;
                break;
            }
            if (v1 == 2) {
                func_013EC0(0);
                func_0206D8();
                func_0158B0();
                D_00030574 = 12;
            }
        }
        break;
    case 40: /* formatting */
        if (func_020638() != 0 || func_020718(0) != 0 || func_0207B0(0) == 0) {
            func_013EC0(0);
            D_00030574 = 28;
            break;
        }
        if (func_0205B8(1) == 0) {
            D_00030574 = 39;
            break;
        }
        {
            unsigned int s0;
            s0 = func_0056E8(1);
            func_0140E0(0, D_00108B10, 0, 0);
            func_0138D0(s0);
        }
        break;
    case 41: /* creating the save game */
        if (func_020638() != 0 || func_020718(0) != 0 || func_0207B0(0) == 0) {
            func_013EC0(0);
            D_00030574 = 28;
            break;
        }
        if (func_0205B8(1) == 0) {
            D_00030574 = 42;
            break;
        }
        {
            unsigned int s0;
            s0 = func_0056E8(1);
            func_0140E0(0, D_00108B20, 0, 0);
            func_0138D0(s0);
        }
        break;
    case 42: /* save game created */
        if (func_020638() != 0 || func_020718(0) != 0 || func_0207B0(0) == 0) {
            func_013EC0(0);
            D_00030574 = 28;
        } else {
            func_0211B0(0);
            D_00030574 = 23;
        }
        break;
    case 43: /* not enough space: start without saving? */
        if (func_020638() != 0 || func_020718(0) != 0 || func_0207B0(0) == 0) {
            func_013EC0(0);
            D_00030574 = 28;
            break;
        }
        {
            unsigned int s1;
            s1 = func_0056E8(1);
            func_0140E0(1, D_00108B38, func_01F778(0x1648), 0);
            func_0138D0(s1);
            if (func_013BF0() == 1) {
                func_013EC0(0);
                D_00030574 = 29;
            }
        }
        break;
    }
    func_011F40(D_000305B8);
    func_011F40(D_000305E0);
    func_011F40(D_00030608);
    {
        int r = func_011FD8(D_000305B8);
        char *o = D_000309F0;

        S32(o, 0x1C) = r;
    }
    if (D_00030A98 != 0) {
        D_00030630 = 750;
        D_00030A98 = 0;
    }
}
