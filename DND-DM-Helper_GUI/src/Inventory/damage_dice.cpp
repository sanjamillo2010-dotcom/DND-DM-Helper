#include "../include/Inventory/damage_dice.h"

namespace DND_GM_Helper_N {
namespace Inventory_N {

Damage_Dice::Damage_Dice() {}

void Damage_Dice::Set_Damage_Dice(int i_num_of_dice , int i_num_of_value) {
    num_of_dice = i_num_of_dice;
    dice_value = i_num_of_value;
}

} // namespace Inventory_N
} // namespace DND_GM_Helper_N
