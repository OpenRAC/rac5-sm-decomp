/* RAC5 role
 * Symbol: func_0B7810
 * Name: UpdateSaveDialog
 * Kind: descriptive
 * Subsystem: Multiplayer menus / Save dialog
 * Confidence: medium
 * Behavior: Runs one frame of a dialog whose step is kept in D_001A2344. It
 *   returns at once while the page fade of func_0C6558 is active or the save
 *   system is busy with a result other than 1, 2 or 10. While a question is
 *   open and unanswered it only refreshes the busy message. An answer of 1
 *   repeats or continues the current step, 2 cancels to the previous page, any
 *   other answer keeps the question open. Without a question it switches on
 *   the step: it checks the card, starts the write or the read, waits for the
 *   result, shows the message for the outcome and sets the next step.
 * Evidence: func_10EFF0 is the test whether saving is blocked and
 *   func_10F4D8 as the routine that queues or starts a storage request.
 *   func_0B76C8, func_0B7668 and their neighbours are message boxes built from
 *   three text numbers. func_0C6010 and func_0C5690 return the answered flag
 *   and the answer of the message page. The text numbers and the exact meaning
 *   of the steps are not resolved.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0B7810; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0B7810 */
struct Settings {
    char pad_0000[0x1C6C];
    int slot;
};

extern "C" int D_001A2344;
extern "C" Settings *D_001950B4;

extern "C" unsigned int func_07A030(int value);
extern "C" int func_0A4590(int index);
extern "C" void func_0B7490(void);
extern "C" void func_0B74B0(void);
extern "C" void func_0B7510(void);
extern "C" void func_0B7570(void);
extern "C" void func_0B7630(void);
extern "C" void func_0B7668(void);
extern "C" void func_0B76C8(void);
extern "C" void func_0B7728(void);
extern "C" void func_0B7798(void);
extern "C" void func_0B77C8(void);
extern "C" void func_0B7800(void);
extern "C" unsigned int func_0C5690(void);
extern "C" unsigned int func_0C56A0(void);
extern "C" void func_0C5968(int silent);
extern "C" void func_0C5BC0(unsigned int level);
extern "C" unsigned int func_0C6010(void);
extern "C" unsigned int func_0C6558(void);
extern "C" int func_10EFF0(int unused);
extern "C" int func_10F0A0(void);
extern "C" int func_10F1D0(int unused);
extern "C" int func_10F358(void);
extern "C" int func_10F4D8(int slot);

inline bool IsResult(int result)
{
    return func_10F358() == result;
}

inline bool IsBusy()
{
    return func_10EFF0(1) != 0 && !IsResult(1) && !IsResult(2) && !IsResult(10);
}

extern "C" void func_0B7810()
{
    func_07A030(0x6B10);
    if (func_0C6558() != 0)
        return;
    if (IsBusy())
        return;
    if (func_0C56A0() != 0 && func_0C6010() == 0) {
        if (func_10EFF0(1) != 0 && func_10F358() == 1)
            func_0B7630();
        return;
    }
    if (func_0C56A0() != 0 && func_0C6010() != 0) {
        unsigned int choice = func_0C5690();

        if (func_10F1D0(0) == 0) {
            func_0B76C8();
            switch (choice) {
            case 2:
                func_0C5968(0);
                func_0A4590(1);
                func_0B7490();
                return;
            case 1:
                func_0C5968(0);
                D_001A2344 = 3;
                return;
            case 0:
                break;
            }
        } else {
            switch (choice) {
            case 2:
                func_0C5968(0);
                func_0A4590(1);
                if (D_001A2344 == 7) {
                    func_0C5968(0);
                    func_0B7510();
                    D_001A2344 = 6;
                } else {
                    func_0B7490();
                }
                return;
            case 1:
                if (D_001A2344 == 6 || D_001A2344 == 2) {
                    func_0C5968(0);
                    func_0B77C8();
                } else if (D_001A2344 == 7) {
                    func_0C5968(0);
                    D_001A2344 = 8;
                } else if (D_001A2344 == 5) {
                    func_0C5968(0);
                    func_0B77C8();
                } else if (D_001A2344 == 10) {
                    func_0C5968(0);
                    D_001A2344 = 8;
                }
                return;
            case 0:
                break;
            }
        }
        func_0C5BC0(10);
        return;
    }
    switch (D_001A2344) {
    case 0:
        if (func_10F1D0(0) != 0) {
            if (func_10F4D8(D_001950B4->slot) != 0) {
                func_0B7630();
                func_0B7800();
            } else {
                D_001A2344 = 2;
            }
        } else {
            D_001A2344 = 3;
        }
        break;
    case 1:
        if (func_10EFF0(1) != 0) {
            func_0B7630();
        } else if (func_10F1D0(0) != 0) {
            if (func_10F0A0() == 0)
                func_0B7490();
            else
                D_001A2344 = 2;
        } else {
            func_0B76C8();
            D_001A2344 = 2;
        }
        break;
    case 2:
        func_0B7728();
        break;
    case 3:
        func_0B77C8();
        break;
    case 4:
        if (func_10EFF0(1) == 0) {
            if (func_10F1D0(0) != 0) {
                if (func_10F0A0() == 0)
                    func_0B7490();
                else
                    D_001A2344 = 5;
            } else {
                func_0B76C8();
                D_001A2344 = 5;
            }
        }
        break;
    case 7:
        func_0B7570();
        break;
    case 8:
        func_0B7798();
        break;
    case 9:
        if (func_10EFF0(1) == 0) {
            if (func_10F1D0(0) != 0) {
                if (func_10F0A0() == 0) {
                    D_001A2344 = 3;
                } else {
                    func_0C5968(0);
                    func_0B74B0();
                    D_001A2344 = 6;
                }
            } else {
                func_0B76C8();
                D_001A2344 = 10;
            }
        }
        break;
    case 5:
    case 10:
        func_0B7668();
        break;
    case 6:
    default:
        func_0B7490();
        break;
    }
}
