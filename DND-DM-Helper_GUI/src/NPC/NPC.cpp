#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <yaml-cpp/yaml.h>
#include <QCoreApplication>

#include "../include/NPC/alignment.h"
#include "../include/NPC/classtype.h"
#include "../include/NPC/divinite.h"
#include "../include/NPC/Race.h"
#include "../include/NPC/NPC.h"

namespace DND_GM_Helper_N {
namespace NPC_N {

NPC npc;

static const int XP_TABLE[21] = {
    0,       // index 0 — unused
    0,       // level 1
    1000,    // level 2
    3000,    // level 3
    6000,    // level 4
    10000,   // level 5
    15000,   // level 6
    21000,   // level 7
    28000,   // level 8
    36000,   // level 9
    45000,   // level 10
    55000,   // level 11
    66000,   // level 12
    78000,   // level 13
    91000,   // level 14
    105000,  // level 15
    120000,  // level 16
    136000,  // level 17
    153000,  // level 18
    171000,  // level 19
    190000   // level 20
};

Race NPC::Get_Random_Race() {
    QString configPath = QCoreApplication::applicationDirPath() + "/conf/npc_conf.yaml";
    YAML::Node config = YAML::LoadFile(configPath.toStdString());
    YAML::Node racesNode = config["npc_conf"]["race"];
    if (!racesNode || !racesNode.IsSequence()) {
        std::cerr << "race node missing or not a sequence\n";
        return Race();
    }
    std::vector<std::string> races = racesNode.as<std::vector<std::string>>();
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, races.size() - 1);
    std::string selectedRace = races[dis(gen)];
    Race r(selectedRace);
    r.set_usualname(config, r.name);
    return r;
}

ClassType NPC::Get_Random_Class() {
    YAML::Node config = YAML::LoadFile("conf/npc_conf.yaml");
    YAML::Node classesNode = config["npc_conf"]["Classtype"];
    if (!classesNode || !classesNode.IsSequence()) {
        std::cerr << "Classtype node missing or not a sequence\n";
        return ClassType();
    }
    std::vector<std::string> classes = classesNode.as<std::vector<std::string>>();
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, classes.size() - 1);
    ClassType ct(classes[dis(gen)]);
    ct.set_usualLastname(config, ct.name);
    return ct;
}

Divinite NPC::Get_Random_Divinity() {
    YAML::Node config = YAML::LoadFile("conf/npc_conf.yaml");
    YAML::Node divinitiesNode = config["npc_conf"]["Divinite"];
    if (!divinitiesNode || !divinitiesNode.IsSequence()) {
        std::cerr << "Divinite node missing or not a sequence\n";
        return Divinite();
    }
    std::vector<std::string> divinities = divinitiesNode.as<std::vector<std::string>>();
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, divinities.size() - 1);
    std::string chosenDivinity = divinities[dis(gen)];
    // Fetch alignment details
    YAML::Node divinityDetails = config["npc_conf"]["DivinityDetails"][chosenDivinity];
    Alignment alignment;
    if (divinityDetails) {
        alignment.part1_of_alignment = divinityDetails["Alignment1"].as<std::string>();
        alignment.part2_of_alignment = divinityDetails["Alignment2"].as<std::string>();
    }
    Divinite d(chosenDivinity, alignment);
    return d;
}

int NPC::Calculate_Carecteristics() {
    int Diceroll;
    int D1 = rand() % 6 + 1;
    int D2 = rand() % 6 + 1;
    int D3 = rand() % 6 + 1;
    int D4 = rand() % 6 + 1;
    if (D1 < D2) std::swap(D1, D2);
    if (D1 < D3) std::swap(D1, D3);
    if (D1 < D4) std::swap(D1, D4);
    if (D2 < D3) std::swap(D2, D3);
    if (D2 < D4) std::swap(D2, D4);
    if (D3 < D4) std::swap(D3, D4);
    Diceroll = D1 + D2 + D3;
    return Diceroll;
}

void NPC::Print_NPC_Stats() {
    std::cout
        << "Name : "          << name                          << "\n"
        << "Last Name : "     << last_name                      << "\n"
        << "Race : "          << race.name                     << "\n"
        << "Class : "         << classtype.name                << "\n"
        << "Sexe : "          << sexe                          << "\n"
        << "Age : "           << age                           << "\n"
        << "Size : "          << size << " (" << size_category << ")\n"
        << "HP : "            << hp                            << "\n"
        << "Alignment : "     << alignment.part1_of_alignment << " " << alignment.part2_of_alignment << "\n"
        << "Divinity : "      << divinity.name                 << "\n"
        << "Divinity Alignment : " << divinity.alignment.part1_of_alignment << " " << divinity.alignment.part2_of_alignment << "\n"
        << "Level : "         << level                         << "\n"
        << "XP : "            << xp                            << "\n"
        << "-----------------------------------------------\n"
        << "Strength : "      << str                           << "\n"
        << "Dexterity : "     << dex                           << "\n"
        << "Constitution : "  << con                           << "\n"
        << "Intelligence : "  << intl                           << "\n"
        << "Wisdom : "        << wis                           << "\n"
        << "Charisma : "      << car                           << "\n"
        << "AC : "            << ac                            << "\n";
}

