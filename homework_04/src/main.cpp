#include <iostream>
#include <cmath>
#include <fstream>

int main(int argc, char** argv) {
    // The program expects exactly one argument: a path to telemetry samples.
    if (argc != 2) {
        std::cerr << "usage: ugv_odometry <input_path>\n";
        return 1;
    }
    
    std::ifstream input_file(argv[1]);
    if (!input_file.is_open()) {
        std::cerr << "error: could not open file " << argv[1] << "\n";
        return 1;
    }

    const long ticks_per_revolution = 1024;
    const double wheel_radius_m = 0.3;
    const double wheelbase_m = 1.0;
    const double distance_per_tick = 2.0 * M_PI * wheel_radius_m / ticks_per_revolution;

    double x = 0.0, y = 0.0, theta = 0.0;

    long timestamp_ms, fl_ticks, fr_ticks, bl_ticks, br_ticks;
    if (!(input_file >> timestamp_ms >> fl_ticks >> fr_ticks >> bl_ticks >> br_ticks)) {
        std::cerr << "error: empty file or invalid format\n";
        return 1;
    }

    long local_fl_ticks = fl_ticks; 
    long local_fr_ticks = fr_ticks; 
    long local_bl_ticks = bl_ticks;
    long local_br_ticks = br_ticks;

    while (input_file >> timestamp_ms >> fl_ticks >> fr_ticks >> bl_ticks >> br_ticks) {
        long d_fl = fl_ticks - local_fl_ticks;
        long d_fr = fr_ticks - local_fr_ticks;
        long d_bl = bl_ticks - local_bl_ticks;
        long d_br = br_ticks - local_br_ticks;

        double d_left = (d_fl + d_bl) / 2.0;
        double d_right = (d_fr + d_br) / 2.0;

        double dL = d_left * distance_per_tick;
        double dR = d_right * distance_per_tick;

        double d = (dL + dR) / 2.0;
        double d_theta = (dR - dL) / wheelbase_m;

        x += d * std::cos(theta + d_theta / 2.0);
        y += d * std::sin(theta + d_theta / 2.0);
        theta += d_theta;

        std::cout << timestamp_ms << " " << x << " " << y << " " << theta << "\n";

        local_fl_ticks = fl_ticks;
        local_fr_ticks = fr_ticks;
        local_bl_ticks = bl_ticks;
        local_br_ticks = br_ticks;
    }

    return 0;
}