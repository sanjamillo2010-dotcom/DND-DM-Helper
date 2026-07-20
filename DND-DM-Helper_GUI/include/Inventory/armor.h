#ifndef ARMOR_H
#define ARMOR_H

#include <yaml-cpp/yaml.h>

namespace DND_GM_Helper_N {
namespace Inventory_N {

class Armor
{
public:
    std::string name;
    std::string file_name;
    int price; //1 = 1 pc | 10 = 1 pa | 100 = 1 po | 1000 = 1 pp |
    int prot;
    int max_dex_bonus;
    int weigh; //en 'g'
    std::string type;
    bool is_shild;
    bool as_iron;
    int index;
    Armor();
    void Get_Stats_from_YAML(std::string ArmorName , YAML::Node ArmorNODE);
};

}//Inventory
}//DND_GM_Helper_N

#endif // ARMOR_H
