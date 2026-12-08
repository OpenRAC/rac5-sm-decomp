struct Obj;
struct SndEmitter18B988;
struct O07C670;

typedef struct {
    struct Obj *first;
    char pad04[4];
    void *request;
    struct SndEmitter18B988 *emitter;
} ActorInfo;

typedef struct {
    char pad00[0x54];
    ActorInfo *info;
    char pad58[8];
    int request;
} Actor;

extern void *D_0024CBEC;
extern int D_0022F770;
extern void func_070C18(void *value, struct Obj *object);
extern void func_0285D0(int value, int request, int enabled);
extern void func_1A5BB8(void);
extern void func_1A5B98(void *request);
extern void func_19EB68(struct SndEmitter18B988 *emitter);
extern void func_082F58(struct O07C670 *obj, int notify);

void func_1ABB68(void *context)
{
    Actor *actor = context;
    ActorInfo *info = actor->info;

    func_070C18(D_0024CBEC, info->first);
    if (actor->request != 0)
        func_0285D0(D_0022F770, actor->request, 1);
    if (info->request != 0) {
        func_1A5BB8();
        func_1A5B98(info->request);
    }
    if (info->emitter != 0)
        func_19EB68(info->emitter);
    func_082F58((struct O07C670 *)actor, 1);
}
