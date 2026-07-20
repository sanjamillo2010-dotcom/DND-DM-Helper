#include "../include/NPC/Race.h"

#include <iostream>
#include <random>
#include <yaml-cpp/yaml.h>

namespace DND_GM_Helper_N {
namespace NPC_N {

Race::Race(const std::string& raceName) : name(raceName), max_size(0), max_age(0) {}

void Race::set_usualname(YAML::Node& config, const std::string& raceName) {
    if (config && config["npc_conf"] && config["npc_conf"]["race"]) {
        ::YAML::Node Node = config["npc_conf"][raceName];
        ::YAML::Node namesNode;
        if (Node.IsSequence() && Node.size() > 0) {
            namesNode = Node[0]["usualNames"];
        } else if (Node.IsMap()) {
            namesNode = Node["usualNames"];
        }
        if (namesNode && namesNode.IsSequence()) {
            usual_names = namesNode.as<std::vector<std::string>>();
        } else {
            throw std::runtime_error("Race Name Error");
        }
    } else {
        throw std::runtime_error("YAML File Error");
    }
}

void Race::print_race_info() {
    std::cout << "Race: "<< this->name << "\n" << "Usual Names: ";
    for (const auto& name : this->usual_names) {
        std::cout << name << " ";
    }
    std::cout << "\nMax Size: " << max_size << std::endl << "Max Age: " << max_age << std::endl;
}

std::string Race::GetRandomName() {
    if (usual_names.empty()) {
        return "Unknown";
    }
    else {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, usual_names.size() - 1);

        return usual_names[dis(gen)];
    }
}

void Race::Set_Race_Stats(YAML::Node config) {
    if (config && config["npc_conf"] && config["npc_conf"]["race"]) {
        Race::set_usualname(config, name);
        if (config["npc_conf"][name]["MaxSize"]) {
            max_size = config["npc_conf"][name]["MaxSize"].as<int>();
        }
        if (config["npc_conf"][name]["MaxAge"]) {
            max_age = config["npc_conf"][name]["MaxAge"].as<int>();
        }
    }
    else {
        throw std::runtime_error("YAML File Error");
    }
}

} // namespace DND_GM_Helper_N
} // namespace NPC_N
