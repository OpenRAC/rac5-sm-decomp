    void **slot = object->particle_slots + 1;
    unsigned int i = 0;

    do {
        release_particle(slot);
        ++i;
        ++slot;
    } while (i < 4);
