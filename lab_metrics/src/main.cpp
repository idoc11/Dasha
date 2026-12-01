#include "Application.h"

int main() {
    Application app;
    int rc = 0;
    rc |= app.run({1.5, -2.0, 3.0}, 0);
    rc |= app.run({1.5, -2.0, 3.0}, 1);
    rc |= app.run({7.0}, 2);
    rc |= app.run({}, 0) == 2 ? 0 : 4;
    rc |= app.run({2e6}, 0) == 1 ? 0 : 8;
    return rc;
}
