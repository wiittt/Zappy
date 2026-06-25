#include <criterion/criterion.h>
#include <algorithm>
#include "../../src/gui/protocol/ProtocolManager.hpp"

using namespace zappy::gui::protocol;
using namespace zappy::gui::data;

Test(ProtocolManager, process_msz) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("msz 10 20", state);
    
    cr_assert_eq(state.mapWidth, 10);
    cr_assert_eq(state.mapHeight, 20);
    
    cr_assert_eq(state.map.size(), 200);
    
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
    
    manager.processMessage("pnw 42 1 1 4 8 EAZY", state);
    
    cr_assert_eq(state.players.size(), 1);
    cr_assert_eq(state.players[42].id, 42);
}

Test(ProtocolManager, process_ppo_valid) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #5 2 2 1 1 TeamBRUH", state);
    manager.processMessage("ppo #5 3 2 2", state);
    
    cr_assert_eq(state.players[5].x, 3);
    cr_assert_eq(state.players[5].y, 2);
    cr_assert_eq(state.players[5].orientation, 2);
}

Test(ProtocolManager, process_ppo_invalid_player) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #5 2 2 1 1 TeamBRUH", state);
    manager.processMessage("ppo #999 5 5 4", state);
    
    cr_assert_eq(state.players[5].x, 2);
    cr_assert_eq(state.players[5].y, 2);
}

Test(ProtocolManager, process_pdi_valid) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #3 0 0 1 1 TeamBRUH", state);
    cr_assert_eq(state.players.size(), 1);
    
    state.selectedPlayerId = 3;
    
    manager.processMessage("pdi #3", state);
    
    cr_assert_eq(state.players.size(), 0);
    cr_assert_eq(state.serverMessages.size(), 1);
    cr_assert_str_eq(state.serverMessages.back().c_str(), "Player #3 died.");
}

Test(ProtocolManager, process_tna) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("tna TeamA", state);
    manager.processMessage("tna TeamB", state);
    
    cr_assert_eq(state.teamNames.size(), 2);
    cr_assert_str_eq(state.teamNames[0].c_str(), "TeamA");
    cr_assert_str_eq(state.teamNames[1].c_str(), "TeamB");
}

Test(ProtocolManager, process_plv_and_pin) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #1 0 0 1 1 Team", state);
    
    manager.processMessage("plv #1 5", state);
    cr_assert_eq(state.players[1].level, 5);
    
    manager.processMessage("pin #1 0 0 10 9 8 7 6 5 4", state);
    cr_assert_eq(state.players[1].inventory.food, 10);
    cr_assert_eq(state.players[1].inventory.linemate, 9);
    cr_assert_eq(state.players[1].inventory.thystame, 4);
}

Test(ProtocolManager, process_eggs) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("enw #10 #1 5 5", state);
    cr_assert_eq(state.eggs.size(), 1);
    cr_assert_eq(state.eggs[10].id, 10);
    cr_assert_eq(state.eggs[10].playerId, 1);
    cr_assert_eq(state.eggs[10].x, 5);
    
    manager.processMessage("eht #10", state);
    cr_assert_eq(state.serverMessages.size(), 1);
    cr_assert_str_eq(state.serverMessages.back().c_str(), "Egg #10 hatched");
    
    manager.processMessage("ebo #10", state);
    cr_assert_eq(state.eggs.size(), 0);
    
    manager.processMessage("enw #11 #1 6 6", state);
    manager.processMessage("edi #11", state);
    cr_assert_eq(state.eggs.size(), 0);
}

Test(ProtocolManager, process_time_and_seg) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("sgt 150", state);
    cr_assert_eq(state.timeUnit, 150);
    
    manager.processMessage("sst 200", state);
    cr_assert_eq(state.timeUnit, 200);
    
    manager.processMessage("seg TeamBRUH", state);
    cr_assert_str_eq(state.winningTeam.c_str(), "TeamBRUH");
}

Test(ProtocolManager, process_event_logs) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("smg Hello World", state);
    manager.processMessage("pex #1", state);
    manager.processMessage("pbc #1 message text", state);
    manager.processMessage("pfk #1", state);
    manager.processMessage("suc", state);
    manager.processMessage("sbp", state);
    
    cr_assert_eq(state.serverMessages.size(), 6);
    cr_assert_str_eq(state.serverMessages[0].c_str(), "Hello World");
    cr_assert_str_eq(state.serverMessages[1].c_str(), "Player #1 expelled neighbours");
    cr_assert_str_eq(state.serverMessages[2].c_str(), "Player #1 broadcasted: message text");
    cr_assert_str_eq(state.serverMessages[3].c_str(), "Player #1 is laying an egg");
    cr_assert_str_eq(state.serverMessages[4].c_str(), "Unknown command");
    cr_assert_str_eq(state.serverMessages[5].c_str(), "Command parameter");
}

Test(ProtocolManager, process_pgt_pdr_local_simulation) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("msz 10 10", state);
    manager.processMessage("bct 5 5 10 0 0 0 0 0 0", state);
    manager.processMessage("pnw #1 5 5 1 1 Team", state);
    
    int index = 5 * 10 + 5;
    
    manager.processMessage("pgt #1 0", state);
    cr_assert_eq(state.map[index].resources.food, 9);
    cr_assert_eq(state.players[1].inventory.food, 1);
    
    manager.processMessage("pdr #1 0", state);
    cr_assert_eq(state.map[index].resources.food, 10);
    cr_assert_eq(state.players[1].inventory.food, 0);
}

