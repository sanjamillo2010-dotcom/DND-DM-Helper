
#include <gmock/gmock-matchers.h>
#include <gtest/gtest.h>

#include "../include/Encounter/encounter.h"
#include "../include/Encounter/natural_attack.h"

using namespace testing;

TEST(encounter, encounter_add_attack)
{
    DND_GM_Helper_N::Encounter_N::Encounter test_encounter;
    DND_GM_Helper_N::Inventory_N::Damage_Dice test_damage;
    test_damage.Set_Damage_Dice(2,4);
    test_encounter.add_attack(DND_GM_Helper_N::Encounter_N::Natural_Attack("bite" , test_damage , "bleading damage"));
    EXPECT_EQ(1 , test_encounter.attacks.size());
    EXPECT_EQ(2 , test_encounter.attacks[0].damage.num_of_dice);
}
