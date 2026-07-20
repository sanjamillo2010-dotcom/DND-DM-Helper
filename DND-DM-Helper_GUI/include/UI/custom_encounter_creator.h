#ifndef CUSTOM_ENCOUNTER_CREATOR_H
#define CUSTOM_ENCOUNTER_CREATOR_H

#include <QWidget>

namespace Ui {
class custom_encounter_creator;
}

class custom_encounter_creator : public QWidget
{
    Q_OBJECT

public:
    explicit custom_encounter_creator(QWidget *parent = nullptr);
    ~custom_encounter_creator();

private slots:
    void on_SbAcIn_valueChanged(int arg1);

    void on_txtRaceIn_textChanged(const QString &arg1);

    void on_butPrintToHtmlIn_clicked();

    void on_SbDexIn_valueChanged(int arg1);

    void on_SbstrIn_valueChanged(int arg1);

    void on_SbAgeIn_valueChanged(int arg1);

    void on_SbSizeIn_valueChanged(int arg1);

    void on_butPrintEnconterToPdf_clicked();

    void on_SbCarIn_valueChanged(int arg1);

    void on_SbWisIn_valueChanged(int arg1);

    void on_SbIntIn_valueChanged(int arg1);

    void on_SbConIn_valueChanged(int arg1);

    void on_butAddAtkin_clicked();

    void on_butClearatks_clicked();

    void on_butMainMenuIn_clicked();

    void on_SbHpIn_valueChanged(int arg1);

    void on_txtEncounterNameIn_textChanged(const QString &arg1);

    void on_butGetimageLocIn_clicked();

    void on_txtImageLocInandOut_textChanged(const QString &arg1);

private:

    Ui::custom_encounter_creator *ui;
};

#endif // CUSTOM_ENCOUNTER_CREATOR_H
