#ifndef NPC_H
#define NPC_H

#include <string>
#include <yaml-cpp/yaml.h>

#include "../include/NPC/Race.h"
#include "../include/NPC/classtype.h"
#include "../include/NPC/alignment.h"
#include "../include/Inventory/weapon.h"
#include "../include/NPC/divinite.h"
#include "../include/Inventory/armor.h"
#include "../include/Inventory/item.h"

namespace DND_GM_Helper_N {
namespace NPC_N {

class NPC {
public:
    std::string name;
    std::string last_name;
    Race race;
    ClassType classtype;
    std::string sexe;
    int age = 0;
    int size = 0;
    std::string size_category = "";
    int level = 1;
    int xp = 0;
    int hp = 0;
    int str = 10;
    int str_bonus;
    int dex = 10;
    int dex_bonus;
    int con = 10;
    int con_bonus;
    int intl = 10;
    int intl_bonus;
    int wis = 10;
    int wis_bonus;
    int car = 10;
    int car_bonus;
    int ac = 10;
    int natural_armor = 0;
    DND_GM_Helper_N::Inventory_N::Armor armor;
    DND_GM_Helper_N::Inventory_N::Armor shield;
    DND_GM_Helper_N::Inventory_N::Weapon weapon1;
    DND_GM_Helper_N::Inventory_N::Weapon weapon2;
    DND_GM_Helper_N::Inventory_N::Weapon weapon3;
    DND_GM_Helper_N::Inventory_N::Weapon weapon4;
    DND_GM_Helper_N::Inventory_N::Weapon weapon5;
    std::string temp_item_name;
    std::string temp_item_description;
    int temp_item_prix;
    int temp_item_poids;
    std::vector<Inventory_N::Item*> item_vector;
    Alignment alignment;
    Divinite divinity;
    void Print_NPC_Stats();
    Race Get_Random_Race();
    ClassType Get_Random_Class();
    Divinite Get_Random_Divinity();
    int Calculate_Carecteristics();
    void Get_NPC_Race();
    int XPFromLVL(int lvl);
    int LVLFromXP(int xp);
    void SizeCategoryfromSize();
    void Calculat_Bonus(std::string What_carak);
    int Calculat_CA();
    void Reset_All_Stats();
    void Calculat_Carak_Race_bonus();
    void Get_Random_Natural_Armor();
    // int Get_non_random_int(int min , int med , int max);
    Inventory_N::Item* NewItem(std::string iName , std::string idescription , int iPrix , int iPoids);

    NPC() = default;
};

extern NPC npc;

}// namespace NPC_N
}// namespace DND_GM_Helper_N

#endif // NPC_H
