#ifndef WEAPON_H
#define WEAPON_H

#include "../include/Inventory/damage_dice.h"

#include <iostream>

namespace DND_GM_Helper_N {
namespace Inventory_N {


class Weapon {
public:
    std::string name;
    Damage_Dice attack;
    int price; //1 = 1 pc | 10 = 1 pa | 100 = 1 po | 1000 = 1 pp |
    int weigh; //en 'g'
    std::string type;
    int index;
    Weapon() = default;
};

} // namespace Inventory_N
} // namespace DND_GM_Helper_N

#endif // WEAPON_H
