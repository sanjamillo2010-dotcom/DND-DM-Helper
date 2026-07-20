#include "../include/UI/mainmenu.h"
#include "../include/UI/widget.h"
#include "../include/UI/encounter_creator.h"
#include "ui_mainmenu.h"

MainMenu::MainMenu(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainMenu)
{
    ui->setupUi(this);
}

MainMenu::~MainMenu()
{
    delete ui;
}

void MainMenu::on_butNpcCreatorin_clicked() {
    Widget *widget = new Widget();
    widget->show();
    this->close();
}

void MainMenu::on_butEncounterCreatorin_clicked() {
    encounter_creator *Widget = new encounter_creator();
    Widget->show();
    this->close();
}
