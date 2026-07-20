#include "../include/UI/widget.h"
#include "../include/NPC/NPC.h"
#include "../include/NPC/Race.h"
#include "../include/NPC/classtype.h"
#include "ui_npc_creator.h"
#include "../include/UI/npcbattlestats.h"
#include "../include/Export/pdfexporter.h"
#include "../include/UI/mainmenu.h"

#include <QFileDialog>
#include <QDir>
#include <iostream>
#include <random>
#include <yaml-cpp/yaml.h>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DND_GM_Helper)
{
    ui->setupUi(this);
    config = YAML::LoadFile("conf/npc_conf.yaml");
    // Populate ddDivinity combobox
    YAML::Node divinities = config["npc_conf"]["Divinite"];
    YAML::Node details = config["npc_conf"]["DivinityDetails"];
    YAML::Node Race_list = config["npc_conf"]["race"];
    YAML::Node ClassType_list = config["npc_conf"]["Classtype"];

    for (const auto& deity : divinities) {
        std::string name = deity.as<std::string>();
        std::string a1 = details[name]["Alignment1"].as<std::string>();
        std::string a2 = details[name]["Alignment2"].as<std::string>();
        std::string entry = name + " : " + a1 + " " + a2;
        ui->ddDivinity->addItem(QString::fromStdString(entry));
    }
    for (const auto& Race : Race_list) {
        std::string RaceFileName = Race.as<std::string>();
        ui->ddRace->addItem(QString::fromStdString(RaceFileName));
    }
    for (const auto& ClassType : ClassType_list) {
        std::string ClassTypeFileName = ClassType.as<std::string>();
        ui->ddClassType->addItem(QString::fromStdString(ClassTypeFileName));
    }
    ui->Racetxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.race.name));
    ui->Classtxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.classtype.name));
    ui->Nametxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.name));
    ui->LastNametxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.last_name));
    ui->Sexetxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.sexe));
    ui->Sizetxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.size));
    ui->agetxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.age));
    ui->leveltxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.level));
    ui->xptxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.xp));
    ui->HPtxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.hp));
    ui->ddAlimetin->setCurrentIndex(DND_GM_Helper_N::NPC_N::npc.alignment.index);
    ui->ddDivinity->setCurrentIndex(DND_GM_Helper_N::NPC_N::npc.divinity.alignment.index);
}

Widget::~Widget()
{
    delete ui;
}

//Race !!! To unit Test !!! (0/3)

void Widget::on_Racetxtin_textChanged(const QString &arg1)
{
    YAML::Node config = YAML::LoadFile("conf/npc_conf.yaml");
    if (arg1.toStdString() == "") {
        DND_GM_Helper_N::NPC_N::npc.race.name = "";
        std::fill(DND_GM_Helper_N::NPC_N::npc.race.usual_names.begin(), DND_GM_Helper_N::NPC_N::npc.race.usual_names.end() , "");
        DND_GM_Helper_N::NPC_N::npc.race.max_age = 0;
        DND_GM_Helper_N::NPC_N::npc.race.max_size = 0;
    }
    else {
        YAML::Node YAMLRaceList = config["npc_conf"]["race"];
        std::vector<std::string> RaceList;
        for (const auto& node : YAMLRaceList) {
            RaceList.push_back(node.as<std::string>());
        }
        if (std::find(RaceList.begin(), RaceList.end(), arg1.toStdString()) != RaceList.end()) {
            DND_GM_Helper_N::NPC_N::npc.race.name = arg1.toStdString();
            DND_GM_Helper_N::NPC_N::npc.race.Set_Race_Stats(config);
            YAML::Node NPC_Name_list = config["npc_conf"][DND_GM_Helper_N::NPC_N::npc.race.name]["usualNames"];
            for (const auto& node : NPC_Name_list) {
                std::string NPC_Name = node.as<std::string>();
                ui->ddName->addItem(QString::fromStdString(NPC_Name));
            }
            ui->ddRace->setCurrentText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.race.name));
        }
        else {
            DND_GM_Helper_N::NPC_N::npc.race.name = arg1.toStdString();
            ui->ddRace->setCurrentText("None");
        }
    }
}

