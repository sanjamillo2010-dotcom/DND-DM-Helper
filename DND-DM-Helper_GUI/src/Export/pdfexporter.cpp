#include "../include/Export/pdfexporter.h"
#include <QtPrintSupport/QPrinter>
#include <QPrinter>
#include <QTextDocument>
#include <QFileInfo>
#include <QFileDialog>
#include <QDir>
#include <QBuffer>

namespace DND_GM_Helper_N {
namespace Export_N {

PdfExporter::PdfExporter() {}

bool PdfExporter::exportNpcToPdf(const DND_GM_Helper_N::NPC_N::NPC& npc, const QString& filePath)
{
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);
    printer.setPageSize(QPageSize::A4);
    printer.setPageMargins(QMarginsF(10, 10, 10, 10), QPageLayout::Millimeter);

    // Helper lambda for stat bonus display
    auto bonus = [](int b) -> QString {
        return (b >= 0) ? QString("+%1").arg(b) : QString::number(b);
    };

    // Build item rows
    QString itemRows = "";
    if (npc.item_vector.empty()) {
        itemRows = "<tr><td colspan='5' style='color:#888;font-style:italic;padding:4px;'>No items</td></tr>";
    } else {
        for (int i = 0; i < (int)npc.item_vector.size(); i++) {
            QString bg = (i % 2 == 0) ? "#f5ecd7" : "#fdf6e3";
            itemRows += QString("<tr style=\"background:%1;\">"
                                "<td>%2</td><td>%3</td>"
                                "<td style='color:#555;font-size:9px;'>%4</td>"
                                "<td align='right'>%5 gp</td>"
                                "<td align='right'>%6 g</td></tr>")
                            .arg(bg)
                            .arg(i + 1)
                            .arg(QString::fromStdString(npc.item_vector[i]->name))
                            .arg(QString::fromStdString(npc.item_vector[i]->description))
                            .arg(npc.item_vector[i]->price)
                            .arg(npc.item_vector[i]->weigh);
        }
    }

    // Calculate total inventory weight (items + armor + weapons)
    int total_weigh = 0;
    for (int i = 0; i < (int)npc.item_vector.size(); i++) {
        total_weigh += npc.item_vector[i]->weigh;
    }
    total_weigh += npc.armor.weigh;
    total_weigh += npc.shield.weigh;
    total_weigh += npc.weapon1.weigh;
    total_weigh += npc.weapon2.weigh;
    total_weigh += npc.weapon3.weigh;
    total_weigh += npc.weapon4.weigh;
    total_weigh += npc.weapon5.weigh;

    // Build weapon rows — only non-empty weapons, with damage dice
    struct WeaponRef {
        const DND_GM_Helper_N::Inventory_N::Weapon* w;
    };
    std::vector<WeaponRef> weapons = {
        {&npc.weapon1}, {&npc.weapon2}, {&npc.weapon3},
        {&npc.weapon4}, {&npc.weapon5}
    };
    QString weaponRows = "";
    int wi = 0;
    for (const auto& wr : weapons) {
        if (wr.w->name.empty()) continue;
        QString bg = (wi % 2 == 0) ? "#fdf6e3" : "#f5ecd7";
        QString dice = QString("%1d%2")
                           .arg(wr.w->attack.num_of_dice)
                           .arg(wr.w->attack.dice_value);
        weaponRows += QString("<tr style=\"background:%1;\">"
                              "<td>%2</td>"
                              "<td style='font-size:10px;color:#555;'>%3</td>"
                              "<td align='center'><b>%4</b></td>"
                              "</tr>")
                          .arg(bg)
                          .arg(QString::fromStdString(wr.w->name))
                          .arg(QString::fromStdString(wr.w->type))
                          .arg(dice);
        wi++;
    }
    if (weaponRows.isEmpty()) {
        weaponRows = "<tr><td colspan='3' style='color:#888;font-style:italic;padding:4px;'>No weapons</td></tr>";
    }

    // Build HP checkboxes — one per HP point, max 50
    QString hpBoxes = "";
    int maxBoxes = qMin(npc.hp, 50);
    for (int i = 0; i < maxBoxes; i++) {
        hpBoxes += "&#9744; ";
        if ((i + 1) % 10 == 0) hpBoxes += "<br/>";
    }
    if (npc.hp > 50) {
        hpBoxes += QString("<span style='font-size:9px;color:#888;'>... +%1 more</span>")
                       .arg(npc.hp - 50);
    }

