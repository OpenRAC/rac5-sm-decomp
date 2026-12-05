    AttachedActor *attached = actor->state->attached;

    if ((attached->state ^ 1) == 0)
        return;
    func_07D5E8(actor, attached, D_0023429C);