void Widget::on_ddRace_activated(int index)
{
    QString selected = ui->ddRace->currentText();
    std::string RaceKey = selected.toStdString();
    YAML::Node raceNode = config["npc_conf"][RaceKey];
    if (index > 0) {
        DND_GM_Helper_N::NPC_N::npc.race.name = RaceKey;
        DND_GM_Helper_N::NPC_N::npc.race.Set_Race_Stats(config);
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.race.name = "";
        DND_GM_Helper_N::NPC_N::npc.race.usual_names.clear();
        DND_GM_Helper_N::NPC_N::npc.race.max_age = 0;
        DND_GM_Helper_N::NPC_N::npc.race.max_size = 0;
    }
    YAML::Node NPC_Name_list = config["npc_conf"][DND_GM_Helper_N::NPC_N::npc.race.name]["usualNames"];
    for (const auto& node : NPC_Name_list) {
        std::string NPC_Name = node.as<std::string>();
        ui->ddName->addItem(QString::fromStdString(NPC_Name));
    }
    ui->Racetxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.race.name));
}

void Widget::on_butRandRacein_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.race = DND_GM_Helper_N::NPC_N::npc.Get_Random_Race();
    DND_GM_Helper_N::NPC_N::npc.race.Set_Race_Stats(config);
    YAML::Node NPC_Name_list = config["npc_conf"][DND_GM_Helper_N::NPC_N::npc.race.name]["usualNames"];
    for (const auto& node : NPC_Name_list) {
        std::string NPC_Name = node.as<std::string>();
        ui->ddName->addItem(QString::fromStdString(NPC_Name));
    }
    ui->Racetxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.race.name));
}

//ClassType !!! To unit Test !!! (0/3)

void Widget::on_Classtxtin_textChanged(const QString &arg1)
{
    YAML::Node config = YAML::LoadFile("conf/npc_conf.yaml");
    YAML::Node YAMLClassTypeList = config["npc_conf"]["Classtype"];
    std::vector<std::string> ClassTypeList;
    for (const auto& node : YAMLClassTypeList) {
        ClassTypeList.push_back(node.as<std::string>());
    }
    if (std::find(ClassTypeList.begin(), ClassTypeList.end(), arg1.toStdString()) != ClassTypeList.end()) {
        DND_GM_Helper_N::NPC_N::npc.classtype.name = arg1.toStdString();
        DND_GM_Helper_N::NPC_N::npc.classtype.Set_ClassType_Stats(config);
        YAML::Node LastName_list = config["npc_conf"][DND_GM_Helper_N::NPC_N::npc.classtype.name]["usualLastNames"];
        for (const auto& Node : LastName_list) {
            std::string NPC_LastName = Node.as<std::string>();
            ui->ddLastName->addItem(QString::fromStdString(NPC_LastName));
        }
        ui->ddClassType->setCurrentText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.classtype.name));
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.classtype.name = arg1.toStdString();
        ui->ddClassType->setCurrentText("None");
    }
}

void Widget::on_butRandClassin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.classtype = DND_GM_Helper_N::NPC_N::npc.Get_Random_Class();
    ui->Classtxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.classtype.name));
    YAML::Node LastName_list = config["npc_conf"][DND_GM_Helper_N::NPC_N::npc.classtype.name]["usualLastNames"];
    for (const auto& Node : LastName_list) {
        std::string NPC_LastName = Node.as<std::string>();
        ui->ddLastName->addItem(QString::fromStdString(NPC_LastName));
    }
}

void Widget::on_ddClassType_activated(int index)
{
    QString selected = ui->ddClassType->currentText();
    std::string ClassTypeKey = selected.toStdString();
    if (index > 0) {
        DND_GM_Helper_N::NPC_N::npc.classtype.name = ClassTypeKey;
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.classtype.name = "";
        DND_GM_Helper_N::NPC_N::npc.classtype.usual_last_names.clear();
        DND_GM_Helper_N::NPC_N::npc.classtype.hp_dice = 0;
        DND_GM_Helper_N::NPC_N::npc.classtype.has_light_armor = false;
        DND_GM_Helper_N::NPC_N::npc.classtype.has_mid_armor = false;
        DND_GM_Helper_N::NPC_N::npc.classtype.has_heavy_armor = false;
        DND_GM_Helper_N::NPC_N::npc.classtype.has_shild = false;
        DND_GM_Helper_N::NPC_N::npc.classtype.has_targe = false;
    }
    ui->Classtxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.classtype.name));
}

