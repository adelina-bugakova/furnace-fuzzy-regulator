#pragma once

#ifdef __cplusplus
#include <vector>


struct Furnace_params 
{
    float T_0;              
    float k_0;
    float T_m;
    float k_m;
    float T_d;
    float k_d;

    float theta_dot_min;
    float theta_dot_max;
    float u_e_max;
    float mu_dot_max;
    float mu_min;
    float mu_max;
    float u_m_max;
};


std::vector<float> ODE_furnace(
    float t, float u,
    std::vector<float>& x,
    Furnace_params p);

#endif
