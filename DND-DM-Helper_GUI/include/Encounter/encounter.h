#ifndef ENCOUNTER_H
#define ENCOUNTER_H

#include "../include/NPC/Race.h"
#include "../include/Encounter/natural_attack.h"

#include <QString>
#include <random>

namespace DND_GM_Helper_N {
namespace Encounter_N {

class Encounter
{
public:
    Encounter();
    std::string name;
    DND_GM_Helper_N::NPC_N::Race race;
    int hp;
    int ac;
    int power;
    int str;
    int str_bonus;
    int dex;
    int dex_bonus;
    int con;
    int con_bonus;
    int intl;
    int intl_bonus;
    int wis;
    int wis_bonus;
    int car;
    int car_bonus;
    int size;
    int age;
    std::string size_category;
    std::vector<DND_GM_Helper_N::Encounter_N::Natural_Attack> attacks;
    QString image_path;

    void set_name(std::string iname);
    void set_encounter_race(std::string iname , int imax_size , int imax_age);
    void set_hp(int ihp);
    int calculate_power(int ihp ,int ica , int istr , int idex , int icon , int iintl , int iwis , int icar);
    void calculate_bonus(std::string what_carak);
    void set_carak(int istr , int idex , int icon , int iintl , int iwis , int icar);
    void get_size_category(int isize);
    void get_rand_size();
    void get_rand_age();
    void add_attack(Natural_Attack inatural_attack);

};

} //Encounter_N
} //DND_GM_Helper_N

#endif // ENCOUNTER_H
