/* USA LEVEL_16.REL at 0x150520, 208 bytes. Clears the current actor,
 * records the score, resets the object, and announces the team to both
 * local listeners. Pinned GCC at -O2 -G0 links 208 bytes with 10 differing
 * words, beginning at 0x6c. Revisit the two announcement paths and their
 * loop latch. The string pointers and reset call need compatible callee
 * declarations and reviewed bindings for each placement.
 */
typedef struct ScoreActor ScoreActor;
typedef struct Obj150488 Obj150488;
typedef struct Obj Obj;

typedef struct {
    ScoreActor *active_actor;
    int team;
} ScoreHolder;

typedef struct {
    unsigned char pad00[0x45];
    unsigned char state;
    unsigned char pad46[0x12];
    ScoreHolder *holder;
    unsigned char pad5c[0x08];
    unsigned int flags;
    unsigned char pad68[0x08];
    unsigned int word70;
} ScoreFields;

extern const char D_001D3F98[];
extern const char D_001D3FA8[];

extern void func_038200(char *actor);
extern void func_1172E0(Obj *actor);
extern void func_1502D8(Obj150488 *object, ScoreActor *actor, int announce);
extern void func_0A7F48(int index, const char *previous, int id);

void func_150520(Obj150488 *object)
{
    ScoreFields *fields = (ScoreFields *)object;
    ScoreHolder *holder = fields->holder;
    ScoreActor *actor = holder->active_actor;
    int index;

    if (actor != 0) {
        func_038200((char *)actor);
        holder->active_actor = 0;
        func_1172E0((Obj *)actor);
    }
    fields->word70 = 0;
    fields->state = 2;
    fields->flags |= 0x20;
    func_1502D8(object, 0, 0);

    for (index = 0; index < 2; index++) {
        if (holder->team == 0) {
            func_0A7F48(index, D_001D3FA8, 0x698);
        } else {
            func_0A7F48(index, D_001D3F98, 0x697);
        }
    }
}
