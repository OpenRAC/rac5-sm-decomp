/* Test whether the cached point is outside this actor's trigger volume. */
typedef struct {
    char pad00[0x54];
    void *trigger_volume;
} ActorConfig;

typedef struct {
    char pad00[0x54];
    ActorConfig *config;
} Actor;

extern char *func_019740(void);
extern int func_0810E8(void *volume, char *point);

int func_18B948(Actor *actor)
{
    ActorConfig *config = actor->config;
    char *point = func_019740();

    return func_0810E8(config->trigger_volume, point) == 0;
}