//Name !!! To unit Test !!! (0/3)


void Widget::on_Nametxtin_textChanged(const QString &arg1)
{
    DND_GM_Helper_N::NPC_N::npc.name = arg1.toStdString();
    YAML::Node YAML_Name_List = config["npc_conf"][DND_GM_Helper_N::NPC_N::npc.race.name]["usualNames"];
    std::vector<std::string> Name_List;
    for (const auto& Node : YAML_Name_List) {
        Name_List.push_back(Node.as<std::string>());
    }
    if (std::find(Name_List.begin(), Name_List.end(), arg1.toStdString()) != Name_List.end()){
        ui->ddName->setCurrentText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.name));
    }
    else {
        ui->ddName->setCurrentText("None");
    }
}

void Widget::on_butRaceNamein_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.name = DND_GM_Helper_N::NPC_N::npc.race.GetRandomName();
    ui->Nametxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.name));
}

void Widget::on_ddName_activated(int index)
{
    QString selected = ui->ddName->currentText();
    std::string NameKey = selected.toStdString();
    if (index > 0) {
        DND_GM_Helper_N::NPC_N::npc.name = NameKey;
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.name = "";
    }
    ui->Nametxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.name));
}

//LastName

void Widget::on_LastNametxtin_textChanged(const QString &arg1)
{
    DND_GM_Helper_N::NPC_N::npc.last_name = arg1.toStdString();
    YAML::Node YAML_LastName_List = config["npc_conf"][DND_GM_Helper_N::NPC_N::npc.classtype.name]["usualLastNames"];
    std::vector<std::string> LastName_List;
    for (const auto& Node : YAML_LastName_List) {
        LastName_List.push_back(Node.as<std::string>());
    }
    if (std::find(LastName_List.begin(), LastName_List.end(), arg1.toStdString()) != LastName_List.end()){
        ui->ddLastName->setCurrentText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.last_name));
    }
    else {
        ui->ddLastName->setCurrentText("None");
    }
}

void Widget::on_ddLastName_activated(int index)
{
    QString selected = ui->ddLastName->currentText();
    std::string LastNameKey = selected.toStdString();
    if (index > 0) {
        DND_GM_Helper_N::NPC_N::npc.last_name = LastNameKey;
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.last_name = "";
    }
    ui->LastNametxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.last_name));
}

