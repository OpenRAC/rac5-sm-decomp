/* RAC5 role
 * Symbol: func_0B12F8
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_00116CBC runs, it lowers it and keeps the box drawn with func_0B0FF0 and
 *   func_07F908. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_0E3340 is true, and shows it with
 *   func_0B18A8. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_03D3B8 when button bit 0x4000
 *   is pressed or restarts the delay with func_0B1920.
 * Evidence: func_0B1DB8 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0B16D0 clears the same state words.
 *   That the queue holds text messages is inferred from func_0B18A8, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0B12F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0B12F8 */
typedef struct {
    int title;
    int text;
    int style;
} Message;

typedef struct {
    Message slots[8];
    int write;
    int read;
} Queue;

typedef struct {
    char pad00000[0x150D4];
    Queue messages;
} Wad;

typedef struct {
    int pad00[2];
    int event;
    int pad0C[3];
} Button;

extern Wad *D_00137A28;
extern Button D_00116CE0[];
extern char D_0019EA20[];
extern int D_00116CAC;
extern int D_00116CB0;
extern int D_00116CBC;
extern int D_00116CC4;
extern int D_00116CD4;
extern unsigned char D_00116CD8;
extern unsigned char D_00116CD9;
extern int D_00116CDC;

extern void func_03D3B8(void);
extern void func_07F908(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_087440(unsigned int index, int enable);
extern int func_08F6B0(int index);
extern void func_0B0FF0(unsigned int value);
extern void func_0B12A8(void);
extern void func_0B16D0(int quiet);
extern void func_0B18A8(void *a, void *b);
extern void func_0B1920(unsigned int a0);
extern int func_0B1D18(int *p);
extern int func_0B1DB8(Queue *queue, Message *out);
extern int func_0E2860(int unused);
extern int func_0E3340(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_00137A28->messages;

    return q->write == q->read;
}

void func_0B12F8(unsigned int pressed)
{
    Message message;

    D_00116CD4 = 0;
    if (D_00116CBC == 0 && IsQueueEmpty())
        return;
    if (D_00116CBC != 0)
        D_00116CBC--;
    if (D_00116CBC == 0) {
        if (IsQueueEmpty()) {
            func_0B16D0(0);
            return;
        }
        if (D_00116CD8 == 0 || ((Message *)func_0B1D18((int *)&D_00137A28->messages))->text != 0xA1D)
            D_00116CD8 = 0;
        if ((D_00116CD9 == 0 && func_0E2860(0) == 0) || D_00116CD8 != 0) {
            D_00116CD8 = 0;
            func_0B1DB8(&D_00137A28->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_0E3340() != 0)
                return;
            D_00116CAC = message.title;
            D_00116CB0 = message.text;
            func_0B18A8((void *)message.text, (void *)message.style);
            func_0B12A8();
            return;
        }
    } else {
        func_0B0FF0(5);
        func_07F908(D_0019EA20, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_00116CC4 != 0) {
        D_00116CC4--;
        return;
    }
    func_087440(D_00116CE0[D_00116CDC].event, 1);
    if (D_00116CAC != 0) {
        if (pressed & 0x4000) {
            func_03D3B8();
            D_00116CD4 = 1;
            func_08F6B0(1);
            D_00116CBC = 1;
        } else {
            func_0B1920(5);
        }
    }
}
