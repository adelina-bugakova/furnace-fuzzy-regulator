#pragma once

#ifdef __cplusplus
#include <vector>

class Plot
{
public:
    std::vector<float> data;
    int n_cur = 0;
    float last_updated = 0;

    Plot();

    bool add_x(float x, float t);

    std::vector<std::vector<bool>> plot();
};

void print_to_oled(const Plot& plot, float cmd, float cur, float tim);
#endif
