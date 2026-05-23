#include "telemetry.hpp"

#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: telemetry_check <input_path>\n";
        return 1;
    }

    Frame frames[MAX_TELEMETRY_FRAMES];

    try {
        const int frame_count = read_frames(argv[1], frames, MAX_TELEMETRY_FRAMES);
        const Summary summary = summarize(frames, frame_count);
        print_summary(summary);
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