    QString html = QString(R"(
<html>
<body style="font-family: 'Georgia', serif; background-color: #fdf6e3; color: #1a0a00; margin:0; padding:0;">

<!-- TITLE BANNER -->
<table width="100%" cellpadding="4" cellspacing="0"
       style="background:#7b2d00; border:2px solid #3b1500; margin-bottom:6px;">
    <tr>
        <td align="center" style="color:#f5e6c8; font-size:20px; font-weight:bold; letter-spacing:2px;">
            &#9876; D&amp;D 3.5 &mdash; NPC SHEET &#9876;
        </td>
    </tr>
</table>

<!-- NAME BAR -->
<table width="100%" cellpadding="4" cellspacing="0"
       style="background:#f5ecd7; border:2px solid #7b2d00; margin-bottom:6px;">
    <tr>
        <td style="font-size:18px; font-weight:bold; color:#7b2d00;">%1 %2</td>
        <td align="right" style="font-size:8px; color:#555;">
            <b>Race:</b> %3 &nbsp;|&nbsp; <b>Class:</b> %4 &nbsp;|&nbsp;
            <b>Alignment:</b> %14 &nbsp;|&nbsp; <b>Deity:</b> %15
        </td>
    </tr>
</table>

<!-- ROW 1: BASIC INFO + ABILITY SCORES -->
<table width="100%" cellpadding="0" cellspacing="6" style="margin-bottom:6px;">
<tr valign="top">

    <!-- LEFT: Basic Info -->
    <td width="48%">
        <table width="100%" cellpadding="4" cellspacing="0"
               style="border:2px solid #7b2d00; background:#fdf6e3;">
            <tr style="background:#7b2d00;">
                <td colspan="4" style="color:#f5e6c8; font-weight:bold; font-size:11px;
                    letter-spacing:1px; padding:3px 6px;">CHARACTER INFO</td>
            </tr>
            <tr style="background:#f5ecd7;">
                <td width="30%"><b>Sex</b></td><td>%5</td>
                <td width="30%"><b>Age</b></td><td>%6</td>
            </tr>
            <tr>
                <td><b>Size</b></td><td>%11</td>
                <td><b>Category</b></td><td>%12</td>
            </tr>
            <tr style="background:#f5ecd7;">
                <td><b>Level</b></td><td>%7</td>
                <td><b>XP</b></td><td>%8</td>
            </tr>
            <tr>
                <td><b>Max HP</b></td><td>%9</td>
                <td><b>AC</b></td><td>%10</td>
            </tr>
            <tr style="background:#f5ecd7;">
                <td><b>Natural Armor</b></td><td>%13</td>
                <td></td><td></td>
            </tr>
        </table>
    </td>

    <td width="4%"></td>

    <!-- RIGHT: Ability Scores -->
    <td width="48%">
        <table width="100%" cellpadding="4" cellspacing="0"
               style="border:2px solid #7b2d00; background:#fdf6e3;">
            <tr style="background:#7b2d00;">
                <td colspan="3" style="color:#f5e6c8; font-weight:bold; font-size:11px;
                    letter-spacing:1px; padding:3px 6px;">ABILITY SCORES</td>
            </tr>
            <tr style="background:#f5ecd7; text-align:center;">
                <td><b>Ability</b></td><td><b>Score</b></td><td><b>Modifier</b></td>
            </tr>
            <tr style="text-align:center;">
                <td><b>STR</b></td><td>%16</td><td>%17</td>
            </tr>
            <tr style="background:#f5ecd7; text-align:center;">
                <td><b>DEX</b></td><td>%18</td><td>%19</td>
            </tr>
            <tr style="text-align:center;">
                <td><b>CON</b></td><td>%20</td><td>%21</td>
            </tr>
            <tr style="background:#f5ecd7; text-align:center;">
                <td><b>INT</b></td><td>%22</td><td>%23</td>
            </tr>
            <tr style="text-align:center;">
                <td><b>WIS</b></td><td>%24</td><td>%25</td>
            </tr>
            <tr style="background:#f5ecd7; text-align:center;">
                <td><b>CHA</b></td><td>%26</td><td>%27</td>
            </tr>
        </table>
    </td>

</tr>
</table>

<!-- HP TRACKING -->
<table width="100%" cellpadding="4" cellspacing="0"
       style="border:2px solid #7b2d00; background:#fdf6e3; margin-bottom:6px;">
    <tr style="background:#7b2d00;">
        <td colspan="2" style="color:#f5e6c8; font-weight:bold; font-size:11px;
            letter-spacing:1px; padding:3px 6px;">HIT POINT TRACKING</td>
    </tr>
    <tr valign="top">
        <td width="35%" style="padding:6px;">
            <table width="100%" cellpadding="6" cellspacing="0"
                   style="border:1px solid #c9a96e; text-align:center;">
                <tr style="background:#f5ecd7;">
                    <td><b>Max HP</b></td>
                    <td><b>Current HP</b></td>
                    <td><b>Temp HP</b></td>
                </tr>
                <tr style="font-size:15px;">
                    <td><b>%9</b></td>
                    <td style="border-bottom:2px solid #7b2d00;">&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</td>
                    <td style="border-bottom:2px solid #7b2d00;">&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</td>
                </tr>
            </table>
        </td>
        <td style="padding:6px; font-size:11px; line-height:1.8;">
            <b style="font-size:10px;">Damage taken (tick one box per point of damage):</b><br/>
            %28
        </td>
    </tr>
</table>

<!-- ROW 2: ARMOR + WEAPONS -->
<table width="100%" cellpadding="0" cellspacing="6" style="margin-bottom:6px;">
<tr valign="top">

    <!-- LEFT: Armor & Shield -->
    <td width="48%">
        <table width="100%" cellpadding="4" cellspacing="0"
               style="border:2px solid #7b2d00; background:#fdf6e3;">
            <tr style="background:#7b2d00;">
                <td colspan="3" style="color:#f5e6c8; font-weight:bold; font-size:11px;
                    letter-spacing:1px; padding:3px 6px;">ARMOR &amp; SHIELD</td>
            </tr>
            <tr style="background:#f5ecd7; font-size:10px;">
                <td><b>Slot</b></td><td><b>Name</b></td><td><b>Protection</b></td>
            </tr>
            <tr>
                <td><b>Armor</b></td>
                <td>%29<br/><span style="font-size:9px;color:#555;">%32 | Max Dex Bonus: %31</span></td>
                <td align="center">%30</td>
            </tr>
            <tr style="background:#f5ecd7;">
                <td><b>Shield</b></td>
                <td>%33<br/><span style="font-size:9px;color:#555;">%35</span></td>
                <td align="center">%34</td>
            </tr>
        </table>
    </td>

    <td width="4%"></td>

    <!-- RIGHT: Weapons -->
    <td width="48%">
        <table width="100%" cellpadding="4" cellspacing="0"
               style="border:2px solid #7b2d00; background:#fdf6e3;">
            <tr style="background:#7b2d00;">
                <td colspan="3" style="color:#f5e6c8; font-weight:bold; font-size:11px;
                    letter-spacing:1px; padding:3px 6px;">WEAPONS</td>
            </tr>
            <tr style="background:#f5ecd7; font-size:10px;">
                <td><b>Name</b></td><td><b>Type</b></td><td align="center"><b>Damage</b></td>
            </tr>
            %36
        </table>
    </td>

</tr>
</table>

<!-- ITEMS -->
<table width="100%" cellpadding="4" cellspacing="0"
       style="border:2px solid #7b2d00; background:#fdf6e3; margin-bottom:6px;">
    <tr style="background:#7b2d00;">
        <td colspan="5" style="color:#f5e6c8; font-weight:bold; font-size:11px;
            letter-spacing:1px; padding:3px 6px;">INVENTORY</td>
    </tr>
    <tr style="background:#f5ecd7; font-size:10px;">
        <td width="5%"><b>#</b></td>
        <td width="25%"><b>Name</b></td>
        <td><b>Description</b></td>
        <td width="12%" align="right"><b>Value</b></td>
        <td width="12%" align="right"><b>Weight</b></td>
    </tr>
    %37
    <tr style="background:#7b2d00;">
        <td colspan="4" align="right"
            style="color:#f5e6c8; font-weight:bold; font-size:10px; padding:3px 6px;">
            TOTAL WEIGHT (items + armor + weapons):
        </td>
        <td align="right"
            style="color:#f5e6c8; font-weight:bold; font-size:10px; padding:3px 6px;">
            %38 g
        </td>
    </tr>
</table>

<!-- FOOTER -->
<table width="100%" cellpadding="2" cellspacing="0" style="margin-top:6px;">
    <tr>
        <td align="center" style="font-size:8px; color:#999; border-top:1px solid #c9a96e;">
            Generated by DND-DM-Helper &middot; D&amp;D 3.5e NPC Sheet
        </td>
    </tr>
</table>

</body></html>
    )")
                       .arg(QString::fromStdString(npc.name),                                         // %1
                            QString::fromStdString(npc.last_name),                                     // %2
                            QString::fromStdString(npc.race.name),                                    // %3
                            QString::fromStdString(npc.classtype.name))                               // %4
                       .arg(QString::fromStdString(npc.sexe))                                         // %5
                       .arg(npc.age)                                                                  // %6
                       .arg(npc.level)                                                                // %7
                       .arg(npc.xp)                                                                   // %8
                       .arg(npc.hp)                                                                   // %9
                       .arg(npc.ac)                                                                   // %10
                       .arg(npc.size)                                                                 // %11
                       .arg(QString::fromStdString(npc.size_category))                                 // %12
                       .arg(npc.natural_armor)                                                        // %13
                       .arg(QString::fromStdString(npc.alignment.part1_of_alignment + " " + npc.alignment.part2_of_alignment)) // %14
                       .arg(QString::fromStdString(npc.divinity.name))                                // %15
                       .arg(npc.str).arg(bonus(npc.str_bonus))                                        // %16 %17
                       .arg(npc.dex).arg(bonus(npc.dex_bonus))                                        // %18 %19
                       .arg(npc.con).arg(bonus(npc.con_bonus))                                        // %20 %21
                       .arg(npc.intl).arg(bonus(npc.intl_bonus))                                        // %22 %23
                       .arg(npc.wis).arg(bonus(npc.wis_bonus))                                        // %24 %25
                       .arg(npc.car).arg(bonus(npc.car_bonus))                                        // %26 %27
                       .arg(hpBoxes)                                                                  // %28
                       .arg(QString::fromStdString(npc.armor.name))                                   // %29
                       .arg(npc.armor.prot)                                                           // %30
                       .arg(npc.armor.max_dex_bonus)                                                   // %31
                       .arg(QString::fromStdString(npc.armor.type))                                   // %32
                       .arg(QString::fromStdString(npc.shield.name))                                  // %33
                       .arg(npc.shield.prot)                                                          // %34
                       .arg(QString::fromStdString(npc.shield.type))                                  // %35
                       .arg(weaponRows)                                                               // %36
                       .arg(itemRows)                                                                 // %37
                       .arg(total_weigh);                                                              // %38

