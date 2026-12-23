    FlamethrowerParticles *particles = object->particles;

    if (particles->state_08 != 0) {
        unsigned int i = 0;
        for (; i < particles->count; ) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 2 of 37 words differ */
                if (particles->slots[i] != 0) {
                    if (particles->slots[i] == ACTIVE_PARTICLE) {
                        ACTIVE_PARTICLE = 0;
                    } else {
                        DESTROY_PARTICLE(particles->slots[i]);
                    }
                }
                particles->slots[i] = 0;
            } while (0);
            ++i;
        }
    }
    particles->state_00 = 0;
