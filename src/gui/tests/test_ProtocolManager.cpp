#include <criterion/criterion.h>
#include "../protocol/ProtocolManager.hpp"

using namespace zappy::gui::protocol;
using namespace zappy::gui::data;

Test(ProtocolManager, process_msz) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("msz 10 20", state);
    
    cr_assert_eq(state.mapWidth, 10);
    cr_assert_eq(state.mapHeight, 20);
}
