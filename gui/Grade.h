#pragma once

namespace campus {
struct Grade {
    const char* letter;
    const char* points;
};

// The caller supplies a score between 0 and 100.
inline Grade gradeFor(int score) {
    if (score >= 90) return {"A+", "4.3"};
    if (score >= 85) return {"A",  "4.0"};
    if (score >= 80) return {"A-", "3.7"};
    if (score >= 77) return {"B+", "3.3"};
    if (score >= 73) return {"B",  "3.0"};
    if (score >= 70) return {"B-", "2.7"};
    if (score >= 67) return {"C+", "2.3"};
    if (score >= 63) return {"C",  "2.0"};
    if (score >= 60) return {"C-", "1.7"};
    if (score >= 50) return {"D",  "1.0"};
    if (score >= 1)  return {"E",  "0"};
    return {"X", "0"};
}
} // namespace campus
