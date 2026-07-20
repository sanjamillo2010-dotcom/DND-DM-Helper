#include "../../include/Encounter/encounter.h"

namespace DND_GM_Helper_N {
namespace Encounter_N {

Encounter::Encounter() {}

void Encounter::set_name(std::string iname) {
    name = iname;
}

void Encounter::set_encounter_race(std::string iname , int imax_size , int imax_age) {
    race.name = iname;
    race.max_size = imax_size;
    race.max_age = imax_age;
}

void Encounter::set_hp(int ihp) {
    if (ihp > 0){
        hp = ihp;
    }
}

int Encounter::calculate_power(int ihp ,int ica , int istr , int idex , int icon , int iintl , int iwis , int icar) {
    return (ihp + ica + istr + idex + icon + iintl + iwis + icar)/20 ;
}

void Encounter::calculate_bonus(std::string what_carak){
    if (what_carak == "STR"){
        str_bonus = (str / 2) - 5;
    }
    else if (what_carak == "DEX"){
        dex_bonus = (dex / 2) - 5;
    }
    else if (what_carak == "CON"){
        con_bonus = (con / 2) - 5;
    }
    else if (what_carak == "INT"){
        intl_bonus = (intl / 2) - 5;
    }
    else if (what_carak == "WIS"){
        wis_bonus = (wis / 2) - 5;
    }
    else if (what_carak == "CHA"){
        car_bonus = (car / 2) - 5;
    }
    else if (what_carak == "ALL") {
        str_bonus = (str / 2) - 5;
        dex_bonus = (dex / 2) - 5;
        con_bonus = (con / 2) - 5;
        intl_bonus = (intl / 2) - 5;
        wis_bonus = (wis / 2) - 5;
        car_bonus = (car / 2) - 5;
    }
}

void Encounter::set_carak(int istr , int idex , int icon , int iintl , int iwis , int icar) {
    str = istr;
    dex = idex;
    con = icon;
    intl = iintl;
    wis = iwis;
    car = icar;
}

void Encounter::get_size_category(int isize){
    if (isize <= 20)  size_category = "Tiny";
    else if (isize <= 100)  size_category = "Small";
    else if (isize <= 190)  size_category = "Medium";
    else if (isize <= 320)  size_category = "Large";
    else if (isize <= 640)  size_category = "Huge";
    else size_category = "Gargantuan";
}

void Encounter::get_rand_size() {
    std::random_device SIZErd;
    std::mt19937 SIZEgen(SIZErd());
    std::uniform_int_distribution<> SIZEdis(race.max_size / 2,race.max_size + 10);
    size = SIZEdis(SIZEgen);
    get_size_category(size);
}

void Encounter::get_rand_age() {
    std::random_device AGErd;
    std::mt19937 AGEgen(AGErd());
    std::uniform_int_distribution<> AGEdis(race.max_age / 4,race.max_age + 10);
    age = AGEdis(AGEgen);
}

void Encounter::add_attack(Natural_Attack inatural_attack) {
    attacks.push_back(inatural_attack);
}

} // Encounter_N
} //DND_GM_Helper_N
