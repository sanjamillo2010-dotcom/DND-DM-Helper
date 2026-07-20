#ifndef CLASSTYPE_H
#define CLASSTYPE_H

#include <string>
#include <vector>
#include <yaml-cpp/yaml.h>

namespace DND_GM_Helper_N {
namespace NPC_N {

class ClassType {
public:
    std::string name;
    std::vector<std::string> usual_last_names;
    bool has_light_armor;
    bool has_mid_armor;
    bool has_heavy_armor;

    bool has_shild;
    bool has_targe;

    bool has_simple_light;
    bool has_simple_one_handed;
    bool has_simple_two_handed;
    bool has_simple_ranged;

    bool has_martial_light;
    bool has_martial_one_handed;
    bool has_martial_two_handed;
    bool has_martial_ranged;

    bool has_exotic_light;
    bool has_exotic_one_handed;
    bool has_exotic_two_handed;
    bool has_exotic_ranged;

    int hp_dice = 0;

    ClassType() = default;

    explicit ClassType(const std::string& className);

    void set_usualLastname(::YAML::Node& config,std::string& className);

    void set_AlowedArmors(::YAML::Node config , std::string& className);

    void set_AlowedWeapon(::YAML::Node config);

    void set_HPdice(::YAML::Node config);

    void print_ClassType_Info_CLmode();

    std::string GetRandomLastName();

    void Set_ClassType_Stats(YAML::Node config);
};

} // namespace DND_GM_Helper_N
} // namespace NPC_N

#endif // CLASSTYPE_H
