/*
 * USA LEVEL_01.REL, func_0D76D0.
 * 584 retail bytes, 576 linked bytes, first difference at +0x34.
 * Reopen when the zero-delay entrance and the queue message types are confirmed.
 */

struct Message {
    int key;
    int state;
    int arg;
};

struct Queue {
    struct Message messages[8];
    int head;
    int tail;
};

struct Game {
    char pad[0x150d4];
    struct Queue queue;
};

struct Entry {
    int data[2];
    unsigned int index;
    int pad[3];
};

extern struct Game *D_002313A8[1];
extern int D_0020672C;
extern int D_00206744;
extern unsigned char D_00206748;
extern unsigned char D_00206749;
extern int D_0020671C;
extern int D_00206720;
extern char D_0032D160[];
extern int D_00206734;
extern unsigned int D_0020674C;
extern struct Entry D_00206750[];

extern void func_0D7AA8(int);
extern struct Message *func_0D80F0(struct Queue *);
extern int func_132BF8(int);
extern int func_0D8190(struct Queue *, struct Message *);
extern int func_1337E8(void);
extern void func_0D7C80(void *, void *);
extern void func_0D7680(void);
extern void func_0D73C8(unsigned int);
extern void func_0A6080(void *, unsigned int, unsigned char, unsigned char,
                       unsigned char, int);
extern int func_0AE658(unsigned int, int);
extern void func_0477C0(void);
extern int func_0B6020(int);
extern void func_0D7CF8(unsigned int);

void func_0D76D0(unsigned int buttons)
{
    struct Queue *queue;
    struct Message message;
    int delay;

    delay = D_0020672C;
    D_00206744 = 0;
    if (delay != 0) {
        D_0020672C = --delay;
        if (delay != 0) {
            func_0D73C8(5);
            func_0A6080(D_0032D160, 0xb0000000, 32, 32, 3, 0);
            goto update;
        }
    } else if (D_002313A8[0]->queue.head == D_002313A8[0]->queue.tail) {
        return;
    }

    queue = &D_002313A8[0]->queue;
    if (queue->head == queue->tail) {
        func_0D7AA8(0);
        return;
    }
    if (!D_00206748 || func_0D80F0(queue)->state != 0xa1d)
        D_00206748 = 0;
    if (D_00206749 || func_132BF8(0) != 0) {
        if (!D_00206748)
            goto update;
    }

    queue = &D_002313A8[0]->queue;
    D_00206748 = 0;
    func_0D8190(queue, &message);
    if (message.state == 0xa34 || message.state == 0xa37 ||
        message.state == 0xa21 || message.state == 0xa38) {
        if (func_1337E8() != 0)
            return;
    }
    D_0020671C = message.key;
    D_00206720 = message.state;
    func_0D7C80((void *)message.state, (void *)message.arg);
    func_0D7680();
    return;

update:
    if (D_00206734)
        --D_00206734;
    else
        func_0AE658(D_00206750[D_0020674C].index, 1);

    if (D_0020671C && (buttons & 0x4000)) {
        func_0477C0();
        D_00206744 = 1;
        func_0B6020(1);
        D_0020672C = 1;
    } else {
        func_0D7CF8(5);
    }
}
