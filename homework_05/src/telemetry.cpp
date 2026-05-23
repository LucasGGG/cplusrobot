#include "telemetry.hpp"
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>


const int EXPECTED_FIELD_COUNT = 7;
const int MAX_LINE_LENGTH = 256;

int split_line(char line[], char* fields[], int max_fields) {
    int count = 0;
    char* cursor = line;

    while (*cursor != '\0' && count < max_fields) {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\n' || *cursor == '\r') {
            *cursor = '\0';
            ++cursor;
        }

        if (*cursor == '\0') {
            break;
        }

        fields[count] = cursor;
        ++count;

        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' && *cursor != '\n' &&
               *cursor != '\r') {
            ++cursor;
        }
    }

    return count;
}

long parse_long(const char* text) {
    char* end = nullptr;
    errno = 0;
    const long value = std::strtol(text, &end, 10);

    if (end == text || *end != '\0') {
        throw std::runtime_error(std::string("not a valid integer: '") + text + "'");
    }

    return value;
}

int parse_int(const char* text) {
    return static_cast<int>(parse_long(text));
}

double parse_double(const char* text) {
    char* end = nullptr;
    const double value = std::strtod(text, &end);

    if (end == text || *end != '\0') {
        throw std::runtime_error(std::string("not a valid number: '") + text + "'");
    }

    return value;
}


Frame parse_frame(char line[], int line_number) {
    char* fields[EXPECTED_FIELD_COUNT + 1] = {};
    const int field_count = split_line(line, fields, EXPECTED_FIELD_COUNT + 1);

    if (field_count != EXPECTED_FIELD_COUNT) {
        std::ostringstream msg;
        msg << "invalid frame at line " << line_number << ": expected " << EXPECTED_FIELD_COUNT << " fields, got " << field_count;
        throw std::runtime_error(msg.str());
    }

    Frame frame{};
    try {
        frame.timestamp_ms = parse_long(fields[0]);
        frame.seq = parse_int(fields[1]);
        frame.voltage_v = parse_double(fields[2]);
        frame.current_a = parse_double(fields[3]);
        frame.temperature_c = parse_double(fields[4]);
        frame.gps_fix = parse_int(fields[5]);
        frame.satellites = parse_int(fields[6]);
    } catch (const std::runtime_error& e) {
        std::ostringstream msg;
        msg << "invalid frame at line " << line_number << ": " << e.what();
        throw std::runtime_error(msg.str());
    }

    auto fail = [&](const std::string& detail) {
        std::ostringstream msg;
        msg << "invalid frame at line " << line_number << ": " << detail;
        throw std::runtime_error(msg.str());
    };

    if (!(frame.voltage_v > 0.0)) {
        std::ostringstream d; d << "voltage_v must be > 0, got " << frame.voltage_v;
        fail(d.str());
    }
    if (frame.temperature_c < -40.0 || frame.temperature_c > 120.0) {
        std::ostringstream d; d << "temperature_c out of [-40, 120], got " << frame.temperature_c;
        fail(d.str());
    }
    if (frame.gps_fix != 0 && frame.gps_fix != 1) {
        std::ostringstream d; d << "gps_fix must be 0 or 1, got " << frame.gps_fix;
        fail(d.str());
    }
    if (frame.satellites < 0) {
        std::ostringstream d; d << "satellites must be >= 0, got " << frame.satellites;
        fail(d.str());
    }

    return frame;
}

double compute_frame_rate_hz(const Frame frames[], int frame_count) {
    if (frame_count < 2) {
        return 0.0;
    }
    const long elapsed_ms = frames[frame_count - 1].timestamp_ms - frames[0].timestamp_ms;
    if (elapsed_ms <= 0) {
        return 0.0;
    }
    return static_cast<double>(frame_count - 1) * 1000.0 / static_cast<double>(elapsed_ms);
}

int read_frames(const char* path, Frame frames[], int max_frames) {
    std::ifstream input{path};
    if (!input) {
        throw std::runtime_error(std::string("failed to open input file: ") + path);
    }

    int frame_count = 0;
    int line_number = 0;
    char line[MAX_LINE_LENGTH];

    while (input.getline(line, MAX_LINE_LENGTH)) {
        ++line_number;
        if (line[0] == '\0') {
            continue;
        }

        if (frame_count >= max_frames) {
            std::ostringstream msg;
            msg << "too many frames (max " << max_frames << ")";
            throw std::runtime_error(msg.str());
        }

        Frame frame = parse_frame(line, line_number);

        if (frame_count > 0) {
            const Frame& prev = frames[frame_count - 1];
            if (frame.timestamp_ms <= prev.timestamp_ms) {
                std::ostringstream msg;
                msg << "non-increasing timestamp at line " << line_number << ": " << frame.timestamp_ms << " <= " << prev.timestamp_ms;
                throw std::runtime_error(msg.str());
            }
            if (frame.seq != prev.seq + 1) {
                std::ostringstream msg;
                msg << "non-sequential seq at line " << line_number << ": expected " << (prev.seq + 1) << ", got " << frame.seq;
                throw std::runtime_error(msg.str());
            }
        }

        frames[frame_count] = frame;
        ++frame_count;
    }

    return frame_count;
}

Summary summarize(const Frame frames[], int frame_count) {
    if (frame_count == 0) {
        throw std::runtime_error("empty telemetry log: no frames to summarize");
    }

    Summary summary{};
    summary.frames_total = frame_count;
    summary.frames_valid = frame_count;
    summary.voltage_min = frames[0].voltage_v;
    summary.voltage_max = frames[0].voltage_v;
    summary.low_voltage_frames = 0;

    double temperature_sum = 0.0;

    for (int i = 0; i < frame_count; ++i) {
        if (frames[i].voltage_v < summary.voltage_min) {
            summary.voltage_min = frames[i].voltage_v;
        }
        if (frames[i].voltage_v > summary.voltage_max) {
            summary.voltage_max = frames[i].voltage_v;
        }
        temperature_sum += frames[i].temperature_c;
        if (frames[i].voltage_v < 22.0) {
            ++summary.low_voltage_frames;
        }
    }

    summary.temperature_avg = temperature_sum / static_cast<double>(frame_count);
    summary.frame_rate_hz = compute_frame_rate_hz(frames, frame_count);
    return summary;
}

void print_summary(const Summary& summary) {
    std::cout << "frames_total " << summary.frames_total << '\n';
    std::cout << "frames_valid " << summary.frames_valid << '\n';
    std::cout << "voltage_min " << summary.voltage_min << '\n';
    std::cout << "voltage_max " << summary.voltage_max << '\n';
    std::cout << "temperature_avg " << summary.temperature_avg << '\n';
    std::cout << "low_voltage_frames " << summary.low_voltage_frames << '\n';
    std::cout << "frame_rate_hz " << summary.frame_rate_hz << '\n';
}
