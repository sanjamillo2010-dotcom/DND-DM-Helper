#include "../include/UI/npcbattlestats.h"
#include "ui_npcbattlestats.h"
#include "../include/NPC/NPC.h"
#include "../include/UI/widget.h"

#include <random>
#include <yaml-cpp/yaml.h>
#include <iostream>
#include <fstream>
#include <qsettings.h>

YAML::Node config = YAML::LoadFile("conf/armor_conf.yaml");
YAML::Node WeaponConfig = YAML::LoadFile("conf/weapon_conf.yaml");
YAML::Node npcConfig = YAML::LoadFile("conf/npc_conf.yaml");
YAML::Node ItemConfig = YAML::LoadFile("conf/item_conf.yaml");

YAML::Node Armors = config["Armor_conf"]["Armors"];
YAML::Node Light_Armors_list = config["Armor_conf"]["Armors_list"]["light_armor"];
YAML::Node Mid_Armors_list = config["Armor_conf"]["Armors_list"]["mid_armor"];
YAML::Node Heavy_Armors_list = config["Armor_conf"]["Armors_list"]["heavy_armor"];
YAML::Node Shild_list = config["Armor_conf"]["Armors_list"]["shild"];

YAML::Node Weapon_list = WeaponConfig["Weapon_conf"]["Weapon_list"];
YAML::Node Weapon_class_Specifique_list = WeaponConfig["Weapon_conf"]["Weapon_list_class_specifique"]["List_of_class"];

YAML::Node Item_list = ItemConfig["Item_conf"]["Item_List"];

