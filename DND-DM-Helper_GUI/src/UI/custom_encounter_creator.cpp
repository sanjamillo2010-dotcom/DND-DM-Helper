#include "../include/UI/custom_encounter_creator.h"
#include "../include/Encounter/encounter.h"
#include "ui_custom_encounter_creator.h"
#include "../include/Export/pdfexporter.h"
#include "../include/Encounter/natural_attack.h"
#include "../include/UI/mainmenu.h"

#include <iostream>
#include <QFileDialog>

DND_GM_Helper_N::Encounter_N::Encounter custom_encounter;

custom_encounter_creator::custom_encounter_creator(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::custom_encounter_creator)
{
    ui->setupUi(this);
}

custom_encounter_creator::~custom_encounter_creator()
{
    delete ui;
}

void custom_encounter_creator::on_txtRaceIn_textChanged(const QString &arg1) {
    custom_encounter.race.name = arg1.toStdString();
}

void custom_encounter_creator::on_SbAcIn_valueChanged(int arg1) {
    custom_encounter.ac = arg1;
}

void custom_encounter_creator::on_SbSizeIn_valueChanged(int arg1) {
    custom_encounter.size = arg1;
    custom_encounter.get_size_category(custom_encounter.size);
}

void custom_encounter_creator::on_SbAgeIn_valueChanged(int arg1) {
    custom_encounter.age = arg1;
}

void custom_encounter_creator::on_SbstrIn_valueChanged(int arg1) {
    custom_encounter.str = arg1;
    custom_encounter.calculate_bonus("ALL");
}

void custom_encounter_creator::on_SbDexIn_valueChanged(int arg1) {
    custom_encounter.dex = arg1;
    custom_encounter.calculate_bonus("ALL");
}

void custom_encounter_creator::on_SbConIn_valueChanged(int arg1) {
    custom_encounter.con = arg1;
    custom_encounter.calculate_bonus("ALL");
}

void custom_encounter_creator::on_SbIntIn_valueChanged(int arg1) {
    custom_encounter.intl = arg1;
    custom_encounter.calculate_bonus("ALL");
}

void custom_encounter_creator::on_SbWisIn_valueChanged(int arg1) {
    custom_encounter.wis = arg1;
    custom_encounter.calculate_bonus("ALL");
}

void custom_encounter_creator::on_SbCarIn_valueChanged(int arg1) {
    custom_encounter.car = arg1;
    custom_encounter.calculate_bonus("ALL");
}

void custom_encounter_creator::on_butAddAtkin_clicked() {
    if (ui->txtNameIn->text().isEmpty() == false && ui->SbNumOfDice && ui->SbDamageDicein) {
        DND_GM_Helper_N::Inventory_N::Damage_Dice encouner_damage_dice;
        encouner_damage_dice.dice_value = ui->SbDamageDicein->value();
        encouner_damage_dice.num_of_dice = ui->SbNumOfDice->value();
        QString attack_name = ui->txtNameIn->text();
        QString attack_description = ui->plainTextEdit->toPlainText().trimmed();
        DND_GM_Helper_N::Encounter_N::Natural_Attack encounter_attack(attack_name.toStdString() , encouner_damage_dice , attack_description.toStdString());
        custom_encounter.add_attack(encounter_attack);
        ui->txtNameIn->clear();
        ui->SbNumOfDice->clear();
        ui->SbDamageDicein->clear();
        ui->plainTextEdit->clear();
    }
}

void custom_encounter_creator::on_butPrintToHtmlIn_clicked() {
    custom_encounter.calculate_bonus("ALL");
    custom_encounter.power = custom_encounter.calculate_power(custom_encounter.hp, custom_encounter.ac , custom_encounter.str , custom_encounter.dex , custom_encounter.con , custom_encounter.intl , custom_encounter.wis , custom_encounter.car);
    QImage encounter_img;
    encounter_img.load(custom_encounter.image_path);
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

<div class="card-header">
)";

    full_output += R"(<img src=")" +
                   custom_encounter.image_path.toStdString() +
                   R"(" style="width:300px;height:300px;object-fit:cover;" alt=")" +
                   custom_encounter.race.name +
                   R"(">)";
