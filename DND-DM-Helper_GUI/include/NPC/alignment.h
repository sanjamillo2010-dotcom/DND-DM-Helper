#ifndef ALIGNMENT_H
#define ALIGNMENT_H

#include <string>

namespace DND_GM_Helper_N {
namespace NPC_N {

class Alignment {
public:
    std::string part1_of_alignment;
    std::string part2_of_alignment;
    int index;
    Alignment() = default;
    Alignment(const std::string& n1, const std::string& n2) : part1_of_alignment(n1), part2_of_alignment(n2) {}
};

} // namespace DND_GM_Helper_N
} // namespace NPC_N

#endif // ALIGNMENT_H
