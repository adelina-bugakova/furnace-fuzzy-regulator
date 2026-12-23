#include "furnace.h"

#include <algorithm>

std::vector<float> ODE_furnace(
    float t, float u,
    std::vector<float>& x,
    Furnace_params p)
{
    std::vector <float> dxdt = std::vector<float>(x.size());

    dxdt[0] = -1 / p.T_0 * x[0] + p.k_0 / p.T_0 * x[2];    // theta
    dxdt[0] = std::max(dxdt[0], p.theta_dot_min);
    dxdt[0] = std::min(dxdt[0], p.theta_dot_max);

    dxdt[1] = -1 / p.T_m * x[1] + p.k_m / p.T_m * u;       // u_e
    dxdt[1] = std::max(dxdt[1], -p.u_e_max);
    dxdt[1] = std::min(dxdt[1], p.u_e_max);

    dxdt[2] = x[3];                                        // mu

    dxdt[3] = p.k_d / p.T_d * x[1] - 1 / p.T_d * x[3];     // mu'

    return dxdt;
}
