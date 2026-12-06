    Actor *actor = context;
    ActorInfo *info = actor->info;

    func_018178();
    func_019590();
    if (info->effect != 0)
        func_0276A8(info->effect, 1);
    if (actor->request != 0)
        func_027DE8(D_0021A7F0, actor->request, 1);
    func_01A8A8(info->entry, 1);
    func_07C670((struct O07C670 *)actor, 1);
