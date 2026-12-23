#include "furnace.h"
#include "solver.h"
#include "fuzzy_regulator.h"

#include <fstream>

using namespace std;

//float u(float t)
//{
//    if (t < 1)
//        return 0;
//    else if (t < 150)
//        return 400;
//    else
//        return 100;
//}

int main()
{
    Furnace_params p;
    p.T_0 = 2;
    p.k_0 = 5;
    p.T_m = 0.01;
    p.k_m = 20;
    p.T_d = 0.05;
    p.k_d = 0.10;
    p.theta_dot_min = -5;
    p.theta_dot_max = 10;
    p.u_e_max = 12;
    p.mu_dot_max = 30;
    p.mu_min = 0;
    p.mu_max = 100;
    p.u_m_max = 1;

    vector<pair<float, float>> limits = vector<pair<float, float>>(4);
    limits[0].first = -1e6;             limits[0].second = 1e6;
    limits[1].first = -p.u_e_max;       limits[1].second = p.u_e_max;
    limits[2].first = p.mu_min;         limits[2].second = p.mu_max;
    limits[3].first = -p.mu_dot_max;    limits[3].second = p.mu_dot_max;

    Terms terms_err, terms_spd, terms_out;
    // 1. ОШИБКА (Error):
    // Формат: NB, N, Z, P, PB
    terms_err.n = 5;
    terms_err.a = { -400, -400, -70, -20, 130 };
    terms_err.b = { -400, -70, -15, 40, 400 };
    terms_err.c = { -150, -20, 30, 400, 400 };

    // 2. СКОРОСТЬ (Speed): 
    terms_spd.n = 5;
    terms_spd.a = { -15, -15, -8, 0, 8 };
    terms_spd.b = { -15, -8, 0, 8, 15 };
    terms_spd.c = { -8, 0, 8, 15, 15 };

    // 3. ВЫХОД (Output): 
    terms_out.n = 5;
    terms_out.min_val = -1.0f;
    terms_out.max_val = 1.0f;
    terms_out.a = { -1.1, -1.0, -0.7, 0.0, 0.8 };
    terms_out.b = { -1.0, -0.8, -0.6, 0.6, 1.0 };
    terms_out.c = { -0.9, -0.7, 0.8, 1.0, 1.1 };

    vector<vector<int>> rules = {
        {0, 0, 1, 1, 2}, // err = NB
        {0, 1, 2, 3, 3}, // err = N
        {1, 2, 2, 3, 4}, // err = Z 
        {2, 3, 3, 4, 4}, // err = P
        {4, 4, 4, 4, 4}  // err = PB
    };

    auto reg = [terms_err, terms_spd, rules, terms_out](float err, float spd)
        {
            return fuzzy_regulator(err, spd, terms_err, terms_spd, rules, terms_out);
        };

    auto ODEfnc = [p](float t, float u, std::vector<float> x)
        {
            return ODE_furnace(t, u, x, p);
        };

    float a = 0, b = 10000;
    int n = b / 0.01;

    vector<float> x0 = { 0, 0, 0, 0 };
    State_variables ans = RK4fixed(a, b, n, x0, ODEfnc, limits, reg);

    /*ofstream out;
    out.open("output.txt");

    for (int i = 0; i < n; ++i)
        out << ans.t[i] << ' ' << ans[1][i] << ' ' << ans[3][i] << ' ' << ans[2][i] << ' ' << ans[0][i] << endl;*/
}