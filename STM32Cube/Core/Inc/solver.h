#pragma once

#ifdef __cplusplus
#include <vector>
#include <functional>


class State_variables
{
public:
    int n;
    int n_var;
    std::vector <float> t;
    std::vector <std::vector <float>> x;

    State_variables(float a, float b, int n, std::vector<float>& x0);
    void write(int j, std::vector <float>& x_cur);
    const std::vector <float>& operator[](int i) const;
};
#endif
