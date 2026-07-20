#include "../include/NPC/classtype.h"

#include <iostream>
#include <random>
#include <yaml-cpp/yaml.h>

namespace DND_GM_Helper_N {
namespace NPC_N {

ClassType::ClassType(const std::string& className) : name(className) {}

void ClassType::set_usualLastname(::YAML::Node& config,std::string& className) {
    if (config && config["npc_conf"] && config["npc_conf"]["Classtype"]) {
        std::vector<std::string> ClassType_list;
        YAML::Node YAMLClassType_list = config["npc_conf"]["Classtype"];
        for (const auto& Node : YAMLClassType_list) {
            ClassType_list.push_back(Node.as<std::string>());
        }
        if (std::find(ClassType_list.begin(), ClassType_list.end(), className) != ClassType_list.end()) {
            ::YAML::Node Node = config["npc_conf"][className];
            ::YAML::Node namesNode;
            if (Node.IsSequence() && Node.size() > 0) {
                namesNode = Node[0]["usualLastNames"];
            } else if (Node.IsMap()) {
                namesNode = Node["usualLastNames"];
            }

            if (namesNode && namesNode.IsSequence()) {
                usual_last_names = namesNode.as<std::vector<std::string>>();
            } else {
                std::runtime_error("classType Name Error");
            }
        }
        else {
            throw std::runtime_error("ClassType Name Error");
        }
    } else if (!config && !config["npc_conf"] || !config["npc_conf"]["Classtype"]) {
        throw std::runtime_error("YAML File Error");
    }
}

std::string ClassType::GetRandomLastName(){
    if (usual_last_names.empty()) {
        return "Unknown";
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, usual_last_names.size() - 1);

    return usual_last_names[dis(gen)];
}

void ClassType::set_AlowedArmors(YAML::Node config, std::string& className) {
    if (!config && !config["npc_conf"] || !config["npc_conf"]["Classtype"]) {
        throw std::runtime_error("YAML File Error");
    }
    else if (config && config["npc_conf"] || config["npc_conf"]["Classtype"]) {
        std::vector<std::string> ClassType_list;
        YAML::Node YAMLClassType_list = config["npc_conf"]["Classtype"];
        for (const auto& Node : YAMLClassType_list) {
            ClassType_list.push_back(Node.as<std::string>());
        }
        if (std::find(ClassType_list.begin(), ClassType_list.end(), className) != ClassType_list.end()) {
            ClassType::has_light_armor = config["npc_conf"][className]["HasLightArmor"].as<bool>();
            ClassType::has_mid_armor   = config["npc_conf"][className]["HasMidArmor"].as<bool>();
            ClassType::has_heavy_armor = config["npc_conf"][className]["HasHeavyArmor"].as<bool>();
            ClassType::has_targe      = config["npc_conf"][className]["Hastarge"].as<bool>();
            ClassType::has_shild      = config["npc_conf"][className]["HasShild"].as<bool>();
        }
        else {
            throw std::runtime_error("Bad ClassType name");
        }
    }
}

void ClassType::set_HPdice(::YAML::Node config) {
    if (config && config["npc_conf"] || config["npc_conf"]["Classtype"]) {
        YAML::Node classNode = config["npc_conf"][name];
        YAML::Node hpNode;
        if (classNode.IsSequence() && classNode.size() > 0) {
            hpNode = classNode[0]["HPdice"];
        }
        else if (classNode.IsMap()) {
            hpNode = classNode["HPdice"];
        }
        if (hpNode && hpNode.IsScalar()) {
            hp_dice = hpNode.as<int>();
        }
    }
    else if (!config && !config["npc_conf"] || !config["npc_conf"]["Classtype"]) {
        throw std::runtime_error("YAML File Error");
    }
    if (hp_dice <= 0) {
        static const std::map<std::string, int> defaultHP = {
            {"Barbarian", 12}, {"Bard", 6},    {"Cleric", 8},
            {"Druid", 8},      {"Fighter", 10}, {"Monk", 8},
            {"Paladin", 10},   {"Rogue", 8},    {"Wizard", 4}
        };
        auto it = defaultHP.find(name);
        hp_dice = (it != defaultHP.end()) ? it->second : 8;
    }
    else if (!config && !config["npc_conf"] || !config["npc_conf"]["Classtype"]) {
        throw std::runtime_error("YAML File Error");
    }
}

void ClassType::set_AlowedWeapon(::YAML::Node config) {
    if (!config && !config["npc_conf"] || !config["npc_conf"]["Classtype"]) {
        throw std::runtime_error("YAML File Error");
    }
    else if (config && config["npc_conf"] && config["npc_conf"]["Classtype"]) {
        has_simple_light = config["npc_conf"][name]["Hassimple_light"].as<bool>();
        has_simple_one_handed = config["npc_conf"][name]["Hassimple_one_handed"].as<bool>();
        has_simple_two_handed = config["npc_conf"][name]["Hassimple_two_handed"].as<bool>();
        has_simple_ranged = config["npc_conf"][name]["Hassimple_ranged"].as<bool>();
        has_martial_light = config["npc_conf"][name]["Hasmartial_light"].as<bool>();
        has_martial_one_handed = config["npc_conf"][name]["Hasmartial_one_handed"].as<bool>();
        has_martial_two_handed = config["npc_conf"][name]["Hasmartial_two_handed"].as<bool>();
        has_martial_ranged = config["npc_conf"][name]["Hasmartial_ranged"].as<bool>();
        has_exotic_light = config["npc_conf"][name]["Hasexotic_light"].as<bool>();
        has_exotic_one_handed = config["npc_conf"][name]["Hasexotic_one_handed"].as<bool>();
        has_exotic_two_handed = config["npc_conf"][name]["Hasexotic_two_handed"].as<bool>();
        has_exotic_ranged = config["npc_conf"][name]["Hasexotic_ranged"].as<bool>();
    }
}

void ClassType::Set_ClassType_Stats(YAML::Node config) {
    if (!config && !config["npc_conf"] || !config["npc_conf"]["Classtype"]) {
        throw std::runtime_error("YAML File Error");
    }
    else if (config && config["npc_conf"] && config["npc_conf"]["Classtype"]) {
        set_AlowedArmors(config , name);
        set_usualLastname(config , name);
        set_HPdice(config);
        set_AlowedWeapon(config);
    }
}

} // namespace DND_GM_Helper_N
} // namespace NPC_N
