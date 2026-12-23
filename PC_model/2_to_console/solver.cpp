#include "solver.h"
#include "printer.h"

#include <algorithm>
#include <conio.h>


State_variables::State_variables(float a, float b, int n, std::vector<float>& x0)
    : n(n),
    n_var(x0.size()),
    t(std::vector <float>(n, 0)),
    x(std::vector <std::vector<float>>(n_var, std::vector<float>(n, 0)))
{
    for (int i = 0; i < n; ++i)
        this->t[i] = a + i * (b - a) / n;
    t[0] = a;
    t[n - 1] = b;
    for (int i = 0; i < n_var; ++i)
        this->x[i][0] = x0[i];
}

void State_variables::write(int j, std::vector <float>& x_cur)
{
    for (int i = 0; i < this->n_var; ++i)
        this->x[i][j] = x_cur[i];
}

const std::vector <float>& State_variables::operator[](int i) const
{
    return this->x[i];
}


State_variables RK4fixed(
    float a, float b, int n,
    //float(&u)(float),
    std::vector<float>& x0,
    std::function<std::vector<float>(float, float, std::vector<float>)> ODEfnc,
    std::vector<std::pair<float, float>>& limits,
    std::function<float(float, float)> regulator)
{
    int n_var = x0.size();
    State_variables x = State_variables(a, b, n, x0);
    std::vector<float> x_cur = x0;
    float h = (b - a) / n;
    float dx0_cur = 0;
    float u = 150;

    Plot plt = Plot();

    for (int i = 1; i < n; ++i)
    {
        if (_kbhit())
        {
            char c = _getch();
            if (c == 's' && u >= 50)
                u -= 50;
            else if (c == 'w' && u <= 450)
                u += 50;
        }

        float t_cur = x.t[i - 1];
        float u_ctrl = regulator(u - x_cur[0], dx0_cur);

        // k1
        std::vector<float> k1 = ODEfnc(t_cur, u_ctrl, x_cur);

        // k2
        float t2 = t_cur + h / 2;
        std::vector<float> x2 = std::vector<float>(n_var, 0);
        for (int j = 0; j < n_var; ++j)
            x2[j] = x_cur[j] + (h / 2) * k1[j];
        std::vector<float> k2 = ODEfnc(t2, u_ctrl, x2);

        // k3
        std::vector<float> x3 = std::vector<float>(n_var, 0);
        for (int j = 0; j < n_var; ++j)
            x3[j] = x_cur[j] + (h / 2) * k2[j];
        std::vector<float> k3 = ODEfnc(t2, u_ctrl, x3);

        // k4
        float t4 = t_cur + h;
        std::vector<float> x4 = std::vector<float>(n_var, 0);
        for (int j = 0; j < n_var; ++j)
            x4[j] = x_cur[j] + h * k3[j];
        std::vector<float> k4 = ODEfnc(t4, u_ctrl, x4);

        // Update + clamp state variables
        for (int j = 0; j < n_var; ++j)
        {
            float x_next = x_cur[j] + (h / 6) * (k1[j] + 2 * k2[j] + 2 * k3[j] + k4[j]);
            x_next = std::max(x_next, limits[j].first);
            x_next = std::min(x_next, limits[j].second);
            if(j == 0)
                dx0_cur = (x_next - x_cur[j]) / h;
            x_cur[j] = x_next;
        }

        // Write state variables
        x.write(i, x_cur);

        bool update = plt.add_x(x_cur[0], x.t[i - 1]);
        if (update)
            print_to_cmd(plt);
    }

    return x;
}