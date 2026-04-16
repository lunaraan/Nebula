#include "Commands.h"
#include "Nebula.h"

int main() {
    Nebula::NebulaApp app;
    Nebula::Commands::Init(&app);
    app.Start();
}
