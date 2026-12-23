#pragma once

#include <vector>


class Terms
{
public:
    int n = 0;
    std::vector <float> a, b, c;
    float min_val = 0;
    float max_val = 0;
};

float fuzzy_regulator(
    float err, float spd,
    Terms terms_err, Terms terms_spd,
    std::vector<std::vector<int>> rules,
    Terms terms_out);
