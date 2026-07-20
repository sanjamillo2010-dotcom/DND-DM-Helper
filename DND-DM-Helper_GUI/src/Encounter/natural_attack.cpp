#include "../../include/Encounter/natural_attack.h"

namespace DND_GM_Helper_N {
namespace Encounter_N {

Natural_Attack::Natural_Attack(std::string iname , DND_GM_Helper_N::Inventory_N::Damage_Dice idamage , std::string idescription):
    name(iname),
    damage(idamage),
    description(idescription)
{}

void Natural_Attack::set_natural_attack(std::string iname , DND_GM_Helper_N::Inventory_N::Damage_Dice idamage , std::string idescription) {
    name = iname;
    damage = idamage;
    description = idescription;
}

} // Encounter_N
} //DND_GM_Helper_N