int NPC::XPFromLVL(int level) {
    if (level < 1)  return XP_TABLE[1];
    if (level > 20) return XP_TABLE[20];
    return XP_TABLE[level];
}

int NPC::LVLFromXP(int xp) {
    if (xp <= 0)                return 1;
    if (xp >= XP_TABLE[20])     return 20;
    int lvl = 1;
    while (lvl < 20 && xp >= XP_TABLE[lvl + 1])
        lvl++;
    return lvl;
}

void NPC::Calculat_Bonus(std::string What_carak){
    if (What_carak == "FOR"){
        str_bonus = (str / 2) - 5;
    }
    else if (What_carak == "DEX"){
        dex_bonus = (dex / 2) - 5;
    }
    else if (What_carak == "CON"){
        con_bonus = (con / 2) - 5;
    }
    else if (What_carak == "INT"){
        intl_bonus = (intl / 2) - 5;
    }
    else if (What_carak == "SAG"){
        wis_bonus = (wis / 2) - 5;
    }
    else if (What_carak == "CHA"){
        car_bonus = (car / 2) - 5;
    }
    else if (What_carak == "ALL") {
        str_bonus = (str / 2) - 5;
        dex_bonus = (dex / 2) - 5;
        con_bonus = (con / 2) - 5;
        intl_bonus = (intl / 2) - 5;
        wis_bonus = (wis / 2) - 5;
        car_bonus = (car / 2) - 5;
    }
}

int NPC::Calculat_CA() {
    ac = 10;
    ac = ac + dex_bonus;
    if (size_category == "Tiny") {ac = ac + 2;}
    else if (size_category == "Small") {ac = ac + 1;}
    else if (size_category == "Large") {ac = ac - 1;}
    else if (size_category == "Huge") {ac = ac - 2;}
    ac = ac + natural_armor;
    ac = ac + armor.prot;
    ac = ac + shield.prot;
    return ac;
}

void NPC::Reset_All_Stats() {
    name = "";
    last_name = "";
    race.name = "";
    race.usual_names.clear();
    race.max_age = 0;
    race.max_size = 0;
    classtype.name = "";
    classtype.hp_dice = 0;
    classtype.usual_last_names.clear();
    classtype.has_light_armor = false;
    classtype.has_mid_armor = false;
    classtype.has_heavy_armor = false;
    classtype.has_shild = false;
    classtype.has_targe = false;
    classtype.has_simple_light = false;
    classtype.has_simple_one_handed = false;
    classtype.has_simple_two_handed = false;
    classtype.has_simple_ranged = false;
    classtype.has_martial_light = false;
    classtype.has_martial_one_handed = false;
    classtype.has_martial_two_handed = false;
    classtype.has_martial_ranged = false;
    classtype.has_exotic_light = false;
    classtype.has_exotic_one_handed = false;
    classtype.has_exotic_two_handed = false;
    classtype.has_exotic_ranged = false;
    sexe = "";
    age = 0;
    size = 0;
    size_category = "";
    level = 1;
    xp = 0;
    hp = 0;
    str = 10;
    str_bonus = 0;
    dex = 10;
    dex_bonus = 0;
    con = 10;
    con_bonus = 0;
    intl = 10;
    intl_bonus = 0;
    wis = 10;
    wis_bonus = 0;
    car = 10;
    car_bonus = 0;
    ac = 10;
    natural_armor = 0;
    alignment.part1_of_alignment = "";
    alignment.part2_of_alignment = "";
    alignment.index = -1;
    divinity.alignment.part1_of_alignment = "";
    divinity.alignment.part2_of_alignment = "";
    divinity.alignment.index = -1;
    divinity.index = -1;
    divinity.name = "";
    armor.name = "";
    armor.file_name = "";
    armor.max_dex_bonus = 0;
    armor.weigh = 0;
    armor.price = 0;
    armor.prot = 0;
    armor.type = "";
    armor.as_iron = false;
    armor.index = -1;
    armor.is_shild = false;
    shield.name = "";
    shield.file_name = "";
    shield.max_dex_bonus = 0;
    shield.weigh = 0;
    shield.price = 0;
    shield.prot = 0;
    shield.type = "";
    shield.as_iron = false;
    shield.index = -1;
    shield.is_shild = false;
    weapon1.name = "";
    weapon1.attack.num_of_dice = 0;
    weapon1.attack.dice_value = 0;
    weapon1.index = -1;
    weapon1.weigh = 0;
    weapon1.price = 0;
    weapon1.type = "";
    weapon2.name = "";
    weapon2.attack.num_of_dice = 0;
    weapon2.attack.dice_value = 0;
    weapon2.index = -1;
    weapon2.weigh = 0;
    weapon2.price = 0;
    weapon2.type = "";
    weapon3.name = "";
    weapon3.attack.num_of_dice = 0;
    weapon3.attack.dice_value = 0;
    weapon3.index = -1;
    weapon3.weigh = 0;
    weapon3.price = 0;
    weapon3.type = "";
    weapon4.name = "";
    weapon4.attack.num_of_dice = 0;
    weapon4.attack.dice_value = 0;
    weapon4.index = -1;
    weapon4.weigh = 0;
    weapon4.price = 0;
    weapon4.type = "";
    weapon5.name = "";
    weapon5.attack.num_of_dice = 0;
    weapon5.attack.dice_value = 0;
    weapon5.index = -1;
    weapon5.weigh = 0;
    weapon5.price = 0;
    weapon5.type = "";
    temp_item_name = "";
    temp_item_description = "";
    temp_item_prix = 0;
    temp_item_poids = 0;
    item_vector.clear();
}

