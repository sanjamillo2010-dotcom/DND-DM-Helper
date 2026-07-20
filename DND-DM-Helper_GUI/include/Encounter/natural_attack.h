#ifndef NATURAL_ATTACK_H
#define NATURAL_ATTACK_H

#include <string>

#include "../include/Inventory/damage_dice.h"

namespace DND_GM_Helper_N {
namespace Encounter_N {

class Natural_Attack
{
public:
    Natural_Attack(std::string iname , DND_GM_Helper_N::Inventory_N::Damage_Dice idamage , std::string idescription);
    std::string name;
    DND_GM_Helper_N::Inventory_N::Damage_Dice damage;
    std::string description;

    void set_natural_attack(std::string iname , DND_GM_Helper_N::Inventory_N::Damage_Dice idamage , std::string idescription);
};

} // Encounter_N
} // DND_GM_Helper_N

#endif // NATURAL_ATTACK_H