NPCbattlestats::NPCbattlestats(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::NPCbattlestats)
{
    ui->setupUi(this);
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_light_armor == true) {
        for (const auto& Armor : Light_Armors_list ) {
            std::string ArmorFileName = Armor.as<std::string>();
            bool isShild = Armors[ArmorFileName]["isShild"].as<bool>();
            bool HasIron = config["Armor_conf"]["Armors"][ArmorFileName]["asIron"].as<bool>();
            if (isShild == false) {
                if (DND_GM_Helper_N::NPC_N::npc.classtype.name == "Druid" && HasIron == true) {
                    continue;
                }
                std::string ArmorName = Armors[ArmorFileName]["Name"].as<std::string>();
                std::string ArmorProt = Armors[ArmorFileName]["Prot"].as<std::string>();
                std::string ArmorEntry = ArmorName + " ( +" + ArmorProt + " CA )";
                ui->DDArmorin->addItem(QString::fromStdString(ArmorEntry));
            }
        }
    }

    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_mid_armor == true) {
        for (const auto& Armor : Mid_Armors_list ) {
            std::string ArmorFileName = Armor.as<std::string>();
            bool isShild = Armors[ArmorFileName]["isShild"].as<bool>();
            bool HasIron = config["Armor_conf"]["Armors"][ArmorFileName]["asIron"].as<bool>();
            if (isShild == false) {
                if (DND_GM_Helper_N::NPC_N::npc.classtype.name == "Druid" && HasIron == true) {
                    continue;
                }
                std::string ArmorName = Armors[ArmorFileName]["Name"].as<std::string>();
                std::string ArmorProt = Armors[ArmorFileName]["Prot"].as<std::string>();
                std::string ArmorEntry = ArmorName + " ( +" + ArmorProt + " CA )";
                ui->DDArmorin->addItem(QString::fromStdString(ArmorEntry));
            }
        }
    }

    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_heavy_armor == true) {
        for (const auto& Armor : Heavy_Armors_list ) {
            std::string ArmorFileName = Armor.as<std::string>();
            bool isShild = Armors[ArmorFileName]["isShild"].as<bool>();
            if (isShild == false) {
                std::string ArmorName = Armors[ArmorFileName]["Name"].as<std::string>();
                std::string ArmorProt = Armors[ArmorFileName]["Prot"].as<std::string>();
                std::string ArmorEntry = ArmorName + " ( +" + ArmorProt + " CA )";
                ui->DDArmorin->addItem(QString::fromStdString(ArmorEntry));
            }
        }
    }

    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_shild == true) {
        for (const auto& Armor : Shild_list) {
            std::string ArmorFileName = Armor.as<std::string>();
            if (ArmorFileName == "targe" && !DND_GM_Helper_N::NPC_N::npc.classtype.has_targe) {
                continue;
            }
            std::string ArmorName = Armors[ArmorFileName]["Name"].as<std::string>();
            std::string ArmorProt = Armors[ArmorFileName]["Prot"].as<std::string>();
            std::string ArmorEntry = ArmorName + " (+" + ArmorProt + " CA)";
            ui->DDShieldin->addItem(QString::fromStdString(ArmorEntry));
        }
    }
    YAML::Node UnarmedKey_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["unarmed"];
    for (const auto& UnarmedKey : UnarmedKey_list) {
        std::string Unarmed_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][UnarmedKey.as<std::string>()]["Name"].as<std::string>();
        std::string Unarmed_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][UnarmedKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
        std::string Unarmed_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][UnarmedKey.as<std::string>()]["Dice_Value"].as<std::string>();
        std::string Entry = Unarmed_WeaponName + " : " + Unarmed_Num_of_Dice + "d" + Unarmed_Dice_Value;
        ui->ddWeapons1->addItem(QString::fromStdString(Entry));
        ui->ddWeapons2->addItem(QString::fromStdString(Entry));
        ui->ddWeapons3->addItem(QString::fromStdString(Entry));
        ui->ddWeapons4->addItem(QString::fromStdString(Entry));
        ui->ddWeapons5->addItem(QString::fromStdString(Entry));

    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_simple_light == true) {
        YAML::Node simple_light_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["simple_light"];
        for (const auto& WeaponKey : simple_light_list) {
            std::string simple_light_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string simple_light_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string simple_light_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = simple_light_WeaponName + " : " + simple_light_Num_of_Dice + "d" + simple_light_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_simple_one_handed == true) {
        YAML::Node simple_one_handed_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["simple_one_handed"];
        for (const auto& WeaponKey : simple_one_handed_list) {
            std::string simple_one_handed_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string simple_one_handed_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string simple_one_handed_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = simple_one_handed_WeaponName + " : " + simple_one_handed_Num_of_Dice + "d" + simple_one_handed_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_simple_two_handed == true) {
        YAML::Node simple_two_handed_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["simple_two_handed"];
        for (const auto& WeaponKey : simple_two_handed_list) {
            std::string simple_two_handed_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string simple_two_handed_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string simple_two_handed_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = simple_two_handed_WeaponName + " : " + simple_two_handed_Num_of_Dice + "d" + simple_two_handed_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_simple_ranged == true) {
        YAML::Node simple_ranged_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["simple_ranged"];
        for (const auto& WeaponKey : simple_ranged_list) {
            std::string simple_ranged_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string simple_ranged_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string simple_ranged_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = simple_ranged_WeaponName + " : " + simple_ranged_Num_of_Dice + "d" + simple_ranged_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_martial_light == true) {
        YAML::Node martial_light_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["martial_light"];
        for (const auto& WeaponKey : martial_light_list) {
            std::string martial_light_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string martial_light_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string martial_light_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = martial_light_WeaponName + " : " + martial_light_Num_of_Dice + "d" + martial_light_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_martial_one_handed == true) {
        YAML::Node martial_one_handed_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["martial_one_handed"];
        for (const auto& WeaponKey : martial_one_handed_list) {
            std::string martial_one_handed_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string martial_one_handed_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string martial_one_handed_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = martial_one_handed_WeaponName + " : " + martial_one_handed_Num_of_Dice + "d" + martial_one_handed_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_martial_two_handed == true) {
        YAML::Node martial_two_handed_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["martial_two_handed"];
        for (const auto& WeaponKey : martial_two_handed_list) {
            std::string martial_two_handed_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string martial_two_handed_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string martial_two_handed_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = martial_two_handed_WeaponName + " : " + martial_two_handed_Num_of_Dice + "d" + martial_two_handed_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_martial_ranged == true) {
        YAML::Node martial_ranged_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["martial_ranged"];
        for (const auto& WeaponKey : martial_ranged_list) {
            std::string martial_ranged_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string martial_ranged_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string martial_ranged_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = martial_ranged_WeaponName + " : " + martial_ranged_Num_of_Dice + "d" + martial_ranged_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_exotic_light == true) {
        YAML::Node exotic_light_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["exotic_light"];
        for (const auto& WeaponKey : exotic_light_list) {
            std::string exotic_light_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string exotic_light_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string exotic_light_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = exotic_light_WeaponName + " : " + exotic_light_Num_of_Dice + "d" + exotic_light_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_exotic_one_handed == true) {
        YAML::Node exotic_one_handed_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["exotic_one_handed"];
        for (const auto& WeaponKey : exotic_one_handed_list) {
            std::string exotic_one_handed_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string exotic_one_handed_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string exotic_one_handed_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = exotic_one_handed_WeaponName + " : " + exotic_one_handed_Num_of_Dice + "d" + exotic_one_handed_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_exotic_two_handed == true) {
        YAML::Node exotic_two_handed_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["exotic_two_handed"];
        for (const auto& WeaponKey : exotic_two_handed_list) {
            std::string exotic_two_handed_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string exotic_two_handed_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string exotic_two_handed_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = exotic_two_handed_WeaponName + " : " + exotic_two_handed_Num_of_Dice + "d" + exotic_two_handed_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.has_exotic_ranged == true) {
        YAML::Node exotic_ranged_list = WeaponConfig["Weapon_conf"]["Weapon_list"]["exotic_ranged"];
        for (const auto& WeaponKey : exotic_ranged_list) {
            std::string exotic_ranged_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string exotic_ranged_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string exotic_ranged_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = exotic_ranged_WeaponName + " : " + exotic_ranged_Num_of_Dice + "d" + exotic_ranged_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    std::vector<std::string> class_Specifique_list;
    for (const auto& Node : Weapon_class_Specifique_list) {
        class_Specifique_list.push_back(Node.as<std::string>());
    }
    if (std::find(class_Specifique_list.begin(), class_Specifique_list.end(), DND_GM_Helper_N::NPC_N::npc.classtype.name) != class_Specifique_list.end()) {
        YAML::Node Specifique_Weapon_list = WeaponConfig["Weapon_conf"]["Weapon_list_class_specifique"][DND_GM_Helper_N::NPC_N::npc.classtype.name];
        for (const auto& WeaponKey : Specifique_Weapon_list) {
            std::string Specifique_Weapon_WeaponName = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Name"].as<std::string>();
            std::string Specifique_Weapon_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Num_of_Dice"].as<std::string>();
            std::string Specifique_Weapon_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey.as<std::string>()]["Dice_Value"].as<std::string>();
            std::string Entry = Specifique_Weapon_WeaponName + " : " + Specifique_Weapon_Num_of_Dice + "d" + Specifique_Weapon_Dice_Value;
            ui->ddWeapons1->addItem(QString::fromStdString(Entry));
            ui->ddWeapons2->addItem(QString::fromStdString(Entry));
            ui->ddWeapons3->addItem(QString::fromStdString(Entry));
            ui->ddWeapons4->addItem(QString::fromStdString(Entry));
            ui->ddWeapons5->addItem(QString::fromStdString(Entry));
        }
    }
    if (DND_GM_Helper_N::NPC_N::npc.classtype.name == "Cleric") {
        if (DND_GM_Helper_N::NPC_N::npc.divinity.name.empty()) {
            std::cout << "Cleric has no divinity assigned, skipping favored weapon." << std::endl;
        } else {
            std::string deityName = DND_GM_Helper_N::NPC_N::npc.divinity.name;
            YAML::Node weaponNode = npcConfig["npc_conf"]["DivinityDetails"][deityName]["FavoritWeapon"];
            if (!weaponNode.IsDefined()) {
                std::cout << "WARNING: Deity [" << deityName << "] not found in DivinityDetails" << std::endl;
            } else {
                std::string FavoritWeapon = weaponNode.as<std::string>();
                std::string FavoritWeapon_Name = WeaponConfig["Weapon_conf"]["Weapons"][FavoritWeapon]["Name"].as<std::string>();
                std::string FavoritWeapon_Num_of_Dice = WeaponConfig["Weapon_conf"]["Weapons"][FavoritWeapon]["Num_of_Dice"].as<std::string>();
                std::string FavoritWeapon_Dice_Value = WeaponConfig["Weapon_conf"]["Weapons"][FavoritWeapon]["Dice_Value"].as<std::string>();
                std::string Entry = FavoritWeapon_Name + " : " + FavoritWeapon_Num_of_Dice + "d" + FavoritWeapon_Dice_Value;
                ui->ddWeapons1->addItem(QString::fromStdString(Entry));
                ui->ddWeapons2->addItem(QString::fromStdString(Entry));
                ui->ddWeapons3->addItem(QString::fromStdString(Entry));
                ui->ddWeapons4->addItem(QString::fromStdString(Entry));
                ui->ddWeapons5->addItem(QString::fromStdString(Entry));
            }
        }
    }
    ui->ddItems->addItem(QString::fromStdString("Select an item..."));  // index 0 placeholder
    for (const auto& Node : Item_list) {
        std::string key = Node.as<std::string>();
        std::string itemName = ItemConfig["Item_conf"]["Items"][key]["Name"].as<std::string>();
        int prix = ItemConfig["Item_conf"]["Items"][key]["Prix"].as<int>();
        int poids = ItemConfig["Item_conf"]["Items"][key]["Poids"].as<int>();
        std::string entry = itemName + " | " + std::to_string(prix) + " pc | " + std::to_string(poids) + " g";
        ui->ddItems->addItem(
            QString::fromStdString(entry),
            QString::fromStdString(key)
            );
    }

    DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("ALL");
    DND_GM_Helper_N::NPC_N::npc.Calculat_CA();
    ui->txtStrin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.str));
    ui->txtDexin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.dex));
    ui->TxtConin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.con));
    ui->txtIntin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.intl));
    ui->txtWisin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.wis));
    ui->txtChain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.car));
    ui->txtcain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.ac));
    ui->txtNAin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.natural_armor));
    ui->DDArmorin->setCurrentIndex(0);
    ui->DDShieldin->setCurrentIndex(0);
    ui->txtcain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.ac));
    ui->ddWeapons1->setCurrentIndex(DND_GM_Helper_N::NPC_N::npc.weapon1.index);
    ui->ddWeapons2->setCurrentIndex(DND_GM_Helper_N::NPC_N::npc.weapon2.index);
    ui->ddWeapons3->setCurrentIndex(DND_GM_Helper_N::NPC_N::npc.weapon3.index);
    ui->ddWeapons4->setCurrentIndex(DND_GM_Helper_N::NPC_N::npc.weapon4.index);
    ui->ddWeapons5->setCurrentIndex(DND_GM_Helper_N::NPC_N::npc.weapon5.index);
}

