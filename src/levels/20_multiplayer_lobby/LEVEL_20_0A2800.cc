/* RAC5 role
 * Symbol: func_0A2800
 * Name: UpdateSaveDialog
 * Kind: descriptive
 * Subsystem: Multiplayer menus / Save dialog
 * Confidence: medium
 * Behavior: Runs one frame of a dialog whose step is kept in D_00111424. It
 *   returns at once while the page fade of func_0B1548 is active or the save
 *   system is busy with a result other than 1, 2 or 10. While a question is
 *   open and unanswered it only refreshes the busy message. An answer of 1
 *   repeats or continues the current step, 2 cancels to the previous page, any
 *   other answer keeps the question open. Without a question it switches on
 *   the step: it checks the card, starts the write or the read, waits for the
 *   result, shows the message for the outcome and sets the next step.
 * Evidence: func_0E2860 is the test whether saving is blocked and
 *   func_0E2D48 as the routine that queues or starts a storage request.
 *   func_0A26B8, func_0A2658 and their neighbours are message boxes built from
 *   three text numbers. func_0B1000 and func_0B0680 return the answered flag
 *   and the answer of the message page. The text numbers and the exact meaning
 *   of the steps are not resolved.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A2800; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A2800 */
struct Settings {
    char pad_0000[0x1C6C];
    int slot;
};

extern "C" int D_00111424;
extern "C" Settings *D_00104194;

extern "C" unsigned int func_067228(int value);
extern "C" int func_08F6B0(int index);
extern "C" void func_0A2480(void);
extern "C" void func_0A24A0(void);
extern "C" void func_0A2500(void);
extern "C" void func_0A2560(void);
extern "C" void func_0A2620(void);
extern "C" void func_0A2658(void);
extern "C" void func_0A26B8(void);
extern "C" void func_0A2718(void);
extern "C" void func_0A2788(void);
extern "C" void func_0A27B8(void);
extern "C" void func_0A27F0(void);
extern "C" unsigned int func_0B0680(void);
extern "C" unsigned int func_0B0690(void);
extern "C" void func_0B0958(int silent);
extern "C" void func_0B0BB0(unsigned int level);
extern "C" unsigned int func_0B1000(void);
extern "C" unsigned int func_0B1548(void);
extern "C" int func_0E2860(int unused);
extern "C" int func_0E2910(void);
extern "C" int func_0E2A40(int unused);
extern "C" int func_0E2BC8(void);
extern "C" int func_0E2D48(int slot);

inline bool IsResult(int result)
{
    return func_0E2BC8() == result;
}

inline bool IsBusy()
{
    return func_0E2860(1) != 0 && !IsResult(1) && !IsResult(2) && !IsResult(10);
}

extern "C" void func_0A2800()
{
    func_067228(0x6B10);
    if (func_0B1548() != 0)
        return;
    if (IsBusy())
        return;
    if (func_0B0690() != 0 && func_0B1000() == 0) {
        if (func_0E2860(1) != 0 && func_0E2BC8() == 1)
            func_0A2620();
        return;
    }
    if (func_0B0690() != 0 && func_0B1000() != 0) {
        unsigned int choice = func_0B0680();

        if (func_0E2A40(0) == 0) {
            func_0A26B8();
            switch (choice) {
            case 2:
                func_0B0958(0);
                func_08F6B0(1);
                func_0A2480();
                return;
            case 1:
                func_0B0958(0);
                D_00111424 = 3;
                return;
            case 0:
                break;
            }
        } else {
            switch (choice) {
            case 2:
                func_0B0958(0);
                func_08F6B0(1);
                if (D_00111424 == 7) {
                    func_0B0958(0);
                    func_0A2500();
                    D_00111424 = 6;
                } else {
                    func_0A2480();
                }
                return;
            case 1:
                if (D_00111424 == 6 || D_00111424 == 2) {
                    func_0B0958(0);
                    func_0A27B8();
                } else if (D_00111424 == 7) {
                    func_0B0958(0);
                    D_00111424 = 8;
                } else if (D_00111424 == 5) {
                    func_0B0958(0);
                    func_0A27B8();
                } else if (D_00111424 == 10) {
                    func_0B0958(0);
                    D_00111424 = 8;
                }
                return;
            case 0:
                break;
            }
        }
        func_0B0BB0(10);
        return;
    }
    switch (D_00111424) {
    case 0:
        if (func_0E2A40(0) != 0) {
            if (func_0E2D48(D_00104194->slot) != 0) {
                func_0A2620();
                func_0A27F0();
            } else {
                D_00111424 = 2;
            }
        } else {
            D_00111424 = 3;
        }
        break;
    case 1:
        if (func_0E2860(1) != 0) {
            func_0A2620();
        } else if (func_0E2A40(0) != 0) {
            if (func_0E2910() == 0)
                func_0A2480();
            else
                D_00111424 = 2;
        } else {
            func_0A26B8();
            D_00111424 = 2;
        }
        break;
    case 2:
        func_0A2718();
        break;
    case 3:
        func_0A27B8();
        break;
    case 4:
        if (func_0E2860(1) == 0) {
            if (func_0E2A40(0) != 0) {
                if (func_0E2910() == 0)
                    func_0A2480();
                else
                    D_00111424 = 5;
            } else {
                func_0A26B8();
                D_00111424 = 5;
            }
        }
        break;
    case 7:
        func_0A2560();
        break;
    case 8:
        func_0A2788();
        break;
    case 9:
        if (func_0E2860(1) == 0) {
            if (func_0E2A40(0) != 0) {
                if (func_0E2910() == 0) {
                    D_00111424 = 3;
                } else {
                    func_0B0958(0);
                    func_0A24A0();
                    D_00111424 = 6;
                }
            } else {
                func_0A26B8();
                D_00111424 = 10;
            }
        }
        break;
    case 5:
    case 10:
        func_0A2658();
        break;
    case 6:
    default:
        func_0A2480();
        break;
    }
}
