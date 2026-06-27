#include "../header/Segment.h"

int Segment::segment_count = 0;
Segment::Segment(const std::string& type) : type(type), adress(segment_count++) {};