NPCbattlestats::~NPCbattlestats()
{
    delete ui;
}


void NPCbattlestats::on_txtStrin_textChanged(const QString &arg1)
{
    DND_GM_Helper_N::NPC_N::npc.str =  ui->txtStrin->text().toInt();
    DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("FOR");
}


void NPCbattlestats::on_butBackin_clicked()
{
    Widget *widget = new Widget();
    widget->show();
    this->close();
}

void NPCbattlestats::on_txtDexin_textChanged(const QString &arg1)
{
    DND_GM_Helper_N::NPC_N::npc.dex =  ui->txtDexin->text().toInt();
    DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("DEX");
}

void NPCbattlestats::on_TxtConin_textChanged(const QString &arg1)
{
    DND_GM_Helper_N::NPC_N::npc.con =  ui->TxtConin->text().toInt();
    DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("CON");
}

void NPCbattlestats::on_txtIntin_textChanged(const QString &arg1)
{
    DND_GM_Helper_N::NPC_N::npc.intl =  ui->txtIntin->text().toInt();
    DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("INT");
}

void NPCbattlestats::on_txtWisin_textChanged(const QString &arg1)
{
    DND_GM_Helper_N::NPC_N::npc.wis =  ui->txtWisin->text().toInt();
    DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("SAG");
}

