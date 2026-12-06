    ActorData *data = actor->data;
    if (actor->flags & 8) {
        func_16EAA0(actor);
        func_076268((struct O07C670 *)actor, 1);
    }
    if (actor->state == 0xC)
        func_076C78(actor, data->vector, 0x2A);
