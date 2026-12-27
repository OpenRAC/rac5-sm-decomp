/* RAC5 role
 * Symbol: func_0D94A0
 * Name: QueueMenuMessage
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Update an active message immediately or replace a queued message with the
 *   same key if its priority allows it. Queue a new entry if the key is absent.
 * Evidence: func_0DA088 checks eight slots. Load failure 0x1AAF and autosave alerts
 *   0x1AA6 and 0x1AA7 block replacement. func_136068 posts card alerts here.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0DA3B0
 */
typedef struct Msg {
    int key;
    int state;
    int arg;
} Msg;

typedef struct Entry {
    int key;
    int state;
    int arg;
} Entry;

typedef struct Queue {
    char pad00[0x60];
    int head;
    int tail;
} Queue;

typedef struct Game {
    char pad00[0x150D4];
    Queue queue;
} Game;

extern Game *D_00246CA8[1];
extern int D_0021AA1C;
extern int D_0021AA20;

extern void *memset(void *s, int c, unsigned int n);
extern void func_0D9CE0(int state, int arg);
extern Entry *func_0DA088(Queue *q, unsigned int i);
extern int func_0DA0C0(Queue *q, Msg *m);

int func_0D94A0(int key, int state, int arg)
{
    Msg m;
    unsigned int i;
    int cur;
    Queue *q;

    memset(&m, 0, sizeof(m));
    m.key = key;
    m.state = state;
    m.arg = arg;
    if (key == D_0021AA1C && state == D_0021AA20) {
        func_0D9CE0(state, arg);
        return 1;
    }
    q = &D_00246CA8[0]->queue;
    if (q->head != q->tail) {
        for (i = 0; i < 8; i++) {
            if (func_0DA088(&D_00246CA8[0]->queue, i) != 0 && key == func_0DA088(&D_00246CA8[0]->queue, i)->key) {
                cur = func_0DA088(&D_00246CA8[0]->queue, i)->state;
                if (cur == 0x1AA4 || cur == 0x1AAF) {
                    return 0;
                }
                if ((unsigned int)(cur - 0x1AA6) < 2) {
                    return 0;
                }
                if (cur == 0x1A7A || cur == 0x1A7D) {
                    return 0;
                }
                if ((cur == 0x1A6A || cur == 0x1A81) && state != 0x1A7A && state != 0x1A7D) {
                    return 0;
                }
                if ((cur == 0x1A6C || cur == 0x1A83) && state != 0x1A7A && state != 0x1A6A && state != 0x1A7D && state != 0x1A81) {
                    return 0;
                }
                func_0DA088(&D_00246CA8[0]->queue, i)->state = state;
                func_0DA088(&D_00246CA8[0]->queue, i)->arg = arg;
                return 1;
            }
        }
    }
    return func_0DA0C0(&D_00246CA8[0]->queue, &m);
}