void NPCbattlestats::on_txtChain_textChanged(const QString &arg1)
{
    DND_GM_Helper_N::NPC_N::npc.car =  ui->txtChain->text().toInt();
    DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("CHA");
}

void NPCbattlestats::on_butbonusin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.Calculat_Carak_Race_bonus();
    ui->txtStrin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.str));
    ui->txtDexin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.dex));
    ui->TxtConin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.con));
    ui->txtIntin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.intl));
    ui->txtChain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.car));
}

void NPCbattlestats::on_butaddstrin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.str += 1;
    ui->txtStrin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.str));
}

void NPCbattlestats::on_butsubstrin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.str -= 1;
    ui->txtStrin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.str));
}

void NPCbattlestats::on_butadddexin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.dex += 1;
    ui->txtDexin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.dex));

}

void NPCbattlestats::on_butsubdexin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.dex -= 1;
    ui->txtDexin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.dex));
}

void NPCbattlestats::on_butaddconin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.con += 1;
    ui->TxtConin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.con));
}

void NPCbattlestats::on_butsubconin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.con -= 1;
    ui->TxtConin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.con));
}

void NPCbattlestats::on_butaddintin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.intl += 1;
    ui->txtIntin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.intl));
}

void NPCbattlestats::on_butsubintin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.intl -= 1;
    ui->txtIntin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.intl));
}

void NPCbattlestats::on_butaddwisin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.wis += 1;
    ui->txtWisin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.wis));
}

void NPCbattlestats::on_butsubwisin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.wis -= 1;
    ui->txtWisin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.wis));
}

void NPCbattlestats::on_butaddchain_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.car += 1;
    ui->txtChain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.car));
}

void NPCbattlestats::on_butsubchain_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.car -= 1;
    ui->txtChain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.car));
}

void NPCbattlestats::on_butRandabilityin_clicked()
{
    bool is_ability_valid = false ;
    while (is_ability_valid == false){
        DND_GM_Helper_N::NPC_N::npc.str = DND_GM_Helper_N::NPC_N::npc.Calculate_Carecteristics();
        DND_GM_Helper_N::NPC_N::npc.dex = DND_GM_Helper_N::NPC_N::npc.Calculate_Carecteristics();
        DND_GM_Helper_N::NPC_N::npc.con = DND_GM_Helper_N::NPC_N::npc.Calculate_Carecteristics();
        DND_GM_Helper_N::NPC_N::npc.intl = DND_GM_Helper_N::NPC_N::npc.Calculate_Carecteristics();
        DND_GM_Helper_N::NPC_N::npc.wis = DND_GM_Helper_N::NPC_N::npc.Calculate_Carecteristics();
        DND_GM_Helper_N::NPC_N::npc.car = DND_GM_Helper_N::NPC_N::npc.Calculate_Carecteristics();
        if (DND_GM_Helper_N::NPC_N::npc.str + DND_GM_Helper_N::NPC_N::npc.dex + DND_GM_Helper_N::NPC_N::npc.con + DND_GM_Helper_N::NPC_N::npc.intl + DND_GM_Helper_N::NPC_N::npc.wis + DND_GM_Helper_N::NPC_N::npc.car > 27) {
            is_ability_valid = true;
        }
    }
    ui->txtStrin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.str));
    ui->txtDexin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.dex));
    ui->TxtConin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.con));
    ui->txtIntin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.intl));
    ui->txtWisin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.wis));
    ui->txtChain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.car));
    DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("ALL");
}

