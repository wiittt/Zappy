#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../network/NetworkClient.hpp"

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

Test(NetworkClient, send_and_extract_empty) {
    NetworkClient client;
    auto msg = client.extractMessage();
    cr_assert(msg == std::nullopt);
}