void Widget::on_butPrintNPCinfo_clicked() {
    std::string ItemEntry;
    for (int i = 0; i < DND_GM_Helper_N::NPC_N::npc.item_vector.size(); i++) {
        ItemEntry += "Item " + std::to_string(i+1) + " : " + DND_GM_Helper_N::NPC_N::npc.item_vector[i]->name + " | Price : " + std::to_string(DND_GM_Helper_N::NPC_N::npc.item_vector[i]->price) + + " | Weight : " + std::to_string(DND_GM_Helper_N::NPC_N::npc.item_vector[i]->weigh) + "\n";
    }
    std::string ArmorEntry;
    if (DND_GM_Helper_N::NPC_N::npc.armor.name != "") {
        ArmorEntry += "Armor : " + DND_GM_Helper_N::NPC_N::npc.armor.name + "(" + std::to_string(DND_GM_Helper_N::NPC_N::npc.armor.prot) + ")\n";
    }
    if (DND_GM_Helper_N::NPC_N::npc.shield.name != "") {
        ArmorEntry += "Armor : " + DND_GM_Helper_N::NPC_N::npc.shield.name + "(" + std::to_string(DND_GM_Helper_N::NPC_N::npc.shield.prot) + ")\n";
    }
    std::string WeaponEntry;
    if (DND_GM_Helper_N::NPC_N::npc.weapon1.name != "") {
        WeaponEntry += "Weapon 1 : " + DND_GM_Helper_N::NPC_N::npc.weapon1.name + " (" + std::to_string(DND_GM_Helper_N::NPC_N::npc.weapon1.attack.num_of_dice) + "d" + std::to_string(DND_GM_Helper_N::NPC_N::npc.weapon1.attack.dice_value) + ")\n";
    }
    if (DND_GM_Helper_N::NPC_N::npc.weapon2.name != "") {
        WeaponEntry += "Weapon 2 : " + DND_GM_Helper_N::NPC_N::npc.weapon2.name + " (" + std::to_string(DND_GM_Helper_N::NPC_N::npc.weapon2.attack.num_of_dice) + "d" + std::to_string(DND_GM_Helper_N::NPC_N::npc.weapon2.attack.dice_value) + ")\n";
    }
    if (DND_GM_Helper_N::NPC_N::npc.weapon3.name != "") {
        WeaponEntry += "Weapon 3 : " + DND_GM_Helper_N::NPC_N::npc.weapon3.name + " (" + std::to_string(DND_GM_Helper_N::NPC_N::npc.weapon3.attack.num_of_dice) + "d" + std::to_string(DND_GM_Helper_N::NPC_N::npc.weapon3.attack.dice_value) + ")\n";
    }
    if (DND_GM_Helper_N::NPC_N::npc.weapon4.name != "") {
        WeaponEntry += "Weapon 4 : " + DND_GM_Helper_N::NPC_N::npc.weapon4.name + " (" + std::to_string(DND_GM_Helper_N::NPC_N::npc.weapon4.attack.num_of_dice) + "d" + std::to_string(DND_GM_Helper_N::NPC_N::npc.weapon4.attack.dice_value) + ")\n";
    }
    if (DND_GM_Helper_N::NPC_N::npc.weapon5.name != "") {
        WeaponEntry += "Weapon 5 : " + DND_GM_Helper_N::NPC_N::npc.weapon5.name + " (" + std::to_string(DND_GM_Helper_N::NPC_N::npc.weapon5.attack.num_of_dice) + "d" + std::to_string(DND_GM_Helper_N::NPC_N::npc.weapon5.attack.dice_value) + ")\n";
    }
    std::string IdentetyEntry;
    if (DND_GM_Helper_N::NPC_N::npc.name != "" && DND_GM_Helper_N::NPC_N::npc.last_name != "" && DND_GM_Helper_N::NPC_N::npc.classtype.name != "" && DND_GM_Helper_N::NPC_N::npc.race.name != "") {
        IdentetyEntry = "\n\n" + DND_GM_Helper_N::NPC_N::npc.name + " " + DND_GM_Helper_N::NPC_N::npc.last_name + " the " + DND_GM_Helper_N::NPC_N::npc.classtype.name + " " + DND_GM_Helper_N::NPC_N::npc.race.name + "\n";
    }
    ui->outNPCinfo->setText("DND 3.5e NPC\nName : "
                            + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.name) + "\n"
                            + "Last Name : " + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.last_name) + "\n"
                            + "Race : " + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.race.name) + "\n"
                            + "Class : " + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.classtype.name) + "\n"
                            + "Sexe : " + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.sexe) + "\n"
                            + "Size (cm): "
                            + QString::number(DND_GM_Helper_N::NPC_N::npc.size)
                            + " , "
                            + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.size_category) + "\n"
                            + "Age : "
                            + QString::number(DND_GM_Helper_N::NPC_N::npc.age) + "\n"
                            + "Level : "
                            + QString::number(DND_GM_Helper_N::NPC_N::npc.level) + "\n"
                            + "XP : "
                            + QString::number(DND_GM_Helper_N::NPC_N::npc.xp) + "\n"
                            + "Alignment : "
                            + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment) + " " + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment) + "\n"
                            + "Divinity : "
                            + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.divinity.name)
                            + " (" + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part1_of_alignment)
                            + " " + QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part2_of_alignment) + ")"
                            + "\n----------------------------------------------------\nBattle Stats"
                            + "\nStr : " + QString::number(DND_GM_Helper_N::NPC_N::npc.str) + " (" + QString::number(DND_GM_Helper_N::NPC_N::npc.str_bonus) + ")"
                            + "\nDex : " + QString::number(DND_GM_Helper_N::NPC_N::npc.dex) + " (" + QString::number(DND_GM_Helper_N::NPC_N::npc.dex_bonus) + ")"
                            + "\nCon : " + QString::number(DND_GM_Helper_N::NPC_N::npc.con) + " (" + QString::number(DND_GM_Helper_N::NPC_N::npc.con_bonus) + ")"
                            + "\nInt : " + QString::number(DND_GM_Helper_N::NPC_N::npc.intl) + " (" + QString::number(DND_GM_Helper_N::NPC_N::npc.intl_bonus) + ")"
                            + "\nWis : " + QString::number(DND_GM_Helper_N::NPC_N::npc.wis) + " (" + QString::number(DND_GM_Helper_N::NPC_N::npc.wis_bonus) + ")"
                            + "\nCha : " + QString::number(DND_GM_Helper_N::NPC_N::npc.car) + " (" + QString::number(DND_GM_Helper_N::NPC_N::npc.car_bonus) + ")"
                            + "\nAC : " + QString::number(DND_GM_Helper_N::NPC_N::npc.ac)
                            + "\n----------------------------------------------------\nInventory\n"
                            + QString::fromStdString(ArmorEntry)
                            + QString::fromStdString(WeaponEntry)
                            + QString::fromStdString(ItemEntry)
                            + QString::fromStdString(IdentetyEntry)
                            );
}

