#include "database.h"
#include "sodium/core.h"
#include "ui.h"
#include <print>
#include <sodium.h>

int main(int argc, char **argv) {
    UI ui = UI();
    if (sodium_init() < 0) {
        return 1;
    }
    return ui.run(argc, argv);
}
