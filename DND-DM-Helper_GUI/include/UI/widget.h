#ifndef WIDGET_H
#define WIDGET_H
#include <QWidget>
#include <yaml-cpp/yaml.h>
#include "ui_npc_creator.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class DND_GM_Helper;
}
QT_END_NAMESPACE
class Widget : public QWidget
{
    Q_OBJECT
public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    YAML::Node config;
private slots:
    void on_butRandRacein_clicked();
    void on_butPrintNPCinfo_clicked();
    void on_butRandClassin_clicked();
    void on_butRaceNamein_clicked();
    void on_butRandLastNamein_clicked();
    void on_butMalein_clicked();
    void on_butFemalein_clicked();
    void on_butNonBinaryin_clicked();
    void on_Sexetxtin_editingFinished();
    void on_Sizetxtin_editingFinished();
    void on_butRandsize_clicked();
    void on_agetxtin_editingFinished();
    void on_butRandAgein_clicked();
    void on_leveltxtin_editingFinished();
    void on_xptxtin_editingFinished();
    void on_butrandlevel_clicked();
    void on_butRandXP_clicked();
    void on_HPtxtin_editingFinished();
    void on_butCalculatehp_clicked();
    void on_ddAlimetin_activated(int index);
    void on_butRandAlignmentin_clicked();
    void on_ddDivinity_activated(int index);
    void on_butRandDivinity_clicked();
    void on_butDivinitybyaliment_clicked();
    void on_butMakeNPCFItablain_clicked();
    void on_butMainMenuin_clicked();
    void on_butResetallstatsin_clicked();
    void on_ddRace_activated(int index);
    void on_Racetxtin_textChanged(const QString &arg1);
    void on_Classtxtin_textChanged(const QString &arg1);
    void on_ddClassType_activated(int index);
    void on_Nametxtin_textChanged(const QString &arg1);
    void on_ddName_activated(int index);
    void on_LastNametxtin_textChanged(const QString &arg1);
    void on_ddLastName_activated(int index);
    void on_butPrintNPCinfoPDF_clicked();
private:
    Ui::DND_GM_Helper *ui;
};
#endif // WIDGET_H
