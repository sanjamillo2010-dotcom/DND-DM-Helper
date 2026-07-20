#include "../include/UI/encounter_creator.h"
#include "../include/Encounter/encounter.h"
#include "../include/Encounter/natural_attack.h"
#include "../include/UI/mainmenu.h"
#include "ui_encounter_creator.h"
#include "../include/Export/pdfexporter.h"
#include "../include/UI/custom_encounter_creator.h"

#include <QFileDialog>
#include <QImage>
#include <yaml-cpp/yaml.h>

YAML::Node encounter_conf = YAML::LoadFile("conf/encounter_conf.yaml");
DND_GM_Helper_N::Encounter_N::Encounter encounter;

encounter_creator::encounter_creator(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::encounter_creator)
{
    ui->setupUi(this);
    YAML::Node encounter_list = encounter_conf["encounter_conf"]["encounter_list"].as<YAML::Node>();
    for (const auto& encounter_loop : encounter_list) {
        std::string encounter_file_name = encounter_loop.as<std::string>();
        std::string encunter_name = encounter_conf["encounter_conf"][encounter_file_name]["name"].as<std::string>();
        int encouter_power = encounter.calculate_power(encounter_conf["encounter_conf"][encounter_file_name]["hp"].as<int>(),
                                                       encounter_conf["encounter_conf"][encounter_file_name]["ac"].as<int>(),
                                                       encounter_conf["encounter_conf"][encounter_file_name]["str"].as<int>(),
                                                       encounter_conf["encounter_conf"][encounter_file_name]["dex"].as<int>(),
                                                       encounter_conf["encounter_conf"][encounter_file_name]["con"].as<int>(),
                                                       encounter_conf["encounter_conf"][encounter_file_name]["intl"].as<int>(),
                                                       encounter_conf["encounter_conf"][encounter_file_name]["wis"].as<int>(),
                                                       encounter_conf["encounter_conf"][encounter_file_name]["car"].as<int>());
        std::string Entry = encunter_name + " | Power : " + std::to_string(encouter_power);
        ui->listWidget->addItem(QString::fromStdString(Entry));
    }
}

encounter_creator::~encounter_creator()
{
    delete ui;
}

void encounter_creator::on_butMainMenuin_clicked() {
    MainMenu *Widget = new MainMenu();
    Widget->show();
    this->close();
}