full_output += R"(
  <div class="header-info">
    <p class="monster-name">)" + custom_encounter.name + R"(</p>
    <p class="monster-race">)" + custom_encounter.race.name + R"(</p>
    <span class="badge-power">Power )" + std::to_string(custom_encounter.power) + R"(</span>
  </div>
</div>
  <table class="meta-table">
    <tr>
      <td><p class="meta-label">HP</p><p class="meta-value">)" + std::to_string(custom_encounter.hp) + R"(</p></td>
      <td><p class="meta-label">AC</p><p class="meta-value">)" + std::to_string(custom_encounter.ac) + R"(</p></td>
      <td><p class="meta-label">Size</p><p class="meta-value">)" + custom_encounter.size_category + R"( <span class="meta-sub">()" + std::to_string(custom_encounter.size) + R"()</span></p></td>
      <td><p class="meta-label">Age</p><p class="meta-value">)" + std::to_string(custom_encounter.age) + R"(</p></td>
    </tr>
  </table>

  <div class="section">
    <p class="section-title">Characteristics</p>
    <table class="stats-table">
      <tr>
        <td><span class="stat-label">STR </span><span class="stat-value">)" + std::to_string(custom_encounter.str) + " " + R"(</span><span class="stat-mod">)" + (custom_encounter.str_bonus >= 0 ? "+" : "") + std::to_string(custom_encounter.str_bonus) + R"(</span></td>
        <td><span class="stat-label">DEX </span><span class="stat-value">)" + std::to_string(custom_encounter.dex) + " " + R"(</span><span class="stat-mod">)" + (custom_encounter.dex_bonus >= 0 ? "+" : "") + std::to_string(custom_encounter.dex_bonus) + R"(</span></td>
        <td><span class="stat-label">CON </span><span class="stat-value">)" + std::to_string(custom_encounter.con) + " " + R"(</span><span class="stat-mod">)" + (custom_encounter.con_bonus >= 0 ? "+" : "") + std::to_string(custom_encounter.con_bonus) + R"(</span></td>
        <td><span class="stat-label">INT </span><span class="stat-value">)" + std::to_string(custom_encounter.intl) + " " + R"(</span><span class="stat-mod">)" + (custom_encounter.intl_bonus >= 0 ? "  +" : "") + std::to_string(custom_encounter.intl_bonus) + R"(</span></td>
        <td><span class="stat-label">WIS </span><span class="stat-value">)" + std::to_string(custom_encounter.wis) + " " + R"(</span><span class="stat-mod">)" + (custom_encounter.wis_bonus >= 0 ? "  +" : "") + std::to_string(custom_encounter.wis_bonus) + R"(</span></td>
        <td><span class="stat-label">CAR </span><span class="stat-value">)" + std::to_string(custom_encounter.car) + " " + R"(</span><span class="stat-mod">)" + (custom_encounter.car_bonus >= 0 ? "+" : "") + std::to_string(custom_encounter.car_bonus) + R"(</span></td>
      </tr>
    </table>
  </div>

  <div class="section">
    <p class="section-title">Attacks</p>
    <table class="attack-table">
)";
    int encounter_num_of_attaks = custom_encounter.attacks.size();
    for (int i = 0; i < encounter_num_of_attaks; i++) {
        std::string dmg = std::to_string(custom_encounter.attacks[i].damage.num_of_dice)
                          + "d" + std::to_string(custom_encounter.attacks[i].damage.dice_value);
        full_output += R"(      <tr>
        <td class="attack-bullet-td"><span class="attack-bullet"></span></td>
        <td>
          <span class="atk-name">)" + custom_encounter.attacks[i].name + R"(</span>
          <span class="atk-desc">)" + custom_encounter.attacks[i].description + R"(</span>
        </td>
        <td class="atk-dmg-td"><span class="atk-dmg">)" + dmg + R"(</span></td>
      </tr>
)";
    }

    full_output += R"(    </table>
  </div>

  <div class="ornament">&#10022; &#10022; &#10022;</div>

</div>)";
    ui->txtEncounterOut->setHtml(QString::fromStdString(full_output));
}

void custom_encounter_creator::on_butPrintEnconterToPdf_clicked() {
    custom_encounter.calculate_bonus("ALL");
    custom_encounter.power = custom_encounter.calculate_power(custom_encounter.hp, custom_encounter.ac , custom_encounter.str , custom_encounter.dex , custom_encounter.con , custom_encounter.intl , custom_encounter.wis , custom_encounter.car);
    QString defaultName = QString::fromStdString(custom_encounter.race.name) + "_Encounter.pdf";

    QString filePath = QFileDialog::getSaveFileName(
        nullptr,
        "Save Encounter as PDF",
        QDir::homePath() + "/" + defaultName,
        "PDF Files (*.pdf)"
        );

    if (filePath.isEmpty()) return;

    DND_GM_Helper_N::Export_N::PdfExporter::exportEncounterToPdf(
        custom_encounter , filePath);
}

void custom_encounter_creator::on_butClearatks_clicked() {
    custom_encounter.attacks.clear();
}

void custom_encounter_creator::on_butMainMenuIn_clicked() {
    MainMenu *Widget = new MainMenu();
    Widget->show();
    this->close();
}

void custom_encounter_creator::on_SbHpIn_valueChanged(int arg1)
{
    custom_encounter.hp = arg1;
}

void custom_encounter_creator::on_txtEncounterNameIn_textChanged(const QString &arg1) {
    custom_encounter.name = arg1.toStdString();
}
void custom_encounter_creator::on_butGetimageLocIn_clicked() {
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Get IMG Location",
        QDir::homePath(),
        "Images (*.png *.jpg *.jpeg *.bmp *.gif);;All Files (*)"
        );
    custom_encounter.image_path = filePath;
    ui->txtImageLocInandOut->setText(custom_encounter.image_path);
}

void custom_encounter_creator::on_txtImageLocInandOut_textChanged(const QString &arg1) {
    custom_encounter.image_path = arg1;
}
