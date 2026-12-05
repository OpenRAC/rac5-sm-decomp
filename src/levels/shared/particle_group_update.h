    ParticleGroup *node = group->next;

    while (node != group) {
        func_075AC0(node, group->parameters);
        node = node->next;
    }
