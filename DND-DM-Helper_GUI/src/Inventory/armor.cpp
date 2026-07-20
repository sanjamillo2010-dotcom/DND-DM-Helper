#include "../include/Inventory/armor.h"


namespace DND_GM_Helper_N {
namespace Inventory_N {

Armor::Armor() {}

void Armor::Get_Stats_from_YAML(std::string ArmorName, YAML::Node ArmorNODE) {
    YAML::Node armorData;

    if (ArmorNODE["Armor_conf"] &&
        ArmorNODE["Armor_conf"]["Armors"] &&
        ArmorNODE["Armor_conf"]["Armors"][ArmorName]) {
        armorData = ArmorNODE["Armor_conf"][ArmorName];
    } else {
        throw std::runtime_error("Armor '" + ArmorName + "' not found in YAML node.");
    }

    name         = armorData["Name"].as<std::string>();
    price         = armorData["Prix"].as<int>();
    prot         = armorData["Prot"].as<int>();
    max_dex_bonus = armorData["MaxDEX_Bonus"].as<int>();
    weigh        = armorData["Poids"].as<int>();
    type         = armorData["Type"].as<std::string>();
    is_shild      = armorData["isShild"].as<bool>();
}

}//Inventory
}//DND_GM_Helper_N
