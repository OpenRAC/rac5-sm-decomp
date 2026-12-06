    unsigned char index = actor->index;
    Sequence *sequence = actor->sequence;
    ActorData *data = actor->data;
    float amount = sequence->entries[index].template->scale->amount;
    const Vector *base = (const Vector *)func_08BD68(0x24, 1);
    Vector *out = &data->position;

    out->x = amount * base->x;
    out->y = amount * base->y;
    out->z = amount * base->z;
    if (actor->state == 0x17 && func_07CAB8((char *)actor, 0) != 0) {
        func_17B608((float *)actor);
        func_07C670((struct O07C670 *)actor, 1);
    }
