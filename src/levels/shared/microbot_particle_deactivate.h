    struct MicroBotParticleSlots *particles = object->particles;

    if (particles->first != 0) {
        release_microbot_particle(particles->first);
        particles->first = 0;
    }
    do {
        if (particles->second != 0) {
            release_microbot_particle(particles->second);
            particles->second = 0;
        }
    } while (0);
    particles->state_20 = 0;
