/* RAC5 role
 * Symbol: func_015530
 * Name: StepMessageScreen
 * Kind: descriptive
 * Subsystem: Front end / Message queue
 * Confidence: medium
 * Behavior: Counts a short delay down while drawing a dimmed overlay. When
 *   no delay runs and the message queue is empty it returns or resets the
 *   screen; otherwise, if the system is not busy or the next message is the
 *   forced one (0xA1D with its flag set), it takes the message, remembers its
 *   kind and number and opens its screen. When no message is taken it lowers a
 *   second timer or shows the button of the current screen, and the accept
 *   button closes the screen.
 * Evidence: The queue lies at 0x150D4 of the object D_0010BE50, func_015F98
 *   copies one twelve-byte entry out of it and func_015AD0 opens the message
 *   by number and option. The meaning of the special message numbers 0xA21 to
 *   0xA38 is unknown.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x015530; one complete USA placement
 */

/* FRONTEND.REL:0x015530 */
typedef struct {
    int kind;
    int message;
    int option;
} Message;

typedef struct {
    char pad_00[0x60];
    int head;
    int tail;
} MessageQueue;

typedef struct {
    char pad_00[0x150D4];
    MessageQueue queue;
} FrontEnd;

typedef struct {
    int unk_00[2];
    int button;
    int unk_0C[3];
} Screen;

extern FrontEnd *D_0010BE50;
extern int D_00030354;
extern int D_00030358;
extern int D_00030364;
extern int D_0003036C;
extern int D_0003037C;
extern unsigned char D_00030380;
extern unsigned char D_00030381;
extern int D_00030384;
extern Screen D_00030388[];
extern char D_00196FE0[];

extern void func_00AC18(void *object, unsigned int color, unsigned char width, unsigned char height, unsigned char mode, unsigned char extra);
extern int func_00FF68(unsigned int index, int enable);
extern void func_014558(int state);
extern int func_0145C8(int index);
extern void func_015528(void);
extern void func_0158F8(int state);
extern void func_015AD0(int message, int option);
extern void func_015B00(unsigned int state);
extern Message *func_015EF8(MessageQueue *queue);
extern int func_015F98(MessageQueue *queue, Message *message);
extern int func_0205B8(int port);
extern int func_021188(void);

static __inline__ int IsEmpty(MessageQueue *queue)
{
    return queue->head == queue->tail;
}

void func_015530(unsigned int buttons)
{
    D_0003037C = 0;
    if (D_00030364 == 0 && IsEmpty(&D_0010BE50->queue))
        return;
    if (D_00030364 == 0 || --D_00030364 == 0) {
        if (IsEmpty(&D_0010BE50->queue)) {
            func_0158F8(0);
            return;
        }
        if (!D_00030380 || func_015EF8(&D_0010BE50->queue)->message != 0xA1D)
            D_00030380 = 0;
        if ((D_00030381 == 0 && func_0205B8(0) == 0) || D_00030380) {
            Message message;

            D_00030380 = 0;
            func_015F98(&D_0010BE50->queue, &message);
            if ((message.message == 0xA34 || message.message == 0xA37 || message.message == 0xA21 || message.message == 0xA38) && func_021188())
                return;
            D_00030354 = message.kind;
            D_00030358 = message.message;
            func_015AD0(message.message, message.option);
            func_015528();
            return;
        }
    } else {
        func_014558(5);
        func_00AC18(D_00196FE0, 0xB0000000, 32, 32, 3, 0);
    }
    if (D_0003036C) {
        D_0003036C--;
    } else {
        func_00FF68(D_00030388[D_00030384].button, 1);
        if (D_00030354) {
            if (buttons & 0x4000) {
                D_0003037C = 1;
                func_0145C8(1);
                D_00030364 = 1;
            } else {
                func_015B00(5);
            }
        }
    }
}
