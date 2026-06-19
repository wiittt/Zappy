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
    
    // Check vector resizing
    cr_assert_eq(state.map.size(), 200);
    
    // Check tile coordinates assignment
    cr_assert_eq(state.map[0].x, 0);
    cr_assert_eq(state.map[0].y, 0);
    
    int index = 5 * 10 + 3;
    cr_assert_eq(state.map[index].x, 3);
    cr_assert_eq(state.map[index].y, 5);
}

Test(ProtocolManager, process_bct_valid) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("msz 5 5", state);
    manager.processMessage("bct 2 3 10 9 8 7 6 5 4", state);
    
    int index = 3 * 5 + 2;
    cr_assert_eq(state.map[index].resources.food, 10);
    cr_assert_eq(state.map[index].resources.linemate, 9);
    cr_assert_eq(state.map[index].resources.deraumere, 8);
    cr_assert_eq(state.map[index].resources.sibur, 7);
    cr_assert_eq(state.map[index].resources.mendiane, 6);
    cr_assert_eq(state.map[index].resources.phiras, 5);
    cr_assert_eq(state.map[index].resources.thystame, 4);
}

Test(ProtocolManager, process_bct_out_of_bounds) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("msz 5 5", state);
    
    // Attempting to modify a tile outside the map should not crash
    manager.processMessage("bct 10 10 1 1 1 1 1 1 1", state);
    
    cr_assert_eq(state.map[0].resources.food, 0);
}

Test(ProtocolManager, process_pnw_with_hash) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #1 5 4 2 3 TeamBRUH", state);
    
    cr_assert_eq(state.players.size(), 1);
    cr_assert_eq(state.players[1].id, 1);
    cr_assert_eq(state.players[1].x, 5);
    cr_assert_eq(state.players[1].y, 4);
    cr_assert_eq(state.players[1].orientation, 2);
    cr_assert_eq(state.players[1].level, 3);
    cr_assert_str_eq(state.players[1].teamName.c_str(), "TeamBRUH");
}

Test(ProtocolManager, process_pnw_without_hash) {
    ProtocolManager manager;
    GameState state;
    
    // Resilience test if the server forgets the '#' character
    manager.processMessage("pnw 42 1 1 4 8 EAZY", state);
    
    cr_assert_eq(state.players.size(), 1);
    cr_assert_eq(state.players[42].id, 42);
}

Test(ProtocolManager, process_ppo_valid) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #5 2 2 1 1 TeamBRUH", state);
    manager.processMessage("ppo #5 3 2 2", state);
    
    // Player should have moved
    cr_assert_eq(state.players[5].x, 3);
    cr_assert_eq(state.players[5].y, 2);
    cr_assert_eq(state.players[5].orientation, 2);
}

Test(ProtocolManager, process_ppo_invalid_player) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #5 2 2 1 1 TeamBRUH", state);
    // Attempt to move a ghost player, should safely ignore
    manager.processMessage("ppo #999 5 5 4", state);
    
    // Original player must remain unaffected
    cr_assert_eq(state.players[5].x, 2);
    cr_assert_eq(state.players[5].y, 2);
}

Test(ProtocolManager, process_pdi_valid) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #3 0 0 1 1 TeamBRUH", state);
    cr_assert_eq(state.players.size(), 1);
    
    manager.processMessage("pdi #3", state);
    cr_assert_eq(state.players.size(), 0);
}

Test(ProtocolManager, process_pdi_invalid_player) {
    ProtocolManager manager;
    GameState state;
    
    // Killing a ghost player should not cause a segfault
    manager.processMessage("pdi #404", state);
    cr_assert_eq(state.players.size(), 0);
}

Test(ProtocolManager, process_unknown_command) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("msz 5 5", state);
    // Sending garbage should just print an error and continue safely
    manager.processMessage("fakecmd 1 2 3", state);
    
    cr_assert_eq(state.mapWidth, 5);
}

Test(ProtocolManager, process_empty_message) {
    ProtocolManager manager;
    GameState state;
    
    // Should not crash on empty strings or spaces
    manager.processMessage("", state);
    manager.processMessage("    ", state);
    
    cr_assert_eq(state.mapWidth, 0);
}