Test(ProtocolManager, process_incantation) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #1 5 5 1 1 Team", state);
    manager.processMessage("pnw #2 5 5 1 1 Team", state);
    
    manager.processMessage("pic 5 5 2 #1 #2", state);
    
    manager.processMessage("pie 5 5 1", state);
    
    cr_assert_eq(state.players[1].isIncanting, false);
    cr_assert_eq(state.players[2].isIncanting, false);
    
    cr_assert_eq(state.pendingPlvRequests.size(), 2);
    
    bool hasPlayer1 = std::find(state.pendingPlvRequests.begin(), state.pendingPlvRequests.end(), 1) != state.pendingPlvRequests.end();
    bool hasPlayer2 = std::find(state.pendingPlvRequests.begin(), state.pendingPlvRequests.end(), 2) != state.pendingPlvRequests.end();
    
    cr_assert(hasPlayer1);
    cr_assert(hasPlayer2);
}

Test(ProtocolManager, process_extractId_robustness) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #INVALID 5 5 1 1 Team", state);
    cr_assert_eq(state.players.size(), 0);
    
    manager.processMessage("ppo #BAD_ID 5 5 1", state);
    manager.processMessage("pdi #NOPLAYER", state);
    manager.processMessage("plv #??? 5", state);
    manager.processMessage("pin #A 5 5 0 0 0 0 0 0 0", state);
    manager.processMessage("enw #BAD_EGG #BAD_PLAYER 5 5", state);
    manager.processMessage("ebo #E", state);
    manager.processMessage("edi #E", state);
    
    cr_assert_eq(state.players.size(), 0);
    cr_assert_eq(state.eggs.size(), 0);
}

Test(ProtocolManager, process_unknown_command) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("msz 5 5", state);
    manager.processMessage("fakecmd 1 2 3", state);
    
    cr_assert_eq(state.mapWidth, 5);
}

Test(ProtocolManager, process_empty_message) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("", state);
    manager.processMessage("    ", state);
    
    cr_assert_eq(state.mapWidth, 0);
}

Test(ProtocolManager, process_eht_isolated) {
    ProtocolManager manager;
    GameState state;
    
    // spawn oeuf éclot
    manager.processMessage("enw #42 #1 5 5", state);
    manager.processMessage("eht #42", state);
    
    // On vérifie le message comme quoi l'oeuf a éclot dans l'event log
    cr_assert_eq(state.serverMessages.size(), 1);
    cr_assert_str_eq(state.serverMessages.back().c_str(), "Egg #42 hatched");
}

Test(ProtocolManager, process_pie_queue_logic) {
    ProtocolManager manager;
    GameState state;
    
    // On place 3 joueurs sur la meme case
    manager.processMessage("pnw #1 2 2 1 1 TeamA", state);
    manager.processMessage("pnw #2 2 2 1 1 TeamA", state);
    manager.processMessage("pnw #3 2 2 1 1 TeamA", state);
    
    // on les fait incanter
    manager.processMessage("pic 2 2 1 #1 #2 #3", state);
    cr_assert_eq(state.players[1].isIncanting, true);
    cr_assert_eq(state.players[2].isIncanting, true);
    cr_assert_eq(state.players[3].isIncanting, true);
    
    manager.processMessage("pie 2 2 1", state);
    
    // ils doivent s'arrêter d'incanter et le gui doit envoyer plv pour check leur niveau
    cr_assert_eq(state.players[1].isIncanting, false);
    cr_assert_eq(state.players[2].isIncanting, false);
    cr_assert_eq(state.players[3].isIncanting, false);
    
    // on check la file d'attente pour les plv
    cr_assert_eq(state.pendingPlvRequests.size(), 3);
}

Test(ProtocolManager, process_pbc_broadcast_vfx_event) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("pnw #1 5 5 1 1 TeamA", state);
    
    // Le joueur 1 envoie un message
    manager.processMessage("pbc #1 SPAM TEST", state);
    
    // on verifie qu'on envoie la bonne struct pour le broadcast visuel
    cr_assert_eq(state.broadcasts.size(), 1);
    cr_assert_eq(state.broadcasts[0].playerId, 1);
    cr_assert_str_eq(state.broadcasts[0].message.c_str(), "SPAM TEST");
    cr_assert_eq(state.broadcasts[0].lifetime, 0.0f);
}

Test(ProtocolManager, process_pgt_pdr_robustness) {
    ProtocolManager manager;
    GameState state;
    
    // carte vide sans ressources
    manager.processMessage("msz 2 2", state);
    manager.processMessage("pnw #1 0 0 1 1 Team", state);
    
    // Le joueur tente de ramasser de la nourriture qui n'existe pas
    manager.processMessage("pgt #1 0", state);
    
    // L'inventaire ne doit pas changer
    cr_assert_eq(state.players[1].inventory.food, 0);
    
    // Le joueur tente de jeter de la nourriture qu'il n'a pas
    manager.processMessage("pdr #1 0", state);
    
    // Les ressources de la tile ne doivent pas augmenter
    cr_assert_eq(state.map[0].resources.food, 0);
}
