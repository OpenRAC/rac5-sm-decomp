/* RAC5 role
 * Symbol: func_0B7BA8
 * Name: UpdateSaveDialog
 * Kind: descriptive
 * Subsystem: Multiplayer menus / Save dialog
 * Confidence: medium
 * Behavior: Runs one frame of a dialog whose step is kept in D_001AFEC4. It
 *   returns at once while the page fade of func_0C68F0 is active or the save
 *   system is busy with a result other than 1, 2 or 10. While a question is
 *   open and unanswered it only refreshes the busy message. An answer of 1
 *   repeats or continues the current step, 2 cancels to the previous page, any
 *   other answer keeps the question open. Without a question it switches on
 *   the step: it checks the card, starts the write or the read, waits for the
 *   result, shows the message for the outcome and sets the next step.
 * Evidence: func_110118 is the test whether saving is blocked and
 *   func_110600 as the routine that queues or starts a storage request.
 *   func_0B7A60, func_0B7A00 and their neighbours are message boxes built from
 *   three text numbers. func_0C63A8 and func_0C5A28 return the answered flag
 *   and the answer of the message page. The text numbers and the exact meaning
 *   of the steps are not resolved.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B7BA8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B7BA8 */
struct Settings {
    char pad_0000[0x1C6C];
    int slot;
};

extern "C" int D_001AFEC4;
extern "C" Settings *D_001A2C34;

extern "C" unsigned int func_079AA0(int value);
extern "C" int func_0A4928(int index);
extern "C" void func_0B7828(void);
extern "C" void func_0B7848(void);
extern "C" void func_0B78A8(void);
extern "C" void func_0B7908(void);
extern "C" void func_0B79C8(void);
extern "C" void func_0B7A00(void);
extern "C" void func_0B7A60(void);
extern "C" void func_0B7AC0(void);
extern "C" void func_0B7B30(void);
extern "C" void func_0B7B60(void);
extern "C" void func_0B7B98(void);
extern "C" unsigned int func_0C5A28(void);
extern "C" unsigned int func_0C5A38(void);
extern "C" void func_0C5D00(int silent);
extern "C" void func_0C5F58(unsigned int level);
extern "C" unsigned int func_0C63A8(void);
extern "C" unsigned int func_0C68F0(void);
extern "C" int func_110118(int unused);
extern "C" int func_1101C8(void);
extern "C" int func_1102F8(int unused);
extern "C" int func_110480(void);
extern "C" int func_110600(int slot);

inline bool IsResult(int result)
{
    return func_110480() == result;
}

inline bool IsBusy()
{
    return func_110118(1) != 0 && !IsResult(1) && !IsResult(2) && !IsResult(10);
}

extern "C" void func_0B7BA8()
{
    func_079AA0(0x6B10);
    if (func_0C68F0() != 0)
        return;
    if (IsBusy())
        return;
    if (func_0C5A38() != 0 && func_0C63A8() == 0) {
        if (func_110118(1) != 0 && func_110480() == 1)
            func_0B79C8();
        return;
    }
    if (func_0C5A38() != 0 && func_0C63A8() != 0) {
        unsigned int choice = func_0C5A28();

        if (func_1102F8(0) == 0) {
            func_0B7A60();
            switch (choice) {
            case 2:
                func_0C5D00(0);
                func_0A4928(1);
                func_0B7828();
                return;
            case 1:
                func_0C5D00(0);
                D_001AFEC4 = 3;
                return;
            case 0:
                break;
            }
        } else {
            switch (choice) {
            case 2:
                func_0C5D00(0);
                func_0A4928(1);
                if (D_001AFEC4 == 7) {
                    func_0C5D00(0);
                    func_0B78A8();
                    D_001AFEC4 = 6;
                } else {
                    func_0B7828();
                }
                return;
            case 1:
                if (D_001AFEC4 == 6 || D_001AFEC4 == 2) {
                    func_0C5D00(0);
                    func_0B7B60();
                } else if (D_001AFEC4 == 7) {
                    func_0C5D00(0);
                    D_001AFEC4 = 8;
                } else if (D_001AFEC4 == 5) {
                    func_0C5D00(0);
                    func_0B7B60();
                } else if (D_001AFEC4 == 10) {
                    func_0C5D00(0);
                    D_001AFEC4 = 8;
                }
                return;
            case 0:
                break;
            }
        }
        func_0C5F58(10);
        return;
    }
    switch (D_001AFEC4) {
    case 0:
        if (func_1102F8(0) != 0) {
            if (func_110600(D_001A2C34->slot) != 0) {
                func_0B79C8();
                func_0B7B98();
            } else {
                D_001AFEC4 = 2;
            }
        } else {
            D_001AFEC4 = 3;
        }
        break;
    case 1:
        if (func_110118(1) != 0) {
            func_0B79C8();
        } else if (func_1102F8(0) != 0) {
            if (func_1101C8() == 0)
                func_0B7828();
            else
                D_001AFEC4 = 2;
        } else {
            func_0B7A60();
            D_001AFEC4 = 2;
        }
        break;
    case 2:
        func_0B7AC0();
        break;
    case 3:
        func_0B7B60();
        break;
    case 4:
        if (func_110118(1) == 0) {
            if (func_1102F8(0) != 0) {
                if (func_1101C8() == 0)
                    func_0B7828();
                else
                    D_001AFEC4 = 5;
            } else {
                func_0B7A60();
                D_001AFEC4 = 5;
            }
        }
        break;
    case 7:
        func_0B7908();
        break;
    case 8:
        func_0B7B30();
        break;
    case 9:
        if (func_110118(1) == 0) {
            if (func_1102F8(0) != 0) {
                if (func_1101C8() == 0) {
                    D_001AFEC4 = 3;
                } else {
                    func_0C5D00(0);
                    func_0B7848();
                    D_001AFEC4 = 6;
                }
            } else {
                func_0B7A60();
                D_001AFEC4 = 10;
            }
        }
        break;
    case 5:
    case 10:
        func_0B7A00();
        break;
    case 6:
    default:
        func_0B7828();
        break;
    }
}
