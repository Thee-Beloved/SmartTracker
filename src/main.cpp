#include "tracker.h"

int main(int argc, char** argv) {
    // Use the current working directory to store data.
    // If you need to store data elsewhere, pass a path as first argument.
    std::filesystem::path dataRoot = (argc > 1) ? argv[1] : std::filesystem::current_path();

    smart::Tracker tracker(dataRoot / "smarttracker_data");
    tracker.run();

    return 0;
}
