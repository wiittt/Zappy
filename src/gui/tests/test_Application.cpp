#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../Application.hpp"

using namespace zappy::gui;

Test(Application, run_without_args) {
    int argc = 1;
    const char* argv[] = {"./zappy_gui"};
    
    // Redirect stderr to prevent error logs from polluting test output
    cr_redirect_stderr();
    int ret = Application::run(argc, (char**)argv);
    
    cr_assert_eq(ret, 84);
}

Test(Application, run_with_missing_port_value) {
    int argc = 2;
    const char* argv[] = {"./zappy_gui", "-p"};
    
    cr_redirect_stderr();
    int ret = Application::run(argc, (char**)argv);
    
    cr_assert_eq(ret, 84);
}

Test(Application, run_with_invalid_flag) {
    int argc = 3;
    const char* argv[] = {"./zappy_gui", "-x", "4242"};
    
    cr_redirect_stderr();
    int ret = Application::run(argc, (char**)argv);
    
    // Without '-p', it should fail and return 84
    cr_assert_eq(ret, 84);
}
