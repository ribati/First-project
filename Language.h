#pragma once

namespace ui {
inline bool english = false;

inline const char* message(const char* french, const char* translated) {
    return english ? translated : french;
}
}