    QTextDocument doc;
    doc.setHtml(html);
    doc.setPageSize(printer.pageRect(QPrinter::Point).size());
    doc.print(&printer);

    return QFileInfo::exists(filePath);
}

bool PdfExporter::exportEncounterToPdf(
    const DND_GM_Helper_N::Encounter_N::Encounter& encounter,
    const QString& filePath)
{
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);
    printer.setPageSize(QPageSize::A4);
    printer.setPageMargins(QMarginsF(10, 10, 10, 10), QPageLayout::Millimeter);

    // ----------------------------
    // BONUS HELPER
    // ----------------------------
    auto bonus = [](int b) -> QString {
        return (b >= 0) ? QString("+%1").arg(b) : QString::number(b);
    };

    // ----------------------------
    // SCALE + EMBED IMAGE (FIX)
    // ----------------------------
    QImage img;
    img.load(encounter.image_path);

    if (!img.isNull()) {
        img = img.scaled(
            300, 300,
            Qt::KeepAspectRatioByExpanding,
            Qt::SmoothTransformation
            );
    }

    QByteArray byteArray;
    QBuffer buffer(&byteArray);
    buffer.open(QIODevice::WriteOnly);
    img.save(&buffer, "PNG");

    QString base64Image = QString(byteArray.toBase64());

