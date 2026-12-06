    Link *link;

    actor->state = 6;
    link = actor->link;
    actor->value_70 = 0;
    if (link->enabled != 0)
        func_027F90(actor->target);
