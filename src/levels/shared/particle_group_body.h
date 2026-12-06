    tParBlock *block;

    block = &PARTICLE_BLOCKS[count];
    group->count = count;
    group->list[0] = group;
    group->list[1] = group;
    group->list[2] = group;
    group->list[3] = group;
    group->mode = mode;
    group->max = PARTICLE_MODES[mode] / block->size - 1;
