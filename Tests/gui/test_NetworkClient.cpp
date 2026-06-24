#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../../src/gui/network/NetworkClient.hpp"

using namespace zappy::gui::network;

Test(NetworkClient, default_constructor) {
    NetworkClient client;
    cr_assert_eq(client.isConnected(), false);
}

Test(NetworkClient, connect_invalid_host) {
    NetworkClient client;
    try {
        client.connect("invalid_host_name_which_does_not_exist", 8080);
        cr_assert(false, "Should have thrown an exception");
    } catch (const std::exception& e) {
        cr_assert_str_eq(e.what(), "Host resolution failed");
    }
}

Test(NetworkClient, disconnect_safety) {
    NetworkClient client;
    
    // Disconnecting an already disconnected client should be safe
    client.disconnect();
    cr_assert_eq(client.isConnected(), false);
}

Test(NetworkClient, update_when_disconnected) {
    NetworkClient client;
    
    // Updating without a connection should exit early without throwing
    client.update();
    cr_assert_eq(client.isConnected(), false);
}

Test(NetworkClient, send_and_extract_empty) {
    NetworkClient client;
    
    // Sending data when disconnected shouldn't crash
    client.send("Test message");
    
    auto msg = client.extractMessage();
    cr_assert(msg == std::nullopt);
}

Test(NetworkClient, request_initial_data_safety) {
    NetworkClient client;
    
    // Queueing the boot sequence shouldn't crash
    client.requestInitialData();
    
    // Updating without connection should cleanly discard or retain the queue without faults
    client.update();
    cr_assert_eq(client.isConnected(), false);
}
