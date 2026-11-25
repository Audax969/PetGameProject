#pragma once

enum class PetType { Cat, Parrot };

struct Pet {
    PetType type;
    int level = 1;
};
