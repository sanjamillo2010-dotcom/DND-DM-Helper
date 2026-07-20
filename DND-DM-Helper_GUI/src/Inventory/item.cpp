#include "../include/Inventory/item.h"

namespace DND_GM_Helper_N {
namespace Inventory_N {

Item::Item(std::string iName , std::string idescription , int iprice , int iweigh):
    name(iName),
    description(idescription),
    price(iprice),
    weigh(iweigh)
    {}

} // namespace Inventory_N
} // namespace DND_GM_Helper_N