void NPCbattlestats::on_txtcain_textChanged(const QString &arg1)
{
    DND_GM_Helper_N::NPC_N::npc.ac = ui->txtcain->text().toInt();
}


void NPCbattlestats::on_butsubACin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.ac -= 1;
    ui->txtcain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.ac));
}


void NPCbattlestats::on_butaddACin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.ac += 1;
    ui->txtcain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.ac));
}

void NPCbattlestats::on_butrandcain_clicked()
{
    std::random_device rdCA;
    std::mt19937 genCA(rdCA());
    std::uniform_int_distribution<> disCA(3 , 20);
    DND_GM_Helper_N::NPC_N::npc.ac = disCA(genCA);
    ui->txtcain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.ac));
}


void NPCbattlestats::on_butCalCAin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.ac = DND_GM_Helper_N::NPC_N::npc.Calculat_CA();
    ui->txtcain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.ac));
}


void NPCbattlestats::on_butResetallstatsin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.Reset_All_Stats();
    ui->txtStrin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.str));
    ui->txtDexin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.dex));
    ui->TxtConin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.con));
    ui->txtIntin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.intl));
    ui->txtWisin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.wis));
    ui->txtChain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.car));
    ui->txtcain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.ac));
    ui->DDArmorin->setCurrentIndex(0);
    ui->DDShieldin->setCurrentIndex(0);
    ui->ddWeapons1->setCurrentIndex(0);
    ui->ddWeapons2->setCurrentIndex(0);
    ui->ddWeapons3->setCurrentIndex(0);
    ui->ddWeapons4->setCurrentIndex(0);
    ui->ddWeapons5->setCurrentIndex(0);
    DND_GM_Helper_N::NPC_N::npc.Calculat_Bonus("ALL");
}

void NPCbattlestats::on_txtNAin_textChanged(const QString &arg1)
{
    DND_GM_Helper_N::NPC_N::npc.natural_armor = ui->txtNAin->text().toInt();
}

void NPCbattlestats::on_butsubNAin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.natural_armor = DND_GM_Helper_N::NPC_N::npc.natural_armor - 1;
    ui->txtNAin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.natural_armor));
}

void NPCbattlestats::on_butaddNAin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.natural_armor = DND_GM_Helper_N::NPC_N::npc.natural_armor + 1;
    ui->txtNAin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.natural_armor));
}