void Widget::on_ddDivinity_activated(int index)
{
    // Fix for 1.3.2 and make it in a function
    QString selected = ui->ddDivinity->currentText();
    QString divinityName = selected.split(" : ").first();

    YAML::Node details = config["npc_conf"]["DivinityDetails"];
    std::string key = divinityName.toStdString();

    if (details[key]) {
        DND_GM_Helper_N::NPC_N::npc.divinity.name = key;
        DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part1_of_alignment = details[key]["Alignment1"].as<std::string>();
        DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part2_of_alignment = details[key]["Alignment2"].as<std::string>();
    }
    else {
        DND_GM_Helper_N::NPC_N::npc.divinity.name = "None";
        DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part1_of_alignment = "None";
        DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part2_of_alignment = "";
    }
    DND_GM_Helper_N::NPC_N::npc.divinity.alignment.index = index;
}

void Widget::on_butRandLastNamein_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.last_name = DND_GM_Helper_N::NPC_N::npc.classtype.GetRandomLastName();
    ui->LastNametxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.last_name));
}

void Widget::on_butMalein_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.sexe = "Male";
    ui->Sexetxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.sexe));
}

void Widget::on_butFemalein_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.sexe = "Female";
    ui->Sexetxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.sexe));
}

void Widget::on_butNonBinaryin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.sexe = "Non Binary";
    ui->Sexetxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.sexe));
}

void Widget::on_Sexetxtin_editingFinished()
{
    DND_GM_Helper_N::NPC_N::npc.sexe = ui->Sexetxtin->text().toStdString();
}

void Widget::on_Sizetxtin_editingFinished()
{
    DND_GM_Helper_N::NPC_N::npc.size = ui->Sizetxtin->text().toInt();
    DND_GM_Helper_N::NPC_N::npc.SizeCategoryfromSize();
}

void Widget::on_butRandsize_clicked()
{
    if (DND_GM_Helper_N::NPC_N::npc.race.max_size == 0) {
        ui->Sizetxtin->setText("No race selected");
    }
    else {
        std::random_device SIZErd;
        std::mt19937 SIZEgen(SIZErd());
        std::uniform_int_distribution<> SIZEdis(DND_GM_Helper_N::NPC_N::npc.race.max_size / 2,DND_GM_Helper_N::NPC_N::npc.race.max_size + 10);
        DND_GM_Helper_N::NPC_N::npc.size = SIZEdis(SIZEgen);
        ui->Sizetxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.size));
        DND_GM_Helper_N::NPC_N::npc.SizeCategoryfromSize();
    }

}

void Widget::on_agetxtin_editingFinished()
{
    DND_GM_Helper_N::NPC_N::npc.age = ui->agetxtin->text().toInt();
}

void Widget::on_butRandAgein_clicked()
{
    if (DND_GM_Helper_N::NPC_N::npc.race.max_age == 0) {
        ui->agetxtin->setText("No race selected");
    }
    else {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(DND_GM_Helper_N::NPC_N::npc.race.max_age / 6,  DND_GM_Helper_N::NPC_N::npc.race.max_age + 10);
        DND_GM_Helper_N::NPC_N::npc.age = dis(gen);
        ui->agetxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.age));
    }

}

