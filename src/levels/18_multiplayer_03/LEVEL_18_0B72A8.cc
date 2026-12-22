/* RAC5 role
 * Symbol: func_0B72A8
 * Name: UpdateSaveDialog
 * Kind: descriptive
 * Subsystem: Multiplayer menus / Save dialog
 * Confidence: medium
 * Behavior: Runs one frame of a dialog whose step is kept in D_001B01C4. It
 *   returns at once while the page fade of func_0C5FF0 is active or the save
 *   system is busy with a result other than 1, 2 or 10. While a question is
 *   open and unanswered it only refreshes the busy message. An answer of 1
 *   repeats or continues the current step, 2 cancels to the previous page, any
 *   other answer keeps the question open. Without a question it switches on
 *   the step: it checks the card, starts the write or the read, waits for the
 *   result, shows the message for the outcome and sets the next step.
 * Evidence: func_10E728 is the test whether saving is blocked and
 *   func_10EC10 as the routine that queues or starts a storage request.
 *   func_0B7160, func_0B7100 and their neighbours are message boxes built from
 *   three text numbers. func_0C5AA8 and func_0C5128 return the answered flag
 *   and the answer of the message page. The text numbers and the exact meaning
 *   of the steps are not resolved.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B72A8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B72A8 */
struct Settings {
    char pad_0000[0x1C6C];
    int slot;
};

extern "C" int D_001B01C4;
extern "C" Settings *D_001A2F34;

extern "C" unsigned int func_078F38(int value);
extern "C" int func_0A40A8(int index);
extern "C" void func_0B6F28(void);
extern "C" void func_0B6F48(void);
extern "C" void func_0B6FA8(void);
extern "C" void func_0B7008(void);
extern "C" void func_0B70C8(void);
extern "C" void func_0B7100(void);
extern "C" void func_0B7160(void);
extern "C" void func_0B71C0(void);
extern "C" void func_0B7230(void);
extern "C" void func_0B7260(void);
extern "C" void func_0B7298(void);
extern "C" unsigned int func_0C5128(void);
extern "C" unsigned int func_0C5138(void);
extern "C" void func_0C5400(int silent);
extern "C" void func_0C5658(unsigned int level);
extern "C" unsigned int func_0C5AA8(void);
extern "C" unsigned int func_0C5FF0(void);
extern "C" int func_10E728(int unused);
extern "C" int func_10E7D8(void);
extern "C" int func_10E908(int unused);
extern "C" int func_10EA90(void);
extern "C" int func_10EC10(int slot);

inline bool IsResult(int result)
{
    return func_10EA90() == result;
}

inline bool IsBusy()
{
    return func_10E728(1) != 0 && !IsResult(1) && !IsResult(2) && !IsResult(10);
}

extern "C" void func_0B72A8()
{
    func_078F38(0x6B10);
    if (func_0C5FF0() != 0)
        return;
    if (IsBusy())
        return;
    if (func_0C5138() != 0 && func_0C5AA8() == 0) {
        if (func_10E728(1) != 0 && func_10EA90() == 1)
            func_0B70C8();
        return;
    }
    if (func_0C5138() != 0 && func_0C5AA8() != 0) {
        unsigned int choice = func_0C5128();

        if (func_10E908(0) == 0) {
            func_0B7160();
            switch (choice) {
            case 2:
                func_0C5400(0);
                func_0A40A8(1);
                func_0B6F28();
                return;
            case 1:
                func_0C5400(0);
                D_001B01C4 = 3;
                return;
            case 0:
                break;
            }
        } else {
            switch (choice) {
            case 2:
                func_0C5400(0);
                func_0A40A8(1);
                if (D_001B01C4 == 7) {
                    func_0C5400(0);
                    func_0B6FA8();
                    D_001B01C4 = 6;
                } else {
                    func_0B6F28();
                }
                return;
            case 1:
                if (D_001B01C4 == 6 || D_001B01C4 == 2) {
                    func_0C5400(0);
                    func_0B7260();
                } else if (D_001B01C4 == 7) {
                    func_0C5400(0);
                    D_001B01C4 = 8;
                } else if (D_001B01C4 == 5) {
                    func_0C5400(0);
                    func_0B7260();
                } else if (D_001B01C4 == 10) {
                    func_0C5400(0);
                    D_001B01C4 = 8;
                }
                return;
            case 0:
                break;
            }
        }
        func_0C5658(10);
        return;
    }
    switch (D_001B01C4) {
    case 0:
        if (func_10E908(0) != 0) {
            if (func_10EC10(D_001A2F34->slot) != 0) {
                func_0B70C8();
                func_0B7298();
            } else {
                D_001B01C4 = 2;
            }
        } else {
            D_001B01C4 = 3;
        }
        break;
    case 1:
        if (func_10E728(1) != 0) {
            func_0B70C8();
        } else if (func_10E908(0) != 0) {
            if (func_10E7D8() == 0)
                func_0B6F28();
            else
                D_001B01C4 = 2;
        } else {
            func_0B7160();
            D_001B01C4 = 2;
        }
        break;
    case 2:
        func_0B71C0();
        break;
    case 3:
        func_0B7260();
        break;
    case 4:
        if (func_10E728(1) == 0) {
            if (func_10E908(0) != 0) {
                if (func_10E7D8() == 0)
                    func_0B6F28();
                else
                    D_001B01C4 = 5;
            } else {
                func_0B7160();
                D_001B01C4 = 5;
            }
        }
        break;
    case 7:
        func_0B7008();
        break;
    case 8:
        func_0B7230();
        break;
    case 9:
        if (func_10E728(1) == 0) {
            if (func_10E908(0) != 0) {
                if (func_10E7D8() == 0) {
                    D_001B01C4 = 3;
                } else {
                    func_0C5400(0);
                    func_0B6F48();
                    D_001B01C4 = 6;
                }
            } else {
                func_0B7160();
                D_001B01C4 = 10;
            }
        }
        break;
    case 5:
    case 10:
        func_0B7100();
        break;
    case 6:
    default:
        func_0B6F28();
        break;
    }
}
