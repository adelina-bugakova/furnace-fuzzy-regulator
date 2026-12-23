#pragma once

#ifdef __cplusplus
#include <vector>


class Terms
{
public:
    int n;
    std::vector <float> a, b, c;
    float min_val = 0;
    float max_val = 0;
};

float membership_fnc(float x, float a, float b, float c, bool S_left, bool S_right);

std::vector <float> fuzzyfication(float x, Terms terms);

float defuzzyfication(std::vector<float> vals, Terms terms, int n);

float fuzzy_regulator(
    float err, float spd,
    Terms terms_err, Terms terms_spd,
    std::vector<std::vector<int>> rules, Terms terms_out);
#endif