    // ----------------------------
    // ATTACK TABLE
    // ----------------------------
    QString attackRows;

    if (encounter.attacks.empty()) {
        attackRows =
            "<tr><td colspan='3' style='color:#888;font-style:italic;padding:4px;'>No natural attacks</td></tr>";
    } else {
        for (int i = 0; i < (int)encounter.attacks.size(); i++) {

            QString bg = (i % 2 == 0) ? "#fdf6e3" : "#f5ecd7";

            QString dice = QString("%1d%2")
                               .arg(encounter.attacks[i].damage.num_of_dice)
                               .arg(encounter.attacks[i].damage.dice_value);

            attackRows += QString(
                              "<tr style='background:%1;'>"
                              "<td><b>%2</b></td>"
                              "<td align='center'><b>%3</b></td>"
                              "<td style='font-size:9px;color:#555;'>%4</td>"
                              "</tr>"
                              )
                              .arg(bg)
                              .arg(QString::fromStdString(encounter.attacks[i].name))
                              .arg(dice)
                              .arg(QString::fromStdString(encounter.attacks[i].description));
        }
    }

    // ----------------------------
    // HP BOXES
    // ----------------------------
    QString hpBoxes;
    int maxBoxes = qMin(encounter.hp, 50);

    for (int i = 0; i < maxBoxes; i++) {
        hpBoxes += "&#9744; ";
        if ((i + 1) % 10 == 0) hpBoxes += "<br/>";
    }

