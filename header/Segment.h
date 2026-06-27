#pragma once
#include <string>

class Segment {
protected:
    std::string type;
    int adress;
    static int segment_count;
public:
    Segment(const std::string& type);
    virtual ~Segment() = default;
};