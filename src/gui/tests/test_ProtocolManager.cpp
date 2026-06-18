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
    
    // Vérifie que le vecteur a bien été redimensionné
    cr_assert_eq(state.map.size(), 200);
    
    // Vérifie l'attribution des coordonnées sur la première et une case aléatoire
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
    
    // Envoi des ressources sur la case (2, 3)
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
    
    // Tentative de modification d'une case en dehors de la map
    manager.processMessage("bct 10 10 1 1 1 1 1 1 1", state);
    
    cr_assert_eq(state.map[0].resources.food, 0);
}

Test(ProtocolManager, process_pnw_with_hash) {
    ProtocolManager manager;
    GameState state;
    
    // Test avec le format classique envoyé par le serveur (#id)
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
    
    // Test de résilience si le format arrive sans le '#'
    manager.processMessage("pnw 42 1 1 4 8 EAZY", state);
    
    cr_assert_eq(state.players.size(), 1);
    cr_assert_eq(state.players[42].id, 42);
    cr_assert_eq(state.players[42].x, 1);
    cr_assert_eq(state.players[42].y, 1);
    cr_assert_eq(state.players[42].orientation, 4);
    cr_assert_eq(state.players[42].level, 8);
    cr_assert_str_eq(state.players[42].teamName.c_str(), "EAZY");
}

Test(ProtocolManager, process_unknown_command) {
    ProtocolManager manager;
    GameState state;
    
    manager.processMessage("msz 5 5", state);
    
    // test crash si le message est inconnu, mais ne doit pas modifier l'état du jeu
    manager.processMessage("fakecmd 1 2 3", state);
    
    cr_assert_eq(state.mapWidth, 5);
}