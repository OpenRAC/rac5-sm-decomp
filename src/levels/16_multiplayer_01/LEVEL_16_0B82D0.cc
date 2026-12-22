/* RAC5 role
 * Symbol: func_0B82D0
 * Name: UpdateSaveDialog
 * Kind: descriptive
 * Subsystem: Multiplayer menus / Save dialog
 * Confidence: medium
 * Behavior: Runs one frame of a dialog whose step is kept in D_001AED44. It
 *   returns at once while the page fade of func_0C7018 is active or the save
 *   system is busy with a result other than 1, 2 or 10. While a question is
 *   open and unanswered it only refreshes the busy message. An answer of 1
 *   repeats or continues the current step, 2 cancels to the previous page, any
 *   other answer keeps the question open. Without a question it switches on
 *   the step: it checks the card, starts the write or the read, waits for the
 *   result, shows the message for the outcome and sets the next step.
 * Evidence: func_10FA78 is the test whether saving is blocked and
 *   func_10FF60 as the routine that queues or starts a storage request.
 *   func_0B8188, func_0B8128 and their neighbours are message boxes built from
 *   three text numbers. func_0C6AD0 and func_0C6150 return the answered flag
 *   and the answer of the message page. The text numbers and the exact meaning
 *   of the steps are not resolved.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B82D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B82D0 */
struct Settings {
    char pad_0000[0x1C6C];
    int slot;
};

extern "C" int D_001AED44;
extern "C" Settings *D_001A1AB4;

extern "C" unsigned int func_0795B8(int value);
extern "C" int func_0A50B0(int index);
extern "C" void func_0B7F50(void);
extern "C" void func_0B7F70(void);
extern "C" void func_0B7FD0(void);
extern "C" void func_0B8030(void);
extern "C" void func_0B80F0(void);
extern "C" void func_0B8128(void);
extern "C" void func_0B8188(void);
extern "C" void func_0B81E8(void);
extern "C" void func_0B8258(void);
extern "C" void func_0B8288(void);
extern "C" void func_0B82C0(void);
extern "C" unsigned int func_0C6150(void);
extern "C" unsigned int func_0C6160(void);
extern "C" void func_0C6428(int silent);
extern "C" void func_0C6680(unsigned int level);
extern "C" unsigned int func_0C6AD0(void);
extern "C" unsigned int func_0C7018(void);
extern "C" int func_10FA78(int unused);
extern "C" int func_10FB28(void);
extern "C" int func_10FC58(int unused);
extern "C" int func_10FDE0(void);
extern "C" int func_10FF60(int slot);

inline bool IsResult(int result)
{
    return func_10FDE0() == result;
}

inline bool IsBusy()
{
    return func_10FA78(1) != 0 && !IsResult(1) && !IsResult(2) && !IsResult(10);
}

extern "C" void func_0B82D0()
{
    func_0795B8(0x6B10);
    if (func_0C7018() != 0)
        return;
    if (IsBusy())
        return;
    if (func_0C6160() != 0 && func_0C6AD0() == 0) {
        if (func_10FA78(1) != 0 && func_10FDE0() == 1)
            func_0B80F0();
        return;
    }
    if (func_0C6160() != 0 && func_0C6AD0() != 0) {
        unsigned int choice = func_0C6150();

        if (func_10FC58(0) == 0) {
            func_0B8188();
            switch (choice) {
            case 2:
                func_0C6428(0);
                func_0A50B0(1);
                func_0B7F50();
                return;
            case 1:
                func_0C6428(0);
                D_001AED44 = 3;
                return;
            case 0:
                break;
            }
        } else {
            switch (choice) {
            case 2:
                func_0C6428(0);
                func_0A50B0(1);
                if (D_001AED44 == 7) {
                    func_0C6428(0);
                    func_0B7FD0();
                    D_001AED44 = 6;
                } else {
                    func_0B7F50();
                }
                return;
            case 1:
                if (D_001AED44 == 6 || D_001AED44 == 2) {
                    func_0C6428(0);
                    func_0B8288();
                } else if (D_001AED44 == 7) {
                    func_0C6428(0);
                    D_001AED44 = 8;
                } else if (D_001AED44 == 5) {
                    func_0C6428(0);
                    func_0B8288();
                } else if (D_001AED44 == 10) {
                    func_0C6428(0);
                    D_001AED44 = 8;
                }
                return;
            case 0:
                break;
            }
        }
        func_0C6680(10);
        return;
    }
    switch (D_001AED44) {
    case 0:
        if (func_10FC58(0) != 0) {
            if (func_10FF60(D_001A1AB4->slot) != 0) {
                func_0B80F0();
                func_0B82C0();
            } else {
                D_001AED44 = 2;
            }
        } else {
            D_001AED44 = 3;
        }
        break;
    case 1:
        if (func_10FA78(1) != 0) {
            func_0B80F0();
        } else if (func_10FC58(0) != 0) {
            if (func_10FB28() == 0)
                func_0B7F50();
            else
                D_001AED44 = 2;
        } else {
            func_0B8188();
            D_001AED44 = 2;
        }
        break;
    case 2:
        func_0B81E8();
        break;
    case 3:
        func_0B8288();
        break;
    case 4:
        if (func_10FA78(1) == 0) {
            if (func_10FC58(0) != 0) {
                if (func_10FB28() == 0)
                    func_0B7F50();
                else
                    D_001AED44 = 5;
            } else {
                func_0B8188();
                D_001AED44 = 5;
            }
        }
        break;
    case 7:
        func_0B8030();
        break;
    case 8:
        func_0B8258();
        break;
    case 9:
        if (func_10FA78(1) == 0) {
            if (func_10FC58(0) != 0) {
                if (func_10FB28() == 0) {
                    D_001AED44 = 3;
                } else {
                    func_0C6428(0);
                    func_0B7F70();
                    D_001AED44 = 6;
                }
            } else {
                func_0B8188();
                D_001AED44 = 10;
            }
        }
        break;
    case 5:
    case 10:
        func_0B8128();
        break;
    case 6:
    default:
        func_0B7F50();
        break;
    }
}