void Widget::on_leveltxtin_editingFinished()
{
    DND_GM_Helper_N::NPC_N::npc.level = ui->leveltxtin->text().toInt();
    ui->leveltxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.level));
    DND_GM_Helper_N::NPC_N::npc.xp = DND_GM_Helper_N::NPC_N::npc.XPFromLVL(DND_GM_Helper_N::NPC_N::npc.level);
    ui->xptxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.xp));
}

void Widget::on_xptxtin_editingFinished()
{
    DND_GM_Helper_N::NPC_N::npc.xp = ui->xptxtin->text().toInt();
    ui->xptxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.xp));
    DND_GM_Helper_N::NPC_N::npc.level = DND_GM_Helper_N::NPC_N::npc.LVLFromXP(DND_GM_Helper_N::NPC_N::npc.xp);
    ui->leveltxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.level));
}

void Widget::on_butrandlevel_clicked()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1 , 20);
    DND_GM_Helper_N::NPC_N::npc.level = dis(gen);
    ui->leveltxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.level));
    DND_GM_Helper_N::NPC_N::npc.xp = DND_GM_Helper_N::NPC_N::npc.XPFromLVL(DND_GM_Helper_N::NPC_N::npc.level);
    ui->xptxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.xp));
}

void Widget::on_butRandXP_clicked()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0 , 190000);
    DND_GM_Helper_N::NPC_N::npc.xp = dis(gen);
    ui->xptxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.xp));
    DND_GM_Helper_N::NPC_N::npc.level = DND_GM_Helper_N::NPC_N::npc.LVLFromXP(DND_GM_Helper_N::NPC_N::npc.xp);
    ui->leveltxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.level));
}

void Widget::on_HPtxtin_editingFinished()
{
    DND_GM_Helper_N::NPC_N::npc.hp = ui->HPtxtin->text().toInt();
}

void Widget::on_butCalculatehp_clicked()
{
    if (DND_GM_Helper_N::NPC_N::npc.level <= 0) DND_GM_Helper_N::NPC_N::npc.level = 1;
    DND_GM_Helper_N::NPC_N::npc.hp = 0;
    for (int i = 1; i <= DND_GM_Helper_N::NPC_N::npc.level; ++i) {
        if (i == 1)
            DND_GM_Helper_N::NPC_N::npc.hp = DND_GM_Helper_N::NPC_N::npc.classtype.hp_dice + DND_GM_Helper_N::NPC_N::npc.con_bonus;
        else
            DND_GM_Helper_N::NPC_N::npc.hp += rand() % DND_GM_Helper_N::NPC_N::npc.classtype.hp_dice + 1 +  + DND_GM_Helper_N::NPC_N::npc.con_bonus;
    }

    ui->HPtxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.hp));
}

void Widget::on_ddAlimetin_activated(int index)
{
    if (index == 0)      {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Lawful";  DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Good";}
    else if (index == 1) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Neutral"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Good";}
    else if (index == 2) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Chaotic"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Good";}
    else if (index == 3) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Lawful";  DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Neutral";}
    else if (index == 4) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Neutral"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Neutral";}
    else if (index == 5) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Chaotic"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Neutral";}
    else if (index == 6) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Lawful";  DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Evil";}
    else if (index == 7) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Neutral"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Evil";}
    else if (index == 8) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Chaotic"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Evil";}
    else                 {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Unknown"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Unknown";}
    DND_GM_Helper_N::NPC_N::npc.alignment.index = index;
}

void Widget::on_butRandAlignmentin_clicked()
{
    int index;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0 , 8);
    index = dis(gen);
    if (index == 0)      {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Lawful";  DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Good";}
    else if (index == 1) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Neutral"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Good";}
    else if (index == 2) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Chaotic"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Good";}
    else if (index == 3) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Lawful";  DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Neutral";}
    else if (index == 4) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Neutral"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Neutral";}
    else if (index == 5) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Chaotic"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Neutral";}
    else if (index == 6) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Lawful";  DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Evil";}
    else if (index == 7) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Neutral"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Evil";}
    else if (index == 8) {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Chaotic"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Evil";}
    else                 {DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment = "Unknown"; DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment = "Unknown";}
    DND_GM_Helper_N::NPC_N::npc.alignment.index = index;
    ui->ddAlimetin->setCurrentIndex(index);
}

