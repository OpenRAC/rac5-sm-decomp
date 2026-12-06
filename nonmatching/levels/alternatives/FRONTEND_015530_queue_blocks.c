/* USA FRONTEND.REL:0x015530, 576-byte C alternative (6 December 2026); no matching credit.
 * Drains the panel command queue, dispatches queued events and runs the countdown and pane timers.
 * pinned profile, default assembler: 576/576 bytes, 7 differing words.
 * The countdown path returns after counting down without calling the event helper (the retained form does not), the 0xA1D test is written as an empty then-branch so retail's plain beq with the lui in its delay slot comes back, and one queue pointer declared for the whole function is set separately in each of the two queue-empty blocks (the retained form links 568 bytes, 132 differing words). Left: the first block's high-half, queue and head registers are swapped against retail, and the second block's compare operands are reversed.
 * Reopen with a form that gives each block its own register choice; block-local pointers fix the first block and break the second, a shared pointer does the reverse.
 */
struct PanelState {
    char pad00[0x60];
    unsigned int head;
    unsigned int tail;
};

struct PanelOwner {
    char pad00000[0x150D4];
    struct PanelState queue;
};

struct PanelCommand {
    unsigned int active;
    unsigned int code;
    void *argument;
};

struct PanelSlot {
    char pad00[8];
    unsigned int handle;
    char pad0C[0x0C];
};

extern struct PanelOwner *D_0010BE50;
extern char D_00196FE0[];
extern struct PanelSlot D_00030388[];
extern int D_00030354;
extern int D_00030358;
extern int D_00030364;
extern int D_0003036C;
extern int D_0003037C;
extern unsigned char D_00030380;
extern unsigned char D_00030381;
extern int D_00030384;

extern void func_0158F8(int state);
extern struct PanelCommand *func_015EF8(void);
extern int func_0205B8(int mode);
extern void func_015F98(struct PanelState *queue, struct PanelCommand *event);
extern int func_021188(void);
extern void func_015AD0(void *code, void *argument);
extern void func_015528(void);
extern void func_014558(int value);
extern void func_00AC18(void *panel, unsigned int color, unsigned char a2,
                        unsigned char a3, unsigned char a4, int a5);
extern int func_00FF68(unsigned int handle, int enable);
extern int func_0145C8(int index);
extern void func_015B00(unsigned int mode);

void func_015530(int buttons)
{
    struct PanelCommand event;
    struct PanelState *queue;

    D_0003037C = 0;
    if (!D_00030364) {
        queue = &D_0010BE50->queue;
        if (queue->head == queue->tail)
            return;
    } else {
        if (--D_00030364)
            goto draw;
    }
    {
        queue = &D_0010BE50->queue;
        if (queue->tail == queue->head) {
            func_0158F8(0);
            return;
        }
    }

    if (D_00030380 && func_015EF8()->code == 0xA1D)
        ;
    else
        D_00030380 = 0;
    if ((!D_00030381 && !func_0205B8(0)) || D_00030380) {
        D_00030380 = 0;
        func_015F98(&D_0010BE50->queue, &event);
        if ((event.code == 0xA34 || event.code == 0xA37 ||
             event.code == 0xA21 || event.code == 0xA38) && func_021188()) {
            return;
        }
        D_00030354 = event.active;
        D_00030358 = event.code;
        func_015AD0((void *)event.code, event.argument);
        func_015528();
        return;
    }

    goto update;

draw:
    func_014558(5);
    func_00AC18(D_00196FE0, 0xB0000000u, 0x20, 0x20, 3, 0);

update:
    if (D_0003036C) {
        --D_0003036C;
        return;
    }
    func_00FF68(D_00030388[D_00030384].handle, 1);
    if (!D_00030354)
        return;
    if (buttons & 0x4000) {
        D_0003037C = 1;
        func_0145C8(1);
        D_00030364 = 1;
    } else {
        func_015B00(5);
    }
}