void encounter_creator::on_listWidget_itemClicked(QListWidgetItem *item) {
    if (item) {
        QString selected = item->text();
        QString encounter_name = selected.split(" |").first();
        encounter_name = encounter_name.toLower();
        encounter_name = encounter_name.replace(" " , "_");
        encounter_name = encounter_name.replace("(", "");
        encounter_name = encounter_name.replace(")", "");
        encounter_name = encounter_name.replace("'", "");
        encounter_name = encounter_name.replace("-", "_");
        encounter_name = encounter_name.replace("__", "_");
        std::string encounter_file_name = encounter_name.toStdString();
        encounter.ac = encounter_conf["encounter_conf"][encounter_file_name]["ac"].as<int>();
        encounter.set_name(encounter_conf["encounter_conf"][encounter_file_name]["name"].as<std::string>());
        encounter.set_encounter_race(encounter_conf["encounter_conf"][encounter_file_name]["race"].as<std::string>(),
                                     encounter_conf["encounter_conf"][encounter_file_name]["max_size"].as<int>(),
                                     encounter_conf["encounter_conf"][encounter_file_name]["max_age"].as<int>());
        encounter.set_hp(encounter_conf["encounter_conf"][encounter_file_name]["hp"].as<int>());
        encounter.get_rand_size();
        encounter.get_rand_age();
        encounter.get_size_category(encounter.size);
        encounter.set_carak(encounter_conf["encounter_conf"][encounter_file_name]["str"].as<int>(),
                            encounter_conf["encounter_conf"][encounter_file_name]["dex"].as<int>(),
                            encounter_conf["encounter_conf"][encounter_file_name]["con"].as<int>(),
                            encounter_conf["encounter_conf"][encounter_file_name]["intl"].as<int>(),
                            encounter_conf["encounter_conf"][encounter_file_name]["wis"].as<int>(),
                            encounter_conf["encounter_conf"][encounter_file_name]["car"].as<int>());
        encounter.calculate_bonus("ALL");
        encounter.power = encounter.calculate_power(encounter_conf["encounter_conf"][encounter_file_name]["hp"].as<int>(),
                                                    encounter_conf["encounter_conf"][encounter_file_name]["ac"].as<int>(),
                                                    encounter_conf["encounter_conf"][encounter_file_name]["str"].as<int>(),
                                                    encounter_conf["encounter_conf"][encounter_file_name]["dex"].as<int>(),
                                                    encounter_conf["encounter_conf"][encounter_file_name]["con"].as<int>(),
                                                    encounter_conf["encounter_conf"][encounter_file_name]["intl"].as<int>(),
                                                    encounter_conf["encounter_conf"][encounter_file_name]["wis"].as<int>(),
                                                    encounter_conf["encounter_conf"][encounter_file_name]["car"].as<int>());
        encounter.attacks.clear();

        int encounter_num_of_attaks = encounter_conf["encounter_conf"][encounter_file_name]["attaks"]["num_of_attaks"].as<int>();
        for (int i = 0; i < encounter_num_of_attaks; i++) {
            DND_GM_Helper_N::Inventory_N::Damage_Dice encouner_damage_dice;
            encouner_damage_dice.dice_value = encounter_conf["encounter_conf"][encounter_file_name]["attaks"][i+1]["dice_value"].as<int>();
            encouner_damage_dice.num_of_dice = encounter_conf["encounter_conf"][encounter_file_name]["attaks"][i+1]["num_of_dice"].as<int>();
            DND_GM_Helper_N::Encounter_N::Natural_Attack encounter_attack(
                encounter_conf["encounter_conf"][encounter_file_name]["attaks"][i+1]["name"].as<std::string>(),
                encouner_damage_dice,
                encounter_conf["encounter_conf"][encounter_file_name]["attaks"][i+1]["description"].as<std::string>()
                );
            encounter.add_attack(encounter_attack);
        }
        QImage Encounter_img;
        std::string img_location = "conf/encouter_img/" + encounter.race.name + "_img.png";
        Encounter_img.load(QString::fromStdString(img_location));

        std::string full_output = R"(
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    background-color: #f2e8d5;
    color: #1a0a00;
    font-family: "Palatino Linotype", "Book Antiqua", Palatino, Georgia, serif;
    font-size: 11pt;
    padding: 1rem;
  }
  .card {
    background-color: #fdf6e3;
    border: 2px solid #8b5a2b;
    border-radius: 2px;
    max-width: 540px;
    overflow: hidden;
  }
  .card-header {
    background-color: #f2e8d5;
    padding: 1rem 1.25rem;
    display: flex;
    gap: 1rem;
    align-items: center;
    border-bottom: 2px solid #8b5a2b;
  }
  .card-header img {
    width: 88px;
    height: 88px;
    object-fit: cover;
    border: 2px solid #8b5a2b;
    border-radius: 2px;
    background: #e8d5b0;
    flex-shrink: 0;
  }
  .header-info { display: flex; flex-direction: column; gap: 4px; }
  .monster-name {
    font-size: 20pt;
    font-weight: bold;
    color: #1a0a00;
    border-bottom: 1px solid #8b5a2b;
    padding-bottom: 4px;
    margin-bottom: 2px;
  }
  .monster-race { font-size: 10pt; color: #5a3a1a; font-style: italic; }
  .badge-power {
    display: inline-block;
    font-size: 9pt;
    font-weight: bold;
    padding: 2px 10px;
    border: 1px solid #8b5a2b;
    border-radius: 2px;
    background-color: #c8a46e;
    color: #1a0a00;
    width: fit-content;
    margin-top: 2px;
  }
  .meta-table {
    width: 100%;
    border-collapse: collapse;
    border-bottom: 1px solid #8b5a2b;
  }
  .meta-table td {
    background-color: #e8d5b0;
    border-right: 1px solid #8b5a2b;
    padding: 8px 10px;
    text-align: center;
    width: 25%;
  }
  .meta-table td:last-child { border-right: none; }
  .meta-label {
    font-size: 8pt;
    color: #3b0a00;
    font-weight: bold;
    text-transform: uppercase;
    letter-spacing: 0.06em;
    margin-bottom: 2px;
  }
  .meta-value { font-size: 14pt; font-weight: bold; color: #1a0a00; }
  .meta-sub { font-size: 9pt; color: #5a3a1a; font-weight: normal; }
  .section {
    padding: 0.9rem 1.25rem;
    border-bottom: 1px solid #8b5a2b;
  }
  .section:last-child { border-bottom: none; }
  .section-title {
    font-size: 9pt;
    font-weight: bold;
    color: #3b0a00;
    text-transform: uppercase;
    letter-spacing: 0.08em;
    margin-bottom: 8px;
    border-bottom: 1px solid #c8a46e;
    padding-bottom: 3px;
  }
  .stats-table { width: 100%; border-collapse: collapse; }
  .stats-table td {
    background-color: #e8d5b0;
    border: 1px solid #8b5a2b;
    padding: 6px 4px;
    text-align: center;
    width: 16.6%;
  }
  .stat-label { font-size: 9pt; color: #3b0a00; font-weight: bold; display: block; margin-bottom: 2px; }
  .stat-value { font-size: 13pt; font-weight: bold; color: #1a0a00; display: block; }
  .stat-mod   { font-size: 9pt; color: #5a3a1a; display: block; }
  .attack-table { width: 100%; border-collapse: collapse; }
  .attack-table tr { border-bottom: 1px solid #c8a46e; }
  .attack-table tr:last-child { border-bottom: none; }
  .attack-table td { padding: 7px 4px; vertical-align: middle; }
  .attack-bullet-td { width: 14px; }
  .attack-bullet {
    width: 6px;
    height: 6px;
    border-radius: 50%;
    background-color: #8b5a2b;
    display: inline-block;
  }
  .atk-name { font-size: 10pt; font-weight: bold; color: #3b0a00; display: block; margin-bottom: 1px; }
  .atk-desc { font-size: 9pt; color: #5a3a1a; font-style: italic; display: block; }
  .atk-dmg-td { width: 60px; text-align: right; }
  .atk-dmg {
    font-size: 10pt;
    font-weight: bold;
    color: #1a0a00;
    background-color: #c8a46e;
    border: 1px solid #8b5a2b;
    padding: 2px 8px;
    border-radius: 2px;
    white-space: nowrap;
    display: inline-block;
  }
  .ornament {
    text-align: center;
    color: #8b5a2b;
    font-size: 14pt;
    padding: 6px 0 2px;
    letter-spacing: 6px;
  }
</style>

<div class="card">

  <div class="card-header">
    <img src=")";
        full_output += img_location;
        full_output += R"(" alt=")" + encounter.race.name + R"(">
    <div class="header-info">
      <p class="monster-name">)" + encounter.name + R"(</p>
      <p class="monster-race">)" + encounter.race.name + R"(</p>
      <span class="badge-power">Power )" + std::to_string(encounter.power) + R"(</span>
    </div>
  </div>

  <table class="meta-table">
    <tr>
      <td><p class="meta-label">HP</p><p class="meta-value">)" + std::to_string(encounter.hp) + R"(</p></td>
      <td><p class="meta-label">AC</p><p class="meta-value">)" + std::to_string(encounter.ac) + R"(</p></td>
      <td><p class="meta-label">Size</p><p class="meta-value">)" + encounter.size_category + R"( <span class="meta-sub">()" + std::to_string(encounter.size) + R"()</span></p></td>
      <td><p class="meta-label">Age</p><p class="meta-value">)" + std::to_string(encounter.age) + R"(</p></td>
    </tr>
  </table>

  <div class="section">
    <p class="section-title">Characteristics</p>
    <table class="stats-table">
      <tr>
        <td><span class="stat-label">STR </span><span class="stat-value">)" + std::to_string(encounter.str) + " " + R"(</span><span class="stat-mod">)" + (encounter.str_bonus >= 0 ? "+" : "") + std::to_string(encounter.str_bonus) + R"(</span></td>
        <td><span class="stat-label">DEX </span><span class="stat-value">)" + std::to_string(encounter.dex) + " " + R"(</span><span class="stat-mod">)" + (encounter.dex_bonus >= 0 ? "+" : "") + std::to_string(encounter.dex_bonus) + R"(</span></td>
        <td><span class="stat-label">CON </span><span class="stat-value">)" + std::to_string(encounter.con) + " " + R"(</span><span class="stat-mod">)" + (encounter.con_bonus >= 0 ? "+" : "") + std::to_string(encounter.con_bonus) + R"(</span></td>
        <td><span class="stat-label">INT </span><span class="stat-value">)" + std::to_string(encounter.intl) + " " + R"(</span><span class="stat-mod">)" + (encounter.intl_bonus >= 0 ? "+" : "") + std::to_string(encounter.intl_bonus) + R"(</span></td>
        <td><span class="stat-label">WIS </span><span class="stat-value">)" + std::to_string(encounter.wis) + " " + R"(</span><span class="stat-mod">)" + (encounter.wis_bonus >= 0 ? "+" : "") + std::to_string(encounter.wis_bonus) + R"(</span></td>
        <td><span class="stat-label">CAR </span><span class="stat-value">)" + std::to_string(encounter.car) + " " + R"(</span><span class="stat-mod">)" + (encounter.car_bonus >= 0 ? "+" : "") + std::to_string(encounter.car_bonus) + R"(</span></td>
      </tr>
    </table>
  </div>

  <div class="section">
    <p class="section-title">Attacks</p>
    <table class="attack-table">
)";

        for (int i = 0; i < encounter_num_of_attaks; i++) {
            std::string dmg = std::to_string(encounter.attacks[i].damage.num_of_dice)
                              + "d" + std::to_string(encounter.attacks[i].damage.dice_value);
            full_output += R"(      <tr>
        <td class="attack-bullet-td"><span class="attack-bullet"></span></td>
        <td>
          <span class="atk-name">)" + encounter.attacks[i].name + R"(</span>
          <span class="atk-desc">)" + encounter.attacks[i].description + R"(</span>
        </td>
        <td class="atk-dmg-td"><span class="atk-dmg">)" + dmg + R"(</span></td>
      </tr>
)";
        }

        full_output += R"(    </table>
  </div>

  <div class="ornament">&#10022; &#10022; &#10022;</div>

</div>)";
        ui->txtEncounterout->setHtml(QString::fromStdString(full_output));
    }
}

void encounter_creator::on_butPrintToPfdin_clicked() {
    QString defaultName = QString::fromStdString(encounter.race.name) + "_Encounter.pdf";

    QString filePath = QFileDialog::getSaveFileName(
        nullptr,
        "Save Encounter as PDF",
        QDir::homePath() + "/" + defaultName,
        "PDF Files (*.pdf)"
        );

    if (filePath.isEmpty()) return;

    DND_GM_Helper_N::Export_N::PdfExporter::exportEncounterToPdf(
        encounter , filePath);
}

void encounter_creator::on_lineEdit_textChanged(const QString &text) {
    for (int i = 0; i < ui->listWidget->count(); i++) {
        QListWidgetItem* item = ui->listWidget->item(i);
        bool match = item->text().contains(text, Qt::CaseInsensitive);
        item->setHidden(!match);
    }
}

void encounter_creator::on_butCreateCustomEncounterIn_clicked()
{
    custom_encounter_creator *Widget = new custom_encounter_creator();
    Widget->show();
    this->close();
}