void Widget::on_butRandDivinity_clicked()
{
    YAML::Node divinities = config["npc_conf"]["Divinite"];
    YAML::Node details = config["npc_conf"]["DivinityDetails"];

    std::vector<std::string> deityList;
    for (const auto& deity : divinities)
        deityList.push_back(deity.as<std::string>());

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, deityList.size() - 1);
    int index = dis(gen);

    std::string name = deityList[index];
    DND_GM_Helper_N::NPC_N::npc.divinity.name = name;
    DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part1_of_alignment = details[name]["Alignment1"].as<std::string>();
    DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part2_of_alignment = details[name]["Alignment2"].as<std::string>();

    ui->ddDivinity->setCurrentIndex(index);
    DND_GM_Helper_N::NPC_N::npc.divinity.alignment.index = index;
}


void Widget::on_butDivinitybyaliment_clicked()
{
    YAML::Node divinities = config["npc_conf"]["Divinite"];
    YAML::Node details = config["npc_conf"]["DivinityDetails"];

    std::vector<std::string> matches;
    for (const auto& deity : divinities) {
        std::string name = deity.as<std::string>();
        std::string a1 = details[name]["Alignment1"].as<std::string>();
        std::string a2 = details[name]["Alignment2"].as<std::string>();

        if (a1 == DND_GM_Helper_N::NPC_N::npc.alignment.part1_of_alignment && a2 == DND_GM_Helper_N::NPC_N::npc.alignment.part2_of_alignment)
            matches.push_back(name);
    }

    if (matches.empty()) return;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, matches.size() - 1);
    std::string name = matches[dis(gen)];

    DND_GM_Helper_N::NPC_N::npc.divinity.name = name;
    DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part1_of_alignment = details[name]["Alignment1"].as<std::string>();
    DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part2_of_alignment = details[name]["Alignment2"].as<std::string>();

    QString entry = QString::fromStdString(
        name + " : " + DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part1_of_alignment + " " + DND_GM_Helper_N::NPC_N::npc.divinity.alignment.part2_of_alignment
        );
    int idx = ui->ddDivinity->findText(entry);
    if (idx >= 0) ui->ddDivinity->setCurrentIndex(idx);
    DND_GM_Helper_N::NPC_N::npc.divinity.alignment.index = idx;
}

void Widget::on_butMakeNPCFItablain_clicked()
{
    NPCbattlestats *widget = new NPCbattlestats();
    widget->show();
    this->close();
}

void Widget::on_butResetallstatsin_clicked()
{
    DND_GM_Helper_N::NPC_N::npc.Reset_All_Stats();
    on_butPrintNPCinfo_clicked();
    ui->Racetxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.race.name));
    ui->Classtxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.classtype.name));
    ui->Nametxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.name));
    ui->LastNametxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.last_name));
    ui->Sexetxtin->setText(QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.sexe));
    ui->Sizetxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.size));
    ui->agetxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.age));
    ui->leveltxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.level));
    ui->xptxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.xp));
    ui->HPtxtin->setText(QString::number(DND_GM_Helper_N::NPC_N::npc.hp));
    ui->ddAlimetin->setCurrentIndex(0);
    ui->ddDivinity->setCurrentIndex(0);
}

void Widget::on_butMainMenuin_clicked()
{
    MainMenu *widget = new MainMenu();
    widget->show();
    this->close();
}

void Widget::on_butPrintNPCinfoPDF_clicked() {
    QString defaultName = QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.name) + "_" +
                          QString::fromStdString(DND_GM_Helper_N::NPC_N::npc.last_name) + ".pdf";

    QString filePath = QFileDialog::getSaveFileName(
        nullptr,
        "Save NPC Sheet as PDF",
        QDir::homePath() + "/" + defaultName,
        "PDF Files (*.pdf)"
        );

    if (filePath.isEmpty()) return; // user cancelled

    DND_GM_Helper_N::Export_N::PdfExporter::exportNpcToPdf(
        DND_GM_Helper_N::NPC_N::npc, filePath);
}