void NPCbattlestats::on_DDArmorin_activated(int index)
{
    DND_GM_Helper_N::NPC_N::npc.armor.index = index;
    if (index > 0) {
        QString selected = ui->DDArmorin->currentText();
        QString ArmorName = selected.split(" (").first();
        ArmorName = ArmorName.toLower();
        ArmorName = ArmorName.replace(" " , "_");

        std::string ArmorKey = ArmorName.toStdString();
        DND_GM_Helper_N::NPC_N::npc.armor.name = config["Armor_conf"]["Armors"][ArmorKey]["Name"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.armor.price = config["Armor_conf"]["Armors"][ArmorKey]["Prix"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.armor.prot = config["Armor_conf"]["Armors"][ArmorKey]["Prot"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.armor.max_dex_bonus = config["Armor_conf"]["Armors"][ArmorKey]["MaxDEX_Bonus"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.armor.weigh = config["Armor_conf"]["Armors"][ArmorKey]["Poids"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.armor.type = config["Armor_conf"]["Armors"][ArmorKey]["Type"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.armor.is_shild = config["Armor_conf"]["Armors"][ArmorKey]["isShild"].as<bool>();
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.armor.name = "";
        DND_GM_Helper_N::NPC_N::npc.armor.price = 0;
        DND_GM_Helper_N::NPC_N::npc.armor.prot = 0;
        DND_GM_Helper_N::NPC_N::npc.armor.weigh = 0;
        DND_GM_Helper_N::NPC_N::npc.armor.type = "";
        DND_GM_Helper_N::NPC_N::npc.armor.is_shild = false;
        DND_GM_Helper_N::NPC_N::npc.armor.as_iron  = false;
    }
    DND_GM_Helper_N::NPC_N::npc.Calculat_CA();
    ui->txtcain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.ac));
}

void NPCbattlestats::on_DDShieldin_activated(int index)
{
    DND_GM_Helper_N::NPC_N::npc.shield.index = index;
    if (index > 0) {
        QString selected = ui->DDShieldin->currentText();
        QString ArmorName = selected.split(" (").first();
        ArmorName = ArmorName.toLower();
        ArmorName = ArmorName.replace(" " , "_");

        std::string ArmorKey = ArmorName.toStdString();
        DND_GM_Helper_N::NPC_N::npc.shield.name = config["Armor_conf"]["Armors"][ArmorKey]["Name"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.shield.price = config["Armor_conf"]["Armors"][ArmorKey]["Prix"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.shield.prot = config["Armor_conf"]["Armors"][ArmorKey]["Prot"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.shield.weigh = config["Armor_conf"]["Armors"][ArmorKey]["Poids"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.shield.type = config["Armor_conf"]["Armors"][ArmorKey]["Type"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.shield.is_shild = config["Armor_conf"]["Armors"][ArmorKey]["isShild"].as<bool>();
        DND_GM_Helper_N::NPC_N::npc.shield.as_iron = config["Armor_conf"]["Armors"][ArmorKey]["asIron"].as<bool>();
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.shield.name = "";
        DND_GM_Helper_N::NPC_N::npc.shield.price = 0;
        DND_GM_Helper_N::NPC_N::npc.shield.prot = 0;
        DND_GM_Helper_N::NPC_N::npc.shield.weigh = 0;
        DND_GM_Helper_N::NPC_N::npc.shield.type = "";
        DND_GM_Helper_N::NPC_N::npc.shield.is_shild = false;
        DND_GM_Helper_N::NPC_N::npc.shield.as_iron  = false;
    }
    DND_GM_Helper_N::NPC_N::npc.Calculat_CA();
    ui->txtcain->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.ac));
}

void NPCbattlestats::on_ddWeapons1_activated(int index)
{
    DND_GM_Helper_N::NPC_N::npc.weapon1.index = index;
    if (index > 0) {
        QString selected = ui->ddWeapons1->currentText();
        QString WeaponName = selected.split(" : ").first();
        WeaponName = WeaponName.toLower();
        WeaponName = WeaponName.replace(" " , "_");
        WeaponName = WeaponName.remove(",");

        std::string WeaponKey = WeaponName.toStdString();
        DND_GM_Helper_N::NPC_N::npc.weapon1.name = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Name"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.weapon1.attack.num_of_dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Num_of_Dice"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon1.attack.dice_value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Dice_Value"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon1.price = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Prix"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon1.weigh = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Poids"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon1.type = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Type"].as<std::string>();
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.weapon1.name = "";
        DND_GM_Helper_N::NPC_N::npc.weapon1.attack.num_of_dice = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon1.attack.dice_value = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon1.price = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon1.weigh = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon1.type = "";
    }
}


void NPCbattlestats::on_ddWeapons2_activated(int index)
{
    DND_GM_Helper_N::NPC_N::npc.weapon2.index = index;
    if (index > 0) {
        QString selected = ui->ddWeapons2->currentText();
        QString WeaponName = selected.split(" : ").first();
        WeaponName = WeaponName.toLower();
        WeaponName = WeaponName.replace(" " , "_");
        WeaponName = WeaponName.remove(",");

        std::string WeaponKey = WeaponName.toStdString();
        DND_GM_Helper_N::NPC_N::npc.weapon2.name = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Name"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.weapon2.attack.num_of_dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Num_of_Dice"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon2.attack.dice_value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Dice_Value"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon2.price = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Prix"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon2.weigh = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Poids"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon2.type = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Type"].as<std::string>();
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.weapon2.name = "";
        DND_GM_Helper_N::NPC_N::npc.weapon2.attack.num_of_dice = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon2.attack.dice_value = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon2.price = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon2.weigh = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon2.type = "";
    }
}


void NPCbattlestats::on_ddWeapons3_activated(int index)
{
    DND_GM_Helper_N::NPC_N::npc.weapon3.index = index;
    if (index > 0) {
        QString selected = ui->ddWeapons3->currentText();
        QString WeaponName = selected.split(" : ").first();
        WeaponName = WeaponName.toLower();
        WeaponName = WeaponName.replace(" " , "_");
        WeaponName = WeaponName.remove(",");

        std::string WeaponKey = WeaponName.toStdString();
        DND_GM_Helper_N::NPC_N::npc.weapon3.name = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Name"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.weapon3.attack.num_of_dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Num_of_Dice"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon3.attack.dice_value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Dice_Value"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon3.price = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Prix"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon3.weigh = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Poids"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon3.type = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Type"].as<std::string>();
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.weapon3.name = "";
        DND_GM_Helper_N::NPC_N::npc.weapon3.attack.num_of_dice = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon3.attack.dice_value = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon3.price = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon3.weigh = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon3.type = "";
    }
}


void NPCbattlestats::on_ddWeapons4_activated(int index)
{
    DND_GM_Helper_N::NPC_N::npc.weapon4.index = index;
    if (index > 0) {
        QString selected = ui->ddWeapons4->currentText();
        QString WeaponName = selected.split(" : ").first();
        WeaponName = WeaponName.toLower();
        WeaponName = WeaponName.replace(" " , "_");
        WeaponName = WeaponName.remove(",");

        std::string WeaponKey = WeaponName.toStdString();
        DND_GM_Helper_N::NPC_N::npc.weapon4.name = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Name"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.weapon4.attack.num_of_dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Num_of_Dice"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon4.attack.dice_value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Dice_Value"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon4.price = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Prix"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon4.weigh = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Poids"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon4.type = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Type"].as<std::string>();
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.weapon4.name = "";
        DND_GM_Helper_N::NPC_N::npc.weapon4.attack.num_of_dice = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon4.attack.dice_value = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon4.price = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon4.weigh = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon4.type = "";
    }
}


void NPCbattlestats::on_ddWeapons5_activated(int index)
{
    DND_GM_Helper_N::NPC_N::npc.weapon5.index = index;
    if (index > 0) {
        QString selected = ui->ddWeapons5->currentText();
        QString WeaponName = selected.split(" : ").first();
        WeaponName = WeaponName.toLower();
        WeaponName = WeaponName.replace(" " , "_");
        WeaponName = WeaponName.remove(",");

        std::string WeaponKey = WeaponName.toStdString();
        DND_GM_Helper_N::NPC_N::npc.weapon5.name = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Name"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.weapon5.attack.num_of_dice = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Num_of_Dice"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon5.attack.dice_value = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Dice_Value"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon5.price = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Prix"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon5.weigh = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Poids"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.weapon5.type = WeaponConfig["Weapon_conf"]["Weapons"][WeaponKey]["Type"].as<std::string>();
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.weapon5.name = "";
        DND_GM_Helper_N::NPC_N::npc.weapon5.attack.num_of_dice = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon5.attack.dice_value = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon5.price = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon5.weigh = 0;
        DND_GM_Helper_N::NPC_N::npc.weapon5.type = "";
    }
}

void NPCbattlestats::on_butNewitemslote_clicked() {
    DND_GM_Helper_N::NPC_N::npc.item_vector.push_back(DND_GM_Helper_N::NPC_N::npc.NewItem(DND_GM_Helper_N::NPC_N::npc.temp_item_name , DND_GM_Helper_N::NPC_N::npc.temp_item_description , DND_GM_Helper_N::NPC_N::npc.temp_item_prix , DND_GM_Helper_N::NPC_N::npc.temp_item_poids));
    DND_GM_Helper_N::NPC_N::npc.temp_item_name = "";
    DND_GM_Helper_N::NPC_N::npc.temp_item_description = "";
    DND_GM_Helper_N::NPC_N::npc.temp_item_prix = 0;
    DND_GM_Helper_N::NPC_N::npc.temp_item_poids = 0;
    ui->ItemDetale->setText("Item added");

}

void NPCbattlestats::on_ddItems_activated(int index) {
    if (index == 0) {
        DND_GM_Helper_N::NPC_N::npc.temp_item_name        = "";
        DND_GM_Helper_N::NPC_N::npc.temp_item_description = "";
        DND_GM_Helper_N::NPC_N::npc.temp_item_prix        = 0;
        DND_GM_Helper_N::NPC_N::npc.temp_item_poids       = 0;
        ui->ItemDetale->setText("No Item Selected");
        return;
    }
    std::string itemKey = ui->ddItems->itemData(index).toString().toStdString();
    YAML::Node item = ItemConfig["Item_conf"]["Items"][itemKey];
    if (!item) {
        ui->ItemDetale->setText("Item not found.");
        return;
    }
    DND_GM_Helper_N::NPC_N::npc.temp_item_name        = item["Name"].as<std::string>();
    DND_GM_Helper_N::NPC_N::npc.temp_item_description = item["Description"].as<std::string>();
    DND_GM_Helper_N::NPC_N::npc.temp_item_prix        = item["Prix"].as<int>();
    DND_GM_Helper_N::NPC_N::npc.temp_item_poids       = item["Poids"].as<int>();
    std::string entry = "Name : "        + DND_GM_Helper_N::NPC_N::npc.temp_item_name
                        + "\nDescription : " + DND_GM_Helper_N::NPC_N::npc.temp_item_description
                        + "\nPrice : "      + std::to_string(DND_GM_Helper_N::NPC_N::npc.temp_item_prix)  + " pc"
                        + "\nWeight : "     + std::to_string(DND_GM_Helper_N::NPC_N::npc.temp_item_poids) + " g";
    ui->ItemDetale->setText(QString::fromStdString(entry));
}

void NPCbattlestats::on_butCreatNewItem_clicked() {

    QString itemName        = ui->txtNewItemNamein->text().trimmed();
    QString itemDescription = ui->txtNewItemDescriptionin->toPlainText().trimmed();
    QString itemPrice       = ui->txtNewItemPricein->text().trimmed();
    QString itemWeight      = ui->txtNewItemWeightin->text().trimmed();

    if (itemName.isEmpty()) {
        ui->txtCreateNewItemouput->setText("No item Name Was Entered");
        return;
    }
    if (itemPrice.isEmpty()) {
        ui->txtCreateNewItemouput->setText("No item Price Was Entered");
        return;
    }
    if (itemWeight.isEmpty()) {
        ui->txtCreateNewItemouput->setText("No item Weight Was Entered");
        return;
    }

    bool priceOk, weightOk;
    int price  = itemPrice.toInt(&priceOk);
    int weight = itemWeight.toInt(&weightOk);

    if (!priceOk) {
        ui->txtCreateNewItemouput->setText("Price must be a number");
        return;
    }
    if (!weightOk) {
        ui->txtCreateNewItemouput->setText("Weight must be a number");
        return;
    }
    QString itemKey = itemName.toLower().replace(" ", "_");
    YAML::Node config = YAML::LoadFile("conf/Item_conf.yaml");
    config["Item_conf"]["Item_List"].push_back(itemKey.toStdString());
    config["Item_conf"]["Items"][itemKey.toStdString()]["Name"]        = itemName.toStdString();
    config["Item_conf"]["Items"][itemKey.toStdString()]["Description"] = itemDescription.toStdString();
    config["Item_conf"]["Items"][itemKey.toStdString()]["Price"]       = price;
    config["Item_conf"]["Items"][itemKey.toStdString()]["Weight"]      = weight;
    std::ofstream fout("conf/Item_conf.yaml");
    fout << config;
    fout.close();
    ui->txtCreateNewItemouput->setText("Item '" + itemName + "' created successfully!");
    QString entry = itemName + " | " + itemPrice + " pc | " + itemWeight + " g";
    ui->ddItems->addItem(entry);
}

void NPCbattlestats::on_butinventorybyclass_clicked() {
    YAML::Node ClassInventory = npcConfig["npc_conf"][DND_GM_Helper_N::NPC_N::npc.classtype.name]["Inventory"];
    for (const auto& Node : ClassInventory) {
        YAML::Node item = ItemConfig["Item_conf"]["Items"][Node.as<std::string>()];
        if (!item) {
            ui->ItemDetale->setText("Item not found.");
            return;
        }
        DND_GM_Helper_N::NPC_N::npc.temp_item_name = item["Name"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.temp_item_description  = item["Description"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.temp_item_prix = item["Prix"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.temp_item_poids = item["Poids"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.item_vector.push_back(DND_GM_Helper_N::NPC_N::npc.NewItem(DND_GM_Helper_N::NPC_N::npc.temp_item_name , DND_GM_Helper_N::NPC_N::npc.temp_item_description , DND_GM_Helper_N::NPC_N::npc.temp_item_prix , DND_GM_Helper_N::NPC_N::npc.temp_item_poids));
        ui->ItemDetale->setText("Inventory Added");
    }
}

void NPCbattlestats::on_butrandinvintory_clicked() {
    DND_GM_Helper_N::NPC_N::npc.item_vector.clear();
    int Num_Items = Item_list.size();
    for (int i = 0 ; i < 20 ; i++) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, Num_Items);
        int WhatItem = dis(gen);
        std::string itemFileName = Item_list[i].as<std::string>();
        YAML::Node item = ItemConfig["Item_conf"]["Items"][itemFileName];
        if (!item) {
            ui->ItemDetale->setText("Item not found.");
            return;
        }
        DND_GM_Helper_N::NPC_N::npc.temp_item_name = item["Name"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.temp_item_description  = item["Description"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.temp_item_prix = item["Prix"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.temp_item_poids = item["Poids"].as<int>();
        DND_GM_Helper_N::NPC_N::npc.item_vector.push_back(DND_GM_Helper_N::NPC_N::npc.NewItem(DND_GM_Helper_N::NPC_N::npc.temp_item_name , DND_GM_Helper_N::NPC_N::npc.temp_item_description , DND_GM_Helper_N::NPC_N::npc.temp_item_prix , DND_GM_Helper_N::NPC_N::npc.temp_item_poids));        ui->ItemDetale->setText("Inventory Added");
    }

}
