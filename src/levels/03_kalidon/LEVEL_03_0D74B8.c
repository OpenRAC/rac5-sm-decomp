/* RAC5 role
 * Symbol: func_0D74B8
 * Name: UpdateMessageBox
 * Kind: inferred
 * Subsystem: HUD / Message box
 * Confidence: medium
 * Behavior: Per-frame update of the message box. While the delay in
 *   D_0021EDAC runs, it lowers it and keeps the box drawn with func_0D71B0 and
 *   func_0A5E00. With no delay it closes the box when the queue is empty, or
 *   takes the next message from the queue when nothing blocks it, skipping
 *   four special messages while func_131BB0 is true, and shows it with
 *   func_0D7A68. Otherwise it counts down the prompt timer, or enables the
 *   prompt button and either confirms with func_045A80 when button bit 0x4000
 *   is pressed or restarts the delay with func_0D7AE0.
 * Evidence: func_0D7F78 copies a 12-byte element out of the ring whose
 *   indices are compared here, and func_0D7890 clears the same state words.
 *   That the queue holds text messages is inferred from func_0D7A68, which
 *   forwards two values with a screen position.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D74B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D74B8 */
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

extern Wad *D_0024C228;
extern Button D_0021EDD0[];
extern char D_00347FE0[];
extern int D_0021ED9C;
extern int D_0021EDA0;
extern int D_0021EDAC;
extern int D_0021EDB4;
extern int D_0021EDC4;
extern unsigned char D_0021EDC8;
extern unsigned char D_0021EDC9;
extern int D_0021EDCC;

extern void func_045A80(void);
extern void func_0A5E00(void *a, unsigned int color, unsigned char x, unsigned char y, unsigned char z, unsigned char w);
extern int func_0AE3D8(unsigned int index, int enable);
extern int func_0B5E08(int index);
extern void func_0D71B0(unsigned int value);
extern void func_0D7468(void);
extern void func_0D7890(int quiet);
extern void func_0D7A68(void *a, void *b);
extern void func_0D7AE0(unsigned int a0);
extern int func_0D7ED8(int *p);
extern int func_0D7F78(Queue *queue, Message *out);
extern int func_130FC0(int unused);
extern int func_131BB0(void);

static __inline__ int IsQueueEmpty(void)
{
    Queue *q = &D_0024C228->messages;

    return q->write == q->read;
}

void func_0D74B8(unsigned int pressed)
{
    Message message;

    D_0021EDC4 = 0;
    if (D_0021EDAC == 0 && IsQueueEmpty())
        return;
    if (D_0021EDAC != 0)
        D_0021EDAC--;
    if (D_0021EDAC == 0) {
        if (IsQueueEmpty()) {
            func_0D7890(0);
            return;
        }
        if (D_0021EDC8 == 0 || ((Message *)func_0D7ED8((int *)&D_0024C228->messages))->text != 0xA1D)
            D_0021EDC8 = 0;
        if ((D_0021EDC9 == 0 && func_130FC0(0) == 0) || D_0021EDC8 != 0) {
            D_0021EDC8 = 0;
            func_0D7F78(&D_0024C228->messages, &message);
            if ((message.text == 0xA34 || message.text == 0xA37 || message.text == 0xA21 || message.text == 0xA38) && func_131BB0() != 0)
                return;
            D_0021ED9C = message.title;
            D_0021EDA0 = message.text;
            func_0D7A68((void *)message.text, (void *)message.style);
            func_0D7468();
            return;
        }
    } else {
        func_0D71B0(5);
        func_0A5E00(D_00347FE0, 0xB0000000, 0x20, 0x20, 3, 0);
    }
    if (D_0021EDB4 != 0) {
        D_0021EDB4--;
        return;
    }
    func_0AE3D8(D_0021EDD0[D_0021EDCC].event, 1);
    if (D_0021ED9C != 0) {
        if (pressed & 0x4000) {
            func_045A80();
            D_0021EDC4 = 1;
            func_0B5E08(1);
            D_0021EDAC = 1;
        } else {
            func_0D7AE0(5);
        }
    }
}
