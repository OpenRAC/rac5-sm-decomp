/* USA FRONTEND.REL:0x015530, 576-byte C alternative (6 December 2026); no matching credit.
 * Drains the panel command queue, dispatches queued events and runs the countdown and pane timers.
 * pinned profile, default assembler: 576/576 bytes, 6 differing words.
 * The countdown path returns after counting down without calling the event helper, the 0xA1D test is written as an empty then-branch (retail's plain beq with the lui in its delay slot), one queue pointer declared for the whole function is set separately in each queue-empty block, and the second block reads the tail into a block-local before comparing the head with it, which gives retail's load order and operand order. Left: the first block's high-half and queue-pointer registers are swapped against retail.
 * Reopen with a first-block form that rotates those two registers without disturbing the second block; block-local pointers, head/tail locals, helpers, aliasing and the accepted scheduling flags were tried.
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
        unsigned int t;
        queue = &D_0010BE50->queue;
        t = queue->tail;
        if (queue->head == t) {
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