void NPC::Calculat_Carak_Race_bonus() {
    if (DND_GM_Helper_N::NPC_N::npc.race.name == "Elf") {
        DND_GM_Helper_N::NPC_N::npc.dex = DND_GM_Helper_N::NPC_N::npc.dex + 2;
        DND_GM_Helper_N::NPC_N::npc.con = DND_GM_Helper_N::NPC_N::npc.con - 2;
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("DEX");
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("CON");
    }
    else if (DND_GM_Helper_N::NPC_N::npc.race.name == "Dwarf") {
        DND_GM_Helper_N::NPC_N::npc.con = DND_GM_Helper_N::NPC_N::npc.con + 2;
        DND_GM_Helper_N::NPC_N::npc.wis = DND_GM_Helper_N::NPC_N::npc.wis - 2;
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("CON");
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("CHA");
    }
    else if (DND_GM_Helper_N::NPC_N::npc.race.name == "Halfling") {
        DND_GM_Helper_N::NPC_N::npc.dex = DND_GM_Helper_N::NPC_N::npc.dex + 2;
        DND_GM_Helper_N::NPC_N::npc.str = DND_GM_Helper_N::NPC_N::npc.str - 2;
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("DEX");
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("FOR");
    }
    else if (DND_GM_Helper_N::NPC_N::npc.race.name == "Gnome") {
        DND_GM_Helper_N::NPC_N::npc.con = DND_GM_Helper_N::NPC_N::npc.con + 2;
        DND_GM_Helper_N::NPC_N::npc.str = DND_GM_Helper_N::NPC_N::npc.str - 2;
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("CON");
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("FOR");
    }
    else if (DND_GM_Helper_N::NPC_N::npc.race.name == "Half-Orc") {
        DND_GM_Helper_N::NPC_N::npc.str = DND_GM_Helper_N::NPC_N::npc.str + 2;
        DND_GM_Helper_N::NPC_N::npc.intl = DND_GM_Helper_N::NPC_N::npc.intl - 2;
        DND_GM_Helper_N::NPC_N::npc.car = DND_GM_Helper_N::NPC_N::npc.car - 2;
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("FOR");
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("INT");
        DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("CHA");
    }
}

void NPC::Get_Random_Natural_Armor() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1 , 4);
    natural_armor = dis(gen);
}

void NPC::SizeCategoryfromSize() {
    if (size <= 20)  size_category = "Tiny";
    else if (size <= 100)  size_category = "Small";
    else if (size <= 190)  size_category = "Medium";
    else if (size <= 320)  size_category = "Large";
    else if (size <= 640)  size_category = "Huge";
    else size_category = "Gargantuan";
}

DND_GM_Helper_N::Inventory_N::Item* NPC::NewItem(std::string iName , std::string idescription , int iPrix , int iPoids) {
    return new DND_GM_Helper_N::Inventory_N::Item(iName , idescription , iPrix , iPoids);
}

// int NPC::Get_non_random_int(int min , int med , int max) {
// }

} // namespace NPC_N
} // namespace DND_GM_Helper_N
