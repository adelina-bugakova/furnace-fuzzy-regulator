#include "fuzzy_regulator.h"

#include <algorithm>


float membership_fnc(float x, float a, float b, float c, bool S_left, bool S_right)
{
    if (x <= a && S_left)
        return 1;
    else if (a < x && x < b)
        return (x - a) / (b - a);
    else if (x == b)
        return 1;
    else if (b < x && x < c)
        return (c - x) / (c - b);
    else if (c <= x && S_right)
        return 1;
    else
        return 0;
}

std::vector <float> fuzzyfication(float x, Terms& terms)
{
    std::vector <float> out = std::vector<float>(terms.n);
    out[0] = membership_fnc(x, terms.a[0], terms.b[0], terms.c[0], 1, 0);
    for (int i = 1; i < terms.n - 1; ++i)
        out[i] = membership_fnc(x, terms.a[i], terms.b[i], terms.c[i], 0, 0);
    out[terms.n - 1] = membership_fnc(x, terms.a[terms.n - 1], terms.b[terms.n - 1], terms.c[terms.n - 1], 0, 1);;
    return out;
}

float defuzzyfication(std::vector<float>& vals, Terms& terms, int n)
{
    std::vector <float> x = std::vector<float>(n);
    for (int i = 0; i < n; ++i)
        x[i] = terms.min_val + i * (terms.max_val - terms.min_val) / n;
    x[0] = terms.min_val;
    x[n - 1] = terms.max_val;

    std::vector <float> defuzzified = std::vector<float>(n);

    for (int i = 0; i < n; ++i)
    {
        float acc_max = std::min(vals[0], membership_fnc(x[i], terms.a[0], terms.b[0], terms.c[0], 1, 0));
        for (int j = 1; j < terms.n - 1; ++j)
            acc_max = std::max(acc_max, std::min(vals[j], membership_fnc(x[i], terms.a[j], terms.b[j], terms.c[j], 0, 0)));
        acc_max = std::max(acc_max, std::min(vals[terms.n - 1], membership_fnc(x[i], terms.a[terms.n - 1], terms.b[terms.n - 1], terms.c[terms.n - 1], 0, 1)));
        defuzzified[i] = acc_max;
    }

    float num_sum = 0, den_sum = 0;
    for (int i = 0; i < n; ++i)
    {
        num_sum += x[i] * defuzzified[i];
        den_sum += defuzzified[i];
    }

    return num_sum / den_sum;
}

float fuzzy_regulator(
    float err, float spd, 
    Terms terms_err, Terms terms_spd, 
    std::vector<std::vector<int>> rules,
    Terms terms_out)
{
    std::vector <float> err_fuzz = fuzzyfication(err, terms_err);
    std::vector <float> spd_fuzz = fuzzyfication(spd, terms_spd);

    std::vector <float> out_fuzz = std::vector<float>(terms_out.n, 0);
    for (int i = 0; i < terms_err.n; ++i)
        for (int j = 0; j < terms_spd.n; ++j)
            out_fuzz[rules[i][j]] = std::max(out_fuzz[rules[i][j]], err_fuzz[i] * spd_fuzz[j]);

    return defuzzyfication(out_fuzz, terms_out, 100);
}