    if (encounter.hp > 50) {
        hpBoxes += QString("<span style='font-size:9px;color:#888;'>... +%1 more</span>")
                       .arg(encounter.hp - 50);
    }

    // ----------------------------
    // HTML
    // ----------------------------
    QString html = QString(R"(
<html>
<body style="font-family: Georgia, serif; background:#fdf6e3; color:#1a0a00; margin:0;">

<table width="100%" style="background:#1a3d00; color:#d4f5c8; font-size:20px;">
<tr><td align="center">D&D ENCOUNTER SHEET</td></tr>
</table>

<table width="100%" style="background:#f5ecd7; margin-top:6px;">
<tr>
    <td style="font-size:18px; font-weight:bold;">%1</td>
    <td align="right">
       Race : %2 | Size: %3 (%4) | Age: %5 | Power: %6
    </td>
</tr>
</table>

<table width="100%" style="margin-top:6px;">
<tr>

<td width="50%" style="vertical-align:top;">
    <b>Encounter Info</b><br>
    HP: %7<br>
    AC: %8<br>
</td>

<td width="50%" align="right">
    <img src="data:image/png;base64,%IMG%"
         width="88"
         height="88"
         style="border:2px solid #1a3d00;">
</td>

</tr>
</table>

<hr>

<table width="100%">
<tr><td><b>STR:</b> %9 %10</td><td><b>DEX:</b> %11 %12</td></tr>
<tr><td><b>CON:</b> %13 %14</td><td><b>INT:</b> %15 %16</td></tr>
<tr><td><b>WIS:</b> %17 %18</td><td><b>CHA:</b> %19 %20</td></tr>
</table>

<hr>

<b>HP Tracking:</b><br>
%21

<hr>

<table width="100%" border="1">
<tr><th>Name</th><th>Damage</th><th>Description</th></tr>
%22
</table>

</body>
</html>
)")
                       .arg(QString::fromStdString(encounter.name)) // %1
                       .arg(QString::fromStdString(encounter.race.name)) // #2
                       .arg(encounter.size)                              // %3
                       .arg(QString::fromStdString(encounter.size_category)) // %4
                       .arg(encounter.age)                              // %5
                       .arg(encounter.power)                            // %6
                       .arg(encounter.hp)                               // %7
                       .arg(encounter.ac)                               // %8
                       .arg(encounter.str).arg(bonus(encounter.str_bonus)) // %9 %10
                       .arg(encounter.dex).arg(bonus(encounter.dex_bonus)) // %11 %12
                       .arg(encounter.con).arg(bonus(encounter.con_bonus)) // %13 %14
                       .arg(encounter.intl).arg(bonus(encounter.intl_bonus)) // %15 %16
                       .arg(encounter.wis).arg(bonus(encounter.wis_bonus)) // %17 %18
                       .arg(encounter.car).arg(bonus(encounter.car_bonus)) // %19 %20
                       .arg(hpBoxes)                                      // %21
                       .arg(attackRows)                                   // %22
                       .replace("%IMG%", base64Image);

    // ----------------------------
    // PRINT TO PDF
    // ----------------------------
    QTextDocument doc;
    doc.setHtml(html);
    doc.setPageSize(printer.pageRect(QPrinter::Point).size());
    doc.print(&printer);

    return QFileInfo::exists(filePath);
}

} // Export_N
} // DND_GM_Helper_N
