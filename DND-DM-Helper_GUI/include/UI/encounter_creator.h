#ifndef ENCOUNTER_CREATOR_H
#define ENCOUNTER_CREATOR_H

#include <QWidget>
#include <QListWidgetItem>

namespace Ui {
class encounter_creator;
}

class encounter_creator : public QWidget
{
    Q_OBJECT

public:
    explicit encounter_creator(QWidget *parent = nullptr);
    ~encounter_creator();

private slots:

    void on_butMainMenuin_clicked();

    void on_listWidget_itemClicked(QListWidgetItem *item);

    void on_butPrintToPfdin_clicked();

    void on_lineEdit_textChanged(const QString &text);

    void on_butCreateCustomEncounterIn_clicked();

private:
    Ui::encounter_creator *ui;

};

#endif // ENCOUNTER_CREATOR_